#-------------------------------------------------
#
# Project created by QtCreator 2017-06-04T01:03:26
#
#-------------------------------------------------

QT       += core gui sql network xml printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = EliteCarwash
TEMPLATE = app

win32 {
    RC_FILE = res.rc
}

DEFINES += _MODULE_=\\\"EliteCarwash\\\"

SOURCES += main.cpp\
    ../../NewTax/Src/printtaxn.cpp \
    ../Base/base.cpp \
    ../Base/baseorder.cpp \
    ../Filter/fasexportsale.cpp \
    ../Filter/dlgasexportconstants.cpp \
    ../Filter/dlgasexportdishaccounts.cpp \
    ../Filter/fattendance.cpp \
    ../Filter/fcoupondocuments.cpp \
    ../Filter/fcouponsservice.cpp \
    ../Filter/fearningswash.cpp \
    ../Filter/fheaderdebt.cpp \
    ../Filter/ftaxreturn.cpp \
    ../Filter/ftaxlog.cpp \
    ../Filter/fmenureview.cpp \
    ../Filter/freportfromstoredproc.cpp \
    ../Filter/fsalarybyemployes.cpp \
    ../Filter/fstockreminder.cpp \
    ../Filter/goodsmovement.cpp \
    ../Filter/wsalary.cpp \
    ../RowEditor/dlgcouponservicedocument.cpp \
    ../Xlsx/src/xlsx.cpp \
    ../Xlsx/src/xlsxborder.cpp \
    ../Xlsx/src/xlsxcell.cpp \
    ../Xlsx/src/xlsxcontenttype.cpp \
    ../Xlsx/src/xlsxdocpropsapp.cpp \
    ../Xlsx/src/xlsxdocpropscore.cpp \
    ../Xlsx/src/xlsxdocument.cpp \
    ../Xlsx/src/xlsxrels.cpp \
    ../Xlsx/src/xlsxsharedstring.cpp \
    ../Xlsx/src/xlsxsheet.cpp \
    ../Xlsx/src/xlsxstyles.cpp \
    ../Xlsx/src/xlsxtheme.cpp \
    ../Xlsx/src/xlsxworkbook.cpp \
    ../Xlsx/src/xlsxwriter.cpp \
    c5graphicsview.cpp \
    ../Print/c5printing.cpp \
    c5printpreview.cpp \
    database2.cpp \
    dialog.cpp \
    dlgaddattendance.cpp \
    dlgattendanceselectworkers.cpp \
    dlgchangepassword.cpp \
    dlgconfigattendance.cpp \
    dlgcouponserviceback.cpp \
    dlgcouponservicedocumentplus.cpp \
    dlgcouponservicefirstnumber.cpp \
    dlgtalonservicecreate.cpp \
    dlgcouponservicepayment.cpp \
    dlggetidname.cpp \
    dlgonetwoall.cpp \
    inventorization.cpp \
    logwriter.cpp \
    resortlog.cpp \
        mainwindow.cpp \
    login.cpp \
    loginsettings.cpp \
    message.cpp \
    databasesconnections.cpp \
    databaseconnection.cpp \
    databasepasswordchange.cpp \
    recalculatestoreoutputs.cpp \
    reportquery.cpp \
    storeoutput.cpp \
    wreportgrid.cpp \
    wcontacts.cpp \
    tablemodel.cpp \
    dlgcontact.cpp \
    roweditordialog.cpp \
    about.cpp \
    dlgfiltervalues.cpp \
    dlgchartdaterange.cpp \
    basewidget.cpp \
    baseextendeddialog.cpp \
    ../Base/base.cpp \
    ../Base/basedialog.cpp \
    ../Base/database.cpp \
    ../Base/defines.cpp \
    ../Base/preferences.cpp \
    ../Base/utils.cpp \
    wusers.cpp \
    wusersgroups.cpp \
    dlgusergroup.cpp \
    ../Base/command.cpp \
    ../Selector/dwselector.cpp \
    ../Cache/cachebase.cpp \
    ../Cache/cachepaymentmode.cpp \
    ../Controls/eqcheckbox.cpp \
    ../Cache/cachevatmode.cpp \
    ../Selector/dwselectorvatmode.cpp \
    ../Cache/cacheguesttitle.cpp \
    ../Selector/dwselectorguesttitle.cpp \
    ../RowEditor/reresthall.cpp \
    ../Cache/cacheresthall.cpp \
    ../Selector/dwselectorhall.cpp \
    ../Cache/cacherestmenu.cpp \
    ../Selector/dwselectorrestmenu.cpp \
    ../RowEditor/reresttable.cpp \
    ../Cache/cacheresttable.cpp \
    ../RowEditor/rerestmenunames.cpp \
    ../RowEditor/rerestmenupart.cpp \
    ../Cache/cacherestdishpart.cpp \
    ../Selector/dwselectordishpart.cpp \
    ../RowEditor/rerestdishtype.cpp \
    ../Controls/ecolorlineedit.cpp \
    ../Cache/cacherestdishtype.cpp \
    ../Selector/dwselectordishtype.cpp \
    ../Controls/eqtextedit.cpp \
    ../RowEditor/rerestdish.cpp \
    ../Cache/cacherestprinters.cpp \
    ../Selector/dwselectorrestprinter.cpp \
    ../Cache/cachereststore.cpp \
    ../Selector/dwselectorreststore.cpp \
    ../Cache/cacherestdishmod.cpp \
    ../Selector/dwselectordishmod.cpp \
    ../RowEditor/rerestdishmod.cpp \
    ../RowEditor/rerestdishcomment.cpp \
    ../RowEditor/rereststore.cpp \
    ../RowEditor/rerestprinter.cpp \
    ../RowEditor/rerestbranch.cpp \
    ../Cache/cacheone.cpp \
    ../Controls/eqlineedit.cpp \
    ../Controls/trackcontrol.cpp \
    ../Controls/eqdateedit.cpp \
    ../Controls/eqcombobox.cpp \
    ../Controls/cacheforcombobox.cpp \
    ../Filter/wfilterbase.cpp \
    ../Filter/ftrackchanges.cpp \
    ../Filter/fresortlog.cpp \
    ../Controls/eqtimeedit.cpp \
    ../Cache/cachetrackingtables.cpp \
    ../Selector/dwselectortrackingtables.cpp \
    ../Cache/cacheusers.cpp \
    ../Selector/dwselectorusers.cpp \
    ../Cache/cacheusersgroups.cpp \
    ../Selector/dwselectorusersgroups.cpp \
    ../RowEditor/reusers.cpp \
    ../Cache/cacheusersstate.cpp \
    ../Cache/cacherights.cpp \
    ../Print/pprintpreview.cpp \
    ../Print/pprintscene.cpp \
    ../Print/ptextrect.cpp \
    ../Cache/cacheguest.cpp \
    ../Selector/dwselectorguest.cpp \
    ../Cache/cachecreditcard.cpp \
    ../Selector/dwselectorcreditcard.cpp \
    ../RowEditor/recreditcard.cpp \
    dlguserpasswords.cpp \
    ../Selector/dwselectorpaymentmode.cpp \
    ../Controls/eqtablewidget.cpp \
    dlgraiseuser.cpp \
    wglobaldbconfig.cpp \
    ../Controls/eqspinbox.cpp \
    dlggposorderinfo.cpp \
    taxprint.cpp \
    ../RowEditor/rerestdishcomplex.cpp \
    ../RowEditor/recustomaction.cpp \
    dlgtracking.cpp \
    ../Cache/cachemenudishes.cpp \
    ../Selector/deselectormenudishes.cpp \
    ../Controls/epushbutton.cpp \
    ../Filter/frestauranttotal.cpp \
    ../Print/pimage.cpp \
    ../Print/pprintinvoice.cpp \
    ../Cache/cachecurrencies.cpp \
    ../Cache/cachsex.cpp \
    ../Base/logging.cpp \
    ../Print/pprintheader.cpp \
    ../Cache/cacheinvoiceitemgroup.cpp \
    ../Selector/dwselectorinvoiceitemgroup.cpp \
    ../Controls/edateedit.cpp \
    ../Filter/fcashreport.cpp \
    dlguserrights.cpp \
    ../Selector/dwselectorvaucher.cpp \
    ../Selector/dwtemplateselector.cpp \
    ../Cache/cachevaucher.cpp \
    ../Print/pprintvaucher.cpp \
    ../Cache/cacheorderstate.cpp \
    ../Selector/dwselectororderstate.cpp \
    ../Selector/dwselectorresttable.cpp \
    ../Selector/dwselectordish.cpp \
    ../Cache/cachedish.cpp \
    ../Cache/cachedishstate.cpp \
    ../Selector/dwselectordishstate.cpp \
    dlgpretax.cpp \
    dlgprinttaxsideoption.cpp \
    dlgsearchinvoice.cpp \
    ../RowEditor/rebanquetcomment.cpp \
    ../Filter/fcommonfilterbydate.cpp \
    ../RowEditor/recomplimentarycomment.cpp \
    ../Base/databaseresult.cpp \
    ../Controls/etoolbarbutton.cpp \
    ../Widgets/wreportbuilder.cpp \
    ../Widgets/wremarks.cpp \
    ../Controls/efilterlineedit.cpp \
    ../Print/pprintreceipt.cpp \
    ../Widgets/wcustomreports.cpp \
    dlgreportbuildergroups.cpp \
    ../Controls/ecomboboxcompleter.cpp \
    ../Widgets/wreportssetold.cpp \
    ../Controls/eradiobutton.cpp \
    ../Controls/ecombomonth.cpp \
    ../Base/baseuid.cpp \
    dlgviewinvoicecorrections.cpp \
    dlgperemovereason.cpp \
    dlgdishhistory.cpp \
    dlgremotinvoices.cpp \
    dlghelp.cpp \
    ../Widgets/storedoc.cpp \
    ../RowEditor/restorepartner.cpp \
    ../Cache/cachestorepartners.cpp \
    ../Selector/dwselectorstorepartners.cpp \
    ../Cache/cachestoredoc.cpp \
    ../Cache/cachestoredocstate.cpp \
    ../Selector/dwselectorstoredoctype.cpp \
    ../Selector/dwselectorstoredocstate.cpp \
    ../Filter/fstoredocs.cpp \
    ../Filter/fmaterialsinstore.cpp \
    ../Filter/fstoremovement.cpp \
    ../RowEditor/recoupon.cpp \
    ../Cache/cachecoupontype.cpp \
    ../Base/defrest.cpp \
    fonlinebreakfast.cpp \
    ../Filter/fmonthlyoccperc.cpp \
    ../Filter/frestsalebystore.cpp \
    dlgeditservtax.cpp \
    ../Cache/cachetaxmap.cpp \
    ../RowEditor/remodelofcars.cpp \
    ../RowEditor/recarclient.cpp \
    ../Cache/cachecar.cpp \
    ../Selector/dwselectorcar.cpp \
    ../Cache/cacherestdebtholder.cpp \
    ../Filter/freportbypayment.cpp \
    ../Cache/cachedocpayment.cpp \
    fpartnersdebt.cpp \
    dlgcouponsales.cpp \
    fcouponsales.cpp \
    ../RowEditor/recouponseria.cpp \
    ../Cache/cachecouponseria.cpp \
    ../Selector/dwselectorcouponseria.cpp \
    ../Cache/cachecashdesk.cpp \
    ../Selector/dwselectorcashdesk.cpp \
    ../Cache/cachecashdoc.cpp \
    ../RowEditor/recashdesk.cpp \
    ../Filter/fstoreentry.cpp \
    ../Widgets/wstoreentry.cpp \
    dlgpartnerpayment.cpp \
    ../Selector/dwselectorcashdoctype.cpp \
    ../Filter/fcouponstatistics.cpp \
    ../Filter/fdebtofcostumers.cpp \
    ../Cache/cachedebtcostumer.cpp \
    ../Selector/dwselectordebtcostumer.cpp \
    ../Filter/fdiscountreport.cpp \
    ../Filter/fsalesbycar.cpp \
    ../Filter/fdiscounttotal.cpp \
    ../Filter/fdebtholders.cpp \
    ../Controls/eqdoubleedit.cpp \
    ../Cache/cacherestfullmenu.cpp \
    ../Selector/dwselectorrestfullmenu.cpp \
    dlgdebtpay.cpp \
    ../Widgets/wdate2.cpp \
    ../Base/paymentmode.cpp \
    dlgconfiggrid.cpp \
    ../Base/appconfig.cpp \
    ../GridOptionWidgets/gowidget.cpp \
    ../GridOptionWidgets/godaily.cpp \
    ../Base/demo.cpp \
    ../Print/pprintstoredoc.cpp \
    ../Print/pprintstoreentry.cpp \
    dlgreservationguests.cpp \
    ../Base/doubledatabase.cpp \
    ../Cache/cachediscounttype.cpp \
    ../Selector/dwselectordiscounttype.cpp \
    ../Filter/fdiscountfullstat.cpp \
    ../Cache/cacheunit.cpp \
    ../Selector/dwselectorunit.cpp \
    ftstorereport.cpp \
    ../Filter/fbalanceoncard.cpp \
    ../Filter/fgiftcart.cpp \
    ../Filter/fgiftcartusage.cpp \
    ../Filter/fgiftcartfiscal.cpp \
    ../Filter/giftcartstore.cpp \
    ../Filter/dlggiftcartstatus.cpp

