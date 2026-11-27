CREATE TABLE IF NOT EXISTS r_dish_comment (
  f_id int(11) NOT NULL AUTO_INCREMENT,
  f_en varchar(256) DEFAULT NULL,
  f_ru varchar(256) DEFAULT NULL,
  f_am varchar(256) DEFAULT NULL,
  PRIMARY KEY (f_id)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb3 COLLATE=utf8mb3_general_ci;
