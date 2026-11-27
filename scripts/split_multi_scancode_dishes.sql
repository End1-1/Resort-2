-- Разделение товаров с несколькими штрихкодами в r_dish.f_scancode (через запятую)
-- на отдельные записи r_dish: 1 штрихкод = 1 товар.
--
-- Логика APPLY:
--   * уникальные штрихкоды в порядке первого появления (дубликаты внутри строки отбрасываются);
--   * исходный f_id сохраняет первый штрихкод;
--   * на каждый следующий штрихкод создаётся клон товара + копия r_menu + r_recipe;
--   * если штрихкод уже есть у другого товара — новый клон не создаётся, код просто
--     убирается из исходной строки (скан найдёт существующий товар);
--   * r_store_acc / документы / продажи НЕ меняются: остатки остаются на исходном f_id.
--
-- Сначала PREVIEW. Затем раскомментируйте APPLY, выполните в транзакции, проверьте, COMMIT.

/* ========== PREVIEW ========== */

DROP TEMPORARY TABLE IF EXISTS tmp_split_raw;
DROP TEMPORARY TABLE IF EXISTS tmp_split_unique;

CREATE TEMPORARY TABLE tmp_split_raw AS
WITH RECURSIVE
nums AS (
    SELECT 1 AS n
    UNION ALL
    SELECT n + 1 FROM nums WHERE n < 40
),
src AS (
    SELECT f_id AS src_dish, f_en, f_scancode
    FROM r_dish
    WHERE f_scancode IS NOT NULL
      AND f_scancode <> ''
      AND LOCATE(',', f_scancode) > 0
)
SELECT
    s.src_dish,
    s.f_en,
    n.n AS pos,
    TRIM(SUBSTRING_INDEX(SUBSTRING_INDEX(CONCAT(s.f_scancode, ','), ',', n.n), ',', -1)) AS bc
FROM src s
JOIN nums n
  ON n.n <= 1 + LENGTH(s.f_scancode) - LENGTH(REPLACE(s.f_scancode, ',', ''));

CREATE TEMPORARY TABLE tmp_split_unique AS
SELECT
    r.src_dish,
    r.f_en,
    r.bc,
    MIN(r.pos) AS pos,
    ROW_NUMBER() OVER (PARTITION BY r.src_dish ORDER BY MIN(r.pos)) AS rn
FROM tmp_split_raw r
WHERE r.bc <> ''
GROUP BY r.src_dish, r.f_en, r.bc;

SELECT 'dishes_with_multi_scancode' AS metric, COUNT(DISTINCT src_dish) AS value
FROM tmp_split_unique
UNION ALL
SELECT 'unique_barcodes_total', COUNT(*)
FROM tmp_split_unique
UNION ALL
SELECT 'new_dishes_to_create', COUNT(*)
FROM tmp_split_unique u
WHERE u.rn > 1
  AND NOT EXISTS (
      SELECT 1
      FROM r_dish d
      WHERE d.f_id <> u.src_dish
        AND (
            d.f_scancode = u.bc
            OR FIND_IN_SET(u.bc, REPLACE(REPLACE(COALESCE(d.f_scancode, ''), ' ', ''), ', ', ',')) > 0
        )
  );

SELECT
    u.src_dish,
    u.f_en,
    u.rn,
    u.bc,
    CASE
        WHEN u.rn = 1 THEN 'KEEP_ON_SOURCE'
        WHEN EXISTS (
            SELECT 1
            FROM r_dish d
            WHERE d.f_id <> u.src_dish
              AND (
                  d.f_scancode = u.bc
                  OR FIND_IN_SET(u.bc, REPLACE(REPLACE(COALESCE(d.f_scancode, ''), ' ', ''), ', ', ',')) > 0
              )
        ) THEN 'SKIP_ALREADY_EXISTS'
        ELSE 'CREATE_CLONE'
    END AS action,
    (
        SELECT GROUP_CONCAT(d.f_id ORDER BY d.f_id)
        FROM r_dish d
        WHERE d.f_id <> u.src_dish
          AND (
              d.f_scancode = u.bc
              OR FIND_IN_SET(u.bc, REPLACE(REPLACE(COALESCE(d.f_scancode, ''), ' ', ''), ', ', ',')) > 0
          )
    ) AS already_on_dish_ids
FROM tmp_split_unique u
ORDER BY u.src_dish, u.rn;

/* ========== APPLY ========== */