HEADERS  += mainwindow.h \
    ../../NewTax/Src/printtaxn.h \
    ../Base/base.h \
    ../Base/baseorder.h \
    ../Filter/fasexportsale.h \
    ../Filter/asexportconstants.h \
    ../Filter/dlgasexportconstants.h \
    ../Filter/dlgasexportdishaccounts.h \
    ../Filter/fattendance.h \
    ../Filter/fcoupondocuments.h \
    ../Filter/fcouponsservice.h \
    ../Filter/fearningswash.h \
    ../Filter/fheaderdebt.h \
    ../Filter/ftaxreturn.h \
    ../Filter/ftaxlog.h \
    ../Filter/fmenureview.h \
    ../Filter/freportfromstoredproc.h \
    ../Filter/fsalarybyemployes.h \
    ../Filter/fstockreminder.h \
    ../Filter/goodsmovement.h \
    ../Filter/wsalary.h \
    ../RowEditor/dlgcouponservicedocument.h \
    ../Xlsx/src/crs32.h \
    ../Xlsx/src/xlsx.h \
    ../Xlsx/src/xlsxall.h \
    ../Xlsx/src/xlsxborder.h \
    ../Xlsx/src/xlsxcell.h \
    ../Xlsx/src/xlsxcontenttype.h \
    ../Xlsx/src/xlsxdocpropsapp.h \
    ../Xlsx/src/xlsxdocpropscore.h \
    ../Xlsx/src/xlsxdocument.h \
    ../Xlsx/src/xlsxrels.h \
    ../Xlsx/src/xlsxsharedstring.h \
    ../Xlsx/src/xlsxsheet.h \
    ../Xlsx/src/xlsxstyles.h \
    ../Xlsx/src/xlsxtheme.h \
    ../Xlsx/src/xlsxworkbook.h \
    ../Xlsx/src/xlsxwriter.h \
    ../Xlsx/src/zip.h \
    c5graphicsview.h \
    ../Print/c5printing.h \
    c5printpreview.h \
    database2.h \
    dialog.h \
    dlgaddattendance.h \
    dlgattendanceselectworkers.h \
    dlgchangepassword.h \
    dlgconfigattendance.h \
    dlgcouponserviceback.h \
    dlgcouponservicedocumentplus.h \
    dlgcouponservicefirstnumber.h \
    dlgtalonservicecreate.h \
    dlgcouponservicepayment.h \
    dlggetidname.h \
    dlgonetwoall.h \
    inventorization.h \
    login.h \
    loginsettings.h \
    logwriter.h \
    resortlog.h \
    message.h \
    databasesconnections.h \
    databaseconnection.h \
    databasepasswordchange.h \
    recalculatestoreoutputs.h \
    reportquery.h \
    storeoutput.h \
    version.h \
    wreportgrid.h \
    wcontacts.h \
    tablemodel.h \
    dlgcontact.h \
    roweditordialog.h \
    about.h \
    rc.h \
    dlgfiltervalues.h \
    dlgchartdaterange.h \
    basewidget.h \
    baseextendeddialog.h \
    ../Base/base.h \
    ../Base/basedialog.h \
    ../Base/database.h \
    ../Base/defines.h \
    ../Base/preferences.h \
    ../Base/utils.h \
    wusers.h \
    wusersgroups.h \
    dlgusergroup.h \
    ../Base/command.h \
    ../Cache/cachebase.h \
    ../Selector/dwselector.h \
    ../Cache/cachepaymentmode.h \
    ../Controls/eqcheckbox.h \
    ../Cache/cachevatmode.h \
    ../Selector/dwselectorvatmode.h \
    ../Cache/cacheguesttitle.h \
    ../Selector/dwselectorguesttitle.h \
    ../RowEditor/reresthall.h \
    ../Cache/cacheresthall.h \
    ../Selector/dwselectorhall.h \
    ../Cache/cacherestmenu.h \
    ../Selector/dwselectorrestmenu.h \
    ../RowEditor/reresttable.h \
    ../Cache/cacheresttable.h \
    ../RowEditor/rerestmenunames.h \
    ../RowEditor/rerestmenupart.h \
    ../Cache/cacherestdishpart.h \
    ../Selector/dwselectordishpart.h \
    ../RowEditor/rerestdishtype.h \
    ../Controls/ecolorlineedit.h \
    ../Cache/cacherestdishtype.h \
    ../Selector/dwselectordishtype.h \
    ../Controls/eqtextedit.h \
    ../RowEditor/rerestdish.h \
    ../Cache/cacherestprinters.h \
    ../Selector/dwselectorrestprinter.h \
    ../Cache/cachereststore.h \
    ../Selector/dwselectorreststore.h \
    ../Cache/cacherestdishmod.h \
    ../Selector/dwselectordishmod.h \
    ../RowEditor/rerestdishmod.h \
    ../RowEditor/rerestdishcomment.h \
    ../RowEditor/rereststore.h \
    ../RowEditor/rerestprinter.h \
    ../RowEditor/rerestbranch.h \
    ../Cache/cacheone.h \
    ../Controls/eqlineedit.h \
    ../Controls/trackcontrol.h \
    ../Controls/eqdateedit.h \
    ../Controls/eqcombobox.h \
    ../Controls/cacheforcombobox.h \
    ../Filter/wfilterbase.h \
    ../Filter/ftrackchanges.h \
    ../Filter/fresortlog.h \
    ../Controls/eqtimeedit.h \
    ../Cache/cachetrackingtables.h \
    ../Selector/dwselectortrackingtables.h \
    ../Cache/cacheusers.h \
    ../Selector/dwselectorusers.h \
    ../Cache/cacheusersgroups.h \
    ../Selector/dwselectorusersgroups.h \
    ../RowEditor/reusers.h \
    ../Cache/cacheusersstate.h \
    ../Cache/cacherights.h \
    ../Print/pprintpreview.h \
    ../Print/pprintscene.h \
    ../Print/ptextrect.h \
    ../Print/pdefaults.h \
    ../Cache/cacheguest.h \
    ../Selector/dwselectorguest.h \
    ../Cache/cachecreditcard.h \
    ../Selector/dwselectorcreditcard.h \
    ../RowEditor/recreditcard.h \
    dlguserpasswords.h \
    ../Selector/dwselectorpaymentmode.h \
    ../Controls/eqtablewidget.h \
    dlgraiseuser.h \
    wglobaldbconfig.h \
    ../Controls/eqspinbox.h \
    dlggposorderinfo.h \
    taxprint.h \
    ../RowEditor/rerestdishcomplex.h \
    ../RowEditor/recustomaction.h \
    dlgtracking.h \
    ../Cache/cachemenudishes.h \
    ../Selector/deselectormenudishes.h \
    ../Controls/epushbutton.h \
    ../Filter/frestauranttotal.h \
    ../Print/pimage.h \
    ../Print/pprintinvoice.h \
    ../Cache/cachecurrencies.h \
    ../Cache/cachsex.h \
    ../Base/logging.h \
    ../Print/pprintheader.h \
    ../Cache/cacheinvoiceitemgroup.h \
    ../Selector/dwselectorinvoiceitemgroup.h \
    ../Controls/edateedit.h \
    ../Filter/fcashreport.h \
    dlguserrights.h \
    ../Selector/dwselectorvaucher.h \
    ../Selector/dwtemplateselector.h \
    ../Cache/cachevaucher.h \
    ../Print/pprintvaucher.h \
    ../Cache/cacheorderstate.h \
    ../Selector/dwselectororderstate.h \
    ../Selector/dwselectorresttable.h \
    ../Selector/dwselectordish.h \
    ../Cache/cachedish.h \
    ../Cache/cachedishstate.h \
    ../Selector/dwselectordishstate.h \
    dlgpretax.h \
    dlgprinttaxsideoption.h \
    dlgsearchinvoice.h \
    ../RowEditor/rebanquetcomment.h \
    ../Filter/fcommonfilterbydate.h \
    ../RowEditor/recomplimentarycomment.h \
    ../Base/databaseresult.h \
    ../Controls/etoolbarbutton.h \
    ../Widgets/wreportbuilder.h \
    ../Widgets/wremarks.h \
    ../Controls/efilterlineedit.h \
    ../Print/pprintreceipt.h \
    ../Widgets/wcustomreports.h \
    dlgreportbuildergroups.h \
    ../Controls/ecomboboxcompleter.h \
    ../Widgets/wreportssetold.h \
    ../Controls/eradiobutton.h \
    ../Controls/ecombomonth.h \
    ../Base/baseuid.h \
    dlgviewinvoicecorrections.h \
    dlgperemovereason.h \
    dlgdishhistory.h \
    dlgremotinvoices.h \
    dlghelp.h \
    ../Widgets/storedoc.h \
    ../RowEditor/restorepartner.h \
    ../Cache/cachestorepartners.h \
    ../Selector/dwselectorstorepartners.h \
    ../Cache/cachestoredoc.h \
    ../Cache/cachestoredocstate.h \
    ../Selector/dwselectorstoredoctype.h \
    ../Selector/dwselectorstoredocstate.h \
    ../Base/defstore.h \
    ../Filter/fstoredocs.h \
    ../Filter/fmaterialsinstore.h \
    ../Filter/fstoremovement.h \
    ../RowEditor/recoupon.h \
    ../Cache/cachecoupontype.h \
    ../Base/defrest.h \
    fonlinebreakfast.h \
    ../Filter/fmonthlyoccperc.h \
    ../Filter/frestsalebystore.h \
    dlgeditservtax.h \
    ../Cache/cachetaxmap.h \
    ../RowEditor/remodelofcars.h \
    ../RowEditor/recarclient.h \
    ../Cache/cachecar.h \
    ../Selector/dwselectorcar.h \
    ../Cache/cacherestdebtholder.h \
    ../Filter/freportbypayment.h \
    ../Cache/cachedocpayment.h \
    fpartnersdebt.h \
    dlgcouponsales.h \
    fcouponsales.h \
    ../RowEditor/recouponseria.h \
    ../Cache/cachecouponseria.h \
    ../Selector/dwselectorcouponseria.h \
    ../Cache/cachecashdesk.h \
    ../Selector/dwselectorcashdesk.h \
    ../Cache/cachecashdoc.h \
    ../RowEditor/recashdesk.h \
    ../Filter/fstoreentry.h \
    ../Widgets/wstoreentry.h \
    dlgpartnerpayment.h \
    ../Selector/dwselectorcashdoctype.h \
    ../Filter/fcouponstatistics.h \
    ../Filter/fdebtofcostumers.h \
    ../Cache/cachedebtcostumer.h \
    ../Selector/dwselectordebtcostumer.h \
    ../Filter/fdiscountreport.h \
    ../Filter/fsalesbycar.h \
    ../Filter/fdiscounttotal.h \
    ../Filter/fdebtholders.h \
    ../Controls/eqdoubleedit.h \
    ../Cache/cacherestfullmenu.h \
    ../Selector/dwselectorrestfullmenu.h \
    dlgdebtpay.h \
    ../Widgets/wdate2.h \
    ../Base/paymentmode.h \
    dlgconfiggrid.h \
    ../Base/appconfig.h \
    ../GridOptionWidgets/gowidget.h \
    ../GridOptionWidgets/godaily.h \
    ../Base/demo.h \
    ../Print/pprintstoredoc.h \
    ../Print/pprintstoreentry.h \
    dlgreservationguests.h \
    ../Base/doubledatabase.h \
    ../Cache/cachediscounttype.h \
    ../Selector/dwselectordiscounttype.h \
    ../Filter/fdiscountfullstat.h \
    ../Cache/cacheunit.h \
    ../Selector/dwselectorunit.h \
    ftstorereport.h \
    ../Filter/fbalanceoncard.h \
    ../Filter/fgiftcart.h \
    ../Filter/fgiftcartusage.h \
    ../Filter/fgiftcartfiscal.h \
    ../Filter/giftcartstore.h \
    ../Filter/dlggiftcartstatus.h

