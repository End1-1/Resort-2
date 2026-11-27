#include "baseorder.h"
#include "base.h"
#include "databaseresult.h"
#include "defstore.h"
#include "message.h"
#include "storeoutput.h"

namespace {
// Gift-card dishes are moved by GiftCartStore::moveStatus (warehouse = d_gift_cart.f_status).
// Skipping them here avoids a second write-off on order close.
bool isGiftCardMaterial(int dishId)
{
    switch(dishId) {
    case 450:
    case 451:
    case 452:
    case 453:
    case 468:
    case 472:
        return true;
    default:
        return false;
    }
}
}

BaseOrder::BaseOrder(int id)
{
    fId = id;
}

void BaseOrder::calculateOutput(Database &db)
{
    calculateOutput(db, fId);
}

void BaseOrder::calculateOutput(Database &db, int id)
{
    QMap<QString, QVariant> fDbBind;
    DatabaseResult dr;
    fDbBind[":f_header"] = id;
    dr.select("delete from o_recipe where f_header=:f_header", fDbBind);
    fDbBind[":f_state1"] = DISH_STATE_READY;
    fDbBind[":f_state2"] = DISH_STATE_REMOVED_STORE;
    fDbBind[":f_header"] = id;
    dr.select(db,
              R"(select o.f_id, o.f_dish,  bs.f_alias AS f_store, r.f_part, r.f_qty*o.f_qty as f_qty, h.f_datecash 
                  from o_dish o 
                  left join o_header h on h.f_id=o.f_header 
                  inner join r_recipe r on o.f_dish=r.f_dish 
                  LEFT JOIN r_dish d ON d.f_id=o.f_dish
                        LEFT JOIN r_branch_storemap bs ON bs.f_store=d.f_defstore AND bs.f_branch=h.f_branch
                  where o.f_header=:f_header and (o.f_state=:f_state1 or o.f_state=:f_state2))",
              fDbBind);

    if(dr.rowCount() == 0) {
        return;
    }

    QDate docdate;
    QSet<int> stores;

    for (int i = 0; i < dr.rowCount(); i++) {
        int store = dr.value(i, "f_store").toInt();
        if (store == 0) {
            message_error(QString("%1 store is not defined").arg(dr.value(i, "f_dish").toInt()));
            return;
        }
        fDbBind[":f_store"] = store;
        db.update("o_dish", fDbBind, where_id(dr.value(i, "f_id").toInt()));
        docdate = dr.value(i, "f_datecash").toDate();
        fDbBind[":f_header"] = id;
        fDbBind[":f_body"] = dr.value(i, "f_id");
        fDbBind[":f_dish"] = dr.value(i, "f_dish");
        fDbBind[":f_material"] = dr.value(i, "f_part");
        fDbBind[":f_qty"] = dr.value(i, "f_qty");
        fDbBind[":f_store"] = dr.value(i, "f_store");
        db.insert("o_recipe", fDbBind);
        const int dishId = dr.value(i, "f_dish").toInt();
        const int partId = dr.value(i, "f_part").toInt();
        if(!isGiftCardMaterial(dishId) && !isGiftCardMaterial(partId)) {
            stores.insert(store);
        }
    }

    if(stores.isEmpty()) {
        return;
    }

    /* STORE OUTPUT */
    for(auto store : stores) {
        fDbBind[":f_date"] = docdate;
        fDbBind[":f_type"] = STORE_DOC_OUT;
        fDbBind[":f_state"] = 1;
        fDbBind[":f_partner"] = 0;
        fDbBind[":f_inv"] = "";
        fDbBind[":f_invDate"] = QVariant();
        fDbBind[":f_amount"] = 0;
        fDbBind[":f_remarks"] = QString("%1 %2").arg(QObject::tr("Sale")).arg(id);
        fDbBind[":f_op"] = Base::fPreferences.getLocal(def_working_user_id);
        // Qt 6 MySQL driver writes QDateTime as UTC. Bind the clock as text so local time is stored.
        fDbBind[":f_fullDate"] = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        fDbBind[":f_payment"] = 1;
        fDbBind[":f_rest"] = id;
        int docid = db.insert("r_docs", fDbBind);
        QList<QList<QVariant> > sr;
        fDbBind[":f_state1"] = DISH_STATE_READY;
        fDbBind[":f_state2"] = DISH_STATE_REMOVED_STORE;
        fDbBind[":f_header"] = id;
        db.select("select o.f_id, o.f_dish, o.f_store, r.f_part, r.f_qty*o.f_qty as f_qty "
                  "from o_dish o "
                  "left join r_recipe r on o.f_dish=r.f_dish "
                  "where o.f_header=:f_header and (o.f_state=:f_state1 or o.f_state=:f_state2)", fDbBind, sr);

        for(int i = 0; i < sr.count(); i++) {
            if(sr.at(i).at(2).toInt() != store) {
                continue;
            }
            if(isGiftCardMaterial(sr.at(i).at(1).toInt()) || isGiftCardMaterial(sr.at(i).at(3).toInt())) {
                continue;
            }

            fDbBind[":f_doc"] = docid;
            fDbBind[":f_store"] =  sr.at(i).at(2);
            fDbBind[":f_material"] = sr.at(i).at(3);
            fDbBind[":f_sign"] = -1;
            fDbBind[":f_qty"] = sr.at(i).at(4);
            fDbBind[":f_price"] = 0;
            fDbBind[":f_total"] = 0;
            db.insert("r_body", fDbBind);
        }

        QMap<int, double> priceList;
        StoreOutput so(db, docid);
        so.output(priceList);
    }
}