/*
START TRANSACTION;

DROP TEMPORARY TABLE IF EXISTS tmp_split_raw;
DROP TEMPORARY TABLE IF EXISTS tmp_split_unique;
DROP TEMPORARY TABLE IF EXISTS tmp_split_create;

CREATE TEMPORARY TABLE tmp_split_raw AS
WITH RECURSIVE
nums AS (
    SELECT 1 AS n
    UNION ALL
    SELECT n + 1 FROM nums WHERE n < 40
),
src AS (
    SELECT f_id AS src_dish, f_en, f_scancode
    FROM r_dish
    WHERE f_scancode IS NOT NULL
      AND f_scancode <> ''
      AND LOCATE(',', f_scancode) > 0
)
SELECT
    s.src_dish,
    s.f_en,
    n.n AS pos,
    TRIM(SUBSTRING_INDEX(SUBSTRING_INDEX(CONCAT(s.f_scancode, ','), ',', n.n), ',', -1)) AS bc
FROM src s
JOIN nums n
  ON n.n <= 1 + LENGTH(s.f_scancode) - LENGTH(REPLACE(s.f_scancode, ',', ''));

CREATE TEMPORARY TABLE tmp_split_unique AS
SELECT
    r.src_dish,
    r.f_en,
    r.bc,
    MIN(r.pos) AS pos,
    ROW_NUMBER() OVER (PARTITION BY r.src_dish ORDER BY MIN(r.pos)) AS rn
FROM tmp_split_raw r
WHERE r.bc <> ''
GROUP BY r.src_dish, r.f_en, r.bc;

-- штрихкоды, для которых нужны новые товары
CREATE TEMPORARY TABLE tmp_split_create AS
SELECT
    u.src_dish,
    u.bc,
    u.rn,
    CAST(NULL AS INT) AS new_dish_id
FROM tmp_split_unique u
WHERE u.rn > 1
  AND NOT EXISTS (
      SELECT 1
      FROM r_dish d
      WHERE d.f_id <> u.src_dish
        AND (
            d.f_scancode = u.bc
            OR FIND_IN_SET(u.bc, REPLACE(REPLACE(COALESCE(d.f_scancode, ''), ' ', ''), ', ', ',')) > 0
        )
  );

-- выделить новые f_id
SET @next_id := (SELECT IFNULL(MAX(f_id), 0) FROM r_dish);
UPDATE tmp_split_create
SET new_dish_id = (@next_id := @next_id + 1)
ORDER BY src_dish, rn;

-- 1) клоны r_dish (явный new_dish_id)
INSERT INTO r_dish (
    f_id, f_type, f_en, f_ru, f_am,
    f_bgColor, f_textColor,
    f_text_en, f_text_ru, f_text_am,
    f_image, f_queue, f_as, f_adgt, f_lastPrice, f_tax, f_unit, f_defstore,
    f_scancode, f_minreminder, f_taxdebt, f_armsoftname, f_service, f_barcode,
    f_needemarks, f_enabled, f_fixedasset
)
SELECT
    c.new_dish_id,
    d.f_type, d.f_en, d.f_ru, d.f_am,
    d.f_bgColor, d.f_textColor,
    d.f_text_en, d.f_text_ru, d.f_text_am,
    d.f_image, d.f_queue, d.f_as, d.f_adgt, d.f_lastPrice, d.f_tax, d.f_unit, d.f_defstore,
    c.bc, d.f_minreminder, d.f_taxdebt, d.f_armsoftname, d.f_service, d.f_barcode,
    d.f_needemarks, d.f_enabled, d.f_fixedasset
FROM tmp_split_create c
JOIN r_dish d ON d.f_id = c.src_dish;
-- AUTO_INCREMENT подтянется сам при INSERT с явным f_id (ALTER TABLE здесь нельзя —
-- DDL делает неявный COMMIT и ломает транзакцию).

-- 2) меню
INSERT INTO r_menu (f_state, f_menu, f_dish, f_print1, f_print2, f_store, f_price, f_complex)
SELECT
    m.f_state, m.f_menu, c.new_dish_id, m.f_print1, m.f_print2, m.f_store, m.f_price, m.f_complex
FROM tmp_split_create c
JOIN r_menu m ON m.f_dish = c.src_dish;

-- 3) рецепт (обычно self 1.000; если f_part = исходный товар — заменить на новый id)
INSERT INTO r_recipe (f_dish, f_part, f_qty)
SELECT
    c.new_dish_id,
    IF(r.f_part = c.src_dish, c.new_dish_id, r.f_part),
    r.f_qty
FROM tmp_split_create c
JOIN r_recipe r ON r.f_dish = c.src_dish;

-- 4) исходные товары: оставить только первый уникальный штрихкод
UPDATE r_dish d
JOIN tmp_split_unique u ON u.src_dish = d.f_id AND u.rn = 1
SET d.f_scancode = u.bc
WHERE LOCATE(',', d.f_scancode) > 0;

-- проверка: не должно остаться строк с запятой в f_scancode
SELECT f_id, f_en, f_scancode
FROM r_dish
WHERE f_scancode LIKE '%,%';

-- карта созданных клонов
SELECT c.src_dish, d.f_en AS src_name, c.bc, c.new_dish_id
FROM tmp_split_create c
JOIN r_dish d ON d.f_id = c.src_dish
ORDER BY c.src_dish, c.rn;

-- COMMIT;
-- ROLLBACK;
*/