FORMS    += mainwindow.ui \
    ../Filter/fasexportsale.ui \
    ../Filter/dlgasexportconstants.ui \
    ../Filter/dlgasexportdishaccounts.ui \
    ../Filter/fattendance.ui \
    ../Filter/fcoupondocuments.ui \
    ../Filter/fcouponsservice.ui \
    ../Filter/fearningswash.ui \
    ../Filter/fheaderdebt.ui \
    ../Filter/ftaxreturn.ui \
    ../Filter/ftaxlog.ui \
    ../Filter/fmenureview.ui \
    ../Filter/freportfromstoredproc.ui \
    ../Filter/fsalarybyemployes.ui \
    ../Filter/fstockreminder.ui \
    ../Filter/goodsmovement.ui \
    ../Filter/wsalary.ui \
    ../RowEditor/dlgcouponservicedocument.ui \
    c5printpreview.ui \
    dlgaddattendance.ui \
    dlgattendanceselectworkers.ui \
    dlgchangepassword.ui \
    dlgconfigattendance.ui \
    dlgcouponserviceback.ui \
    dlgcouponservicedocumentplus.ui \
    dlgcouponservicefirstnumber.ui \
    dlgtalonservicecreate.ui \
    dlgcouponservicepayment.ui \
    dlggetidname.ui \
    dlgonetwoall.ui \
    inventorization.ui \
    login.ui \
    loginsettings.ui \
    message.ui \
    databasesconnections.ui \
    databaseconnection.ui \
    databasepasswordchange.ui \
    recalculatestoreoutputs.ui \
    wreportgrid.ui \
    dlgcontact.ui \
    about.ui \
    dlgfiltervalues.ui \
    dlgchartdaterange.ui \
    dlgusergroup.ui \
    ../Selector/dwselector.ui \
    ../RowEditor/reresthall.ui \
    ../RowEditor/reresttable.ui \
    ../RowEditor/rerestmenunames.ui \
    ../RowEditor/rerestmenupart.ui \
    ../RowEditor/rerestdishtype.ui \
    ../RowEditor/rerestdish.ui \
    ../RowEditor/rerestdishmod.ui \
    ../RowEditor/rerestdishcomment.ui \
    ../RowEditor/rereststore.ui \
    ../RowEditor/rerestprinter.ui \
    ../RowEditor/rerestbranch.ui \
    ../Filter/ftrackchanges.ui \
    ../Filter/fresortlog.ui \
    ../RowEditor/reusers.ui \
    ../Print/pprintpreview.ui \
    ../RowEditor/recreditcard.ui \
    dlguserpasswords.ui \
    dlgraiseuser.ui \
    wglobaldbconfig.ui \
    dlggposorderinfo.ui \
    ../RowEditor/rerestdishcomplex.ui \
    dlgtracking.ui \
    ../Filter/frestauranttotal.ui \
    ../Filter/fcashreport.ui \
    dlguserrights.ui \
    dlgpretax.ui \
    dlgprinttaxsideoption.ui \
    dlgsearchinvoice.ui \
    ../RowEditor/rebanquetcomment.ui \
    ../Filter/fcommonfilterbydate.ui \
    ../RowEditor/recomplimentarycomment.ui \
    ../Widgets/wreportbuilder.ui \
    ../Controls/efilterlineedit.ui \
    ../Widgets/wcustomreports.ui \
    dlgreportbuildergroups.ui \
    ../Widgets/wreportssetold.ui \
    dlgviewinvoicecorrections.ui \
    dlgposremoveoption.ui \
    dlgperemovereason.ui \
    dlgdishhistory.ui \
    dlgremotinvoices.ui \
    dlghelp.ui \
    ../Widgets/storedoc.ui \
    ../RowEditor/restorepartner.ui \
    ../Filter/fstoredocs.ui \
    ../Filter/fmaterialsinstore.ui \
    ../Filter/fstoremovement.ui \
    ../RowEditor/recoupon.ui \
    fonlinebreakfast.ui \
    ../Filter/fmonthlyoccperc.ui \
    ../Filter/frestsalebystore.ui \
    dlgrefundvaucher.ui \
    dlgeditservtax.ui \
    ../RowEditor/remodelofcars.ui \
    ../RowEditor/recarclient.ui \
    ../Filter/freportbypayment.ui \
    fpartnersdebt.ui \
    dlgcouponsales.ui \
    fcouponsales.ui \
    ../RowEditor/recouponseria.ui \
    ../RowEditor/recashdesk.ui \
    ../Filter/fstoreentry.ui \
    ../Widgets/wstoreentry.ui \
    dlgpartnerpayment.ui \
    ../Filter/fcouponstatistics.ui \
    ../Filter/fdebtofcostumers.ui \
    ../Filter/fdiscountreport.ui \
    ../Filter/fsalesbycar.ui \
    ../Filter/fdiscounttotal.ui \
    ../Filter/fdebtholders.ui \
    dlgdebtpay.ui \
    ../Widgets/wdate2.ui \
    dlgconfiggrid.ui \
    ../GridOptionWidgets/godaily.ui \
    dlgreservationguests.ui \
    ../Filter/fdiscountfullstat.ui \
    ftstorereport.ui \
    ../Filter/fbalanceoncard.ui \
    ../Filter/fgiftcart.ui \
    ../Filter/fgiftcartusage.ui \
    ../Filter/fgiftcartfiscal.ui \
    ../Filter/dlggiftcartstatus.ui

TRANSLATIONS += \
    Resort.ts

RESOURCES += \
    res.qrc

copy_resort_qm.target = copy_resort_qm
copy_resort_qm.commands = $$QMAKE_COPY $$shell_path($$PWD/Resort.qm) $$shell_path($$OUT_PWD/Resort.qm)
copy_resort_qm.depends = $$PWD/Resort.qm
POST_TARGETDEPS += copy_resort_qm
QMAKE_EXTRA_TARGETS += copy_resort_qm

LIBS += -lVersion
LIBS += -LC:/soft/OpenSSLWin64/lib/VC/x64/MD
LIBS += -lopenssl
LIBS += -llibcrypto
LIBS +=  -lwsock32

DISTFILES += \
    increase_version.ps1 \
    last_cache.txt

INCLUDEPATH += ../Base
INCLUDEPATH += ../Cache
INCLUDEPATH += ../Selector
INCLUDEPATH += ../Controls
INCLUDEPATH += ../RowEditor
INCLUDEPATH += ../Filter
INCLUDEPATH += ../Print
INCLUDEPATH += ../Widgets
INCLUDEPATH += ../RGDoubleClick
INCLUDEPATH += ../GridOptionWidgets
INCLUDEPATH += ../Xlsx/Src
INCLUDEPATH += ../Vouchers
INCLUDEPATH += c:/soft/OpenSSLWin64/include
INCLUDEPATH += c:/soft/OpenSSLWin64/include/openssl
INCLUDEPATH += c:/projects/NewTax/Src

DEFINES += _ORGANIZATION_=\\\"SmartHotel\\\"
DEFINES += _APPLICATION_=\\\"SmartHotel\\\"
DEFINES += _DBDRIVER_=\\\"QMARIADB\\\"
DEFINES += RESORT_AUDIT_LOG

win32 {
    version_inc.target = version_inc
    version_inc.commands = powershell -NoProfile -ExecutionPolicy Bypass -File $$shell_path($$PWD/increase_version.ps1)
    QMAKE_EXTRA_TARGETS += version_inc
    PRE_TARGETDEPS += version_inc
}


win32 {
    res_rc.depends += $$PWD/version.h
}
