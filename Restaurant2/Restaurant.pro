#-------------------------------------------------
#
# Project created by QtCreator 2017-07-15T15:15:16
#
#-------------------------------------------------

QT       += core gui sql network xml printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = elite.wash
TEMPLATE = app

DEFINES += _WASH_
DEFINES += _RESTAURANT_
DEFINES += _APPLICATION_=\\\"ELITEWASH\\\"
DEFINES += _MODULE_=\\\"SALES\\\"
DEFINES += _DBDRIVER_=\\\"QMARIADB\\\"

win32 {
    RC_FILE = res.rc
}


INCLUDEPATH += c:/projects/resort2/Base
INCLUDEPATH += c:/projects/resort2/Controls
INCLUDEPATH += c:/projects/resort2/Cache
INCLUDEPATH += c:/projects/resort2/Print
INCLUDEPATH += c:/projects/resort2/Resort
INCLUDEPATH += ../Filter
INCLUDEPATH += c:/projects/resort2/Selector
INCLUDEPATH += c:/projects/Cafe5/Classes
INCLUDEPATH += C:/Projects/NewTax/Src/
INCLUDEPATH += c:/Soft/OpenSSL-Win32/include
INCLUDEPATH += c:/Soft/OpenSSL-Win32/include/openssl

SOURCES += main.cpp\
    ../Print/c5printing.cpp \
    ../Print/qrcodegen.cpp \
    restaurantc5print.cpp \
    ../Resort/database2.cpp \
    ../Resort/logwriter.cpp \
    ../Resort/message.cpp \
    ../Resort/storeoutput.cpp \
    ../Filter/giftcartstore.cpp \
    branchstoremap.cpp \
    customerdisplay.cpp \
    winprinternames.cpp \
    dlgpassword.cpp \
    dlgprintmultiplefiscal.cpp \
    dlgsalarytotal.cpp \
    rawmessage.cpp \
    rface.cpp \
    rlogin.cpp \
    rmessage.cpp \
    session.cpp \
    sessiondebtclose.cpp \
    debtpay.cpp \
    orderlog.cpp \
    talonservice.cpp \
    dlgpaydebt.cpp \
    dlgstoreinput.cpp \
    dlgstoreinputdoc.cpp \
    dlginventoryinput.cpp \
    dlginventoryinputdoc.cpp \
    dlgbreakageinput.cpp \
    dlgbreakageinputdoc.cpp \
    dlgshowstorage.cpp \
    dlgsessionopen.cpp \
    ../Base/utils.cpp \
    ../Base/base.cpp \
    ../Base/basedialog.cpp \
    ../Base/database.cpp \
    ../Base/defines.cpp \
    ../Base/preferences.cpp \
    ../Base/user.cpp \
    hall.cpp \
    rdesk.cpp \
    dishestable.cpp \
    splash.cpp \
    rchangelanguage.cpp \
    rchangemenu.cpp \
    rchangehall.cpp \
    rkeyboard.cpp \
    rdishcomment.cpp \
    dlgsmile.cpp \
    rtools.cpp \
    rnumbers.cpp \
    rmodifiers.cpp \
    ../Controls/ecolorlineedit.cpp \
    ../Controls/eqcheckbox.cpp \
    ../Controls/eqdateedit.cpp \
    ../Controls/eqlineedit.cpp \
    ../Controls/eqtextedit.cpp \
    ../Controls/eqtimeedit.cpp \
    ../Controls/trackcontrol.cpp \
    dlgreservation.cpp \
    ../Cache/cachebase.cpp \
    ../Cache/cachecreditcard.cpp \
    ../Cache/cacheguest.cpp \
    ../Cache/cacheguesttitle.cpp \
    ../Cache/cacheone.cpp \
    ../Cache/cachepaymentmode.cpp \
    ../Cache/cacherestdishmod.cpp \
    ../Cache/cacherestdishpart.cpp \
    ../Cache/cacherestdishtype.cpp \
    ../Cache/cacheresthall.cpp \
    ../Cache/cacherestmenu.cpp \
    ../Cache/cacherestprinters.cpp \
    ../Cache/cachereststore.cpp \
    ../Cache/cacheresttable.cpp \
    ../Cache/cacherights.cpp \
    ../Cache/cachetrackingtables.cpp \
    ../Cache/cacheusers.cpp \
    ../Cache/cacheusersgroups.cpp \
    ../Cache/cacheusersstate.cpp \
    ../Cache/cachevatmode.cpp \
    ../Controls/eqspinbox.cpp \
    ../Controls/eqtablewidget.cpp \
    dlgcomplexdish.cpp \
    ../Controls/epushbutton.cpp \
    ../Base/logging.cpp \
    reportprint.cpp \
    ../Controls/eqcombobox.cpp \
    ../Cache/cachsex.cpp \
    ../Base/command.cpp \
    dlgbanketitems.cpp \
    dlglist.cpp \
    dlgdate.cpp \
    ../Controls/edateedit.cpp \
    ../Base/databaseresult.cpp \
    dlgvoidback.cpp \
    pprintreceipt.cpp \
    ../Base/baseuid.cpp \
    dlggettext.cpp \
    dlgconnecttoserver.cpp \
    ../Cache/cachecoupontype.cpp \
    ../Base/defrest.cpp \
    ../Base/baseorder.cpp \
    dlgcarselection.cpp \
    ../Cache/cachecar.cpp \
    dlgpayment.cpp \
    dlgdeptholder.cpp \
    dlgtalonredeem.cpp \
    ../Cache/cacherestdebtholder.cpp \
    ../Cache/cachedocpayment.cpp \
    dlgprinttaxnew.cpp \
    ../Cache/cachecouponseria.cpp \
    dlgsalary.cpp \
    ../Base/appconfig.cpp \
    baseextendeddialog.cpp \
    c:/projects/NewTax/Src/printtaxn.cpp \
    sslsocket.cpp

HEADERS  += rface.h \
    ../Print/c5printing.h \
    ../Print/qrcodegen.hpp \
    restaurantc5print.h \
    ../Resort/database2.h \
    ../Resort/logwriter.h \
    branchstoremap.h \
    customerdisplay.h \
    winprinternames.h \
    c:/projects/NewTax/Src/printtaxn.h \
    dlgpassword.h \
    dlgprintmultiplefiscal.h \
    dlgsalarytotal.h \
    messagelist.h \
    rawmessage.h \
    rc.h \
    rlogin.h \
    rmessage.h \
    session.h \
    sessiondebtclose.h \
    debtpay.h \
    dlgpaydebt.h \
    dlgstoreinput.h \
    dlgstoreinputdoc.h \
    dlginventoryinput.h \
    dlginventoryinputdoc.h \
    dlgbreakageinput.h \
    dlgbreakageinputdoc.h \
    dlgshowstorage.h \
    dlgsessionopen.h \
    ../Base/base.h \
    ../Base/basedialog.h \
    ../Base/database.h \
    ../Base/defines.h \
    ../Base/preferences.h \
    ../Base/utils.h \
    ../Base/user.h \
    hall.h \
    rdesk.h \
    dishestable.h \
    splash.h \
    rchangelanguage.h \
    rchangemenu.h \
    rchangehall.h \
    rkeyboard.h \
    rdishcomment.h \
    dlgsmile.h \
    rtools.h \
    rnumbers.h \
    rmodifiers.h \
    ../Controls/ecolorlineedit.h \
    ../Controls/eqcheckbox.h \
    ../Controls/eqdateedit.h \
    ../Controls/eqlineedit.h \
    ../Controls/eqtextedit.h \
    ../Controls/eqtimeedit.h \
    ../Controls/trackcontrol.h \
    dlgreservation.h \
    ../Cache/cachebase.h \
    ../Cache/cachecreditcard.h \
    ../Cache/cacheguest.h \
    ../Cache/cacheguesttitle.h \
    ../Cache/cacheone.h \
    ../Cache/cachepaymentmode.h \
    ../Cache/cacherestdishmod.h \
    ../Cache/cacherestdishpart.h \
    ../Cache/cacherestdishtype.h \
    ../Cache/cacheresthall.h \
    ../Cache/cacherestmenu.h \
    ../Cache/cacherestprinters.h \
    ../Cache/cachereststore.h \
    ../Cache/cacheresttable.h \
    ../Cache/cacherights.h \
    ../Cache/cachetrackingtables.h \
    ../Cache/cacheusers.h \
    ../Cache/cacheusersgroups.h \
    ../Cache/cacheusersstate.h \
    ../Cache/cachevatmode.h \
    ../Controls/eqspinbox.h \
    ../Controls/eqtablewidget.h \
    dlgcomplexdish.h \
    ../Controls/epushbutton.h \
    ../Print/pdefaults.h \
    ../Base/logging.h \
    reportprint.h \
    ../Controls/eqcombobox.h \
    ../Cache/cachsex.h \
    ../Base/command.h \
    dlgbanketitems.h \
    ../Base/vauchers.h \
    dlglist.h \
    dlgdate.h \
    ../Controls/edateedit.h \
    ../Base/databaseresult.h \
    dlgvoidback.h \
    pprintreceipt.h \
    ../Base/baseuid.h \
    dlggettext.h \
    dlgconnecttoserver.h \
    ../Cache/cachecoupontype.h \
    ../Base/defrest.h \
    ../Base/baseorder.h \
    dlgcarselection.h \
    ../Cache/cachecar.h \
    dlgpayment.h \
    dlgdeptholder.h \
    dlgtalonredeem.h \
    ../Cache/cacherestdebtholder.h \
    ../Cache/cachedocpayment.h \
    dlgprinttaxnew.h \
    ../Cache/cachecouponseria.h \
    dlgsalary.h \
    ../Base/appconfig.h \
    ../Resort/message.h \
    baseextendeddialog.h \
    sslsocket.h \
    version.h

FORMS    += rface.ui \
    dlgpassword.ui \
    dlgprintmultiplefiscal.ui \
    dlgsalarytotal.ui \
    rlogin.ui \
    rmessage.ui \
    dlgsessionopen.ui \
    dlgpaydebt.ui \
    dlgstoreinput.ui \
    dlgstoreinputdoc.ui \
    dlginventoryinput.ui \
    dlginventoryinputdoc.ui \
    dlgbreakageinput.ui \
    dlgbreakageinputdoc.ui \
    dlgshowstorage.ui \
    rdesk.ui \
    splash.ui \
    rchangelanguage.ui \
    rchangemenu.ui \
    rchangehall.ui \
    rkeyboard.ui \
    rdishcomment.ui \
    dlgsmile.ui \
    rtools.ui \
    rnumbers.ui \
    rmodifiers.ui \
    dlgreservation.ui \
    dlgcomplexdish.ui \
    dlgbanketitems.ui \
    dlglist.ui \
    dlgdate.ui \
    dlgvoidback.ui \
    dlggettext.ui \
    dlgconnecttoserver.ui \
    dlgcarselection.ui \
    dlgpayment.ui \
    dlgdeptholder.ui \
    dlgtalonredeem.ui \
    dlgprinttaxnew.ui \
    dlgsalary.ui \
    ../Resort/message.ui \

LIBS += -lVersion
LIBS += -LC:/soft/OpenSSLWin64/lib/VC/x64/MD
LIBS += -lopenssl
LIBS += -llibcrypto
LIBS += -lwsock32
LIBS += -ladvapi32
LIBS += -lwinspool

TRANSLATIONS += \
    Restaurant.am.ts

RESOURCES += \
    res.qrc

DISTFILES += \
    increase_version.ps1 \
    stylesheet.qss \
    css \
    images/add.png

win32 {
    version_inc.target = version_inc
    version_inc.commands = powershell -NoProfile -ExecutionPolicy Bypass -File $$shell_path($$PWD/increase_version.ps1)
    QMAKE_EXTRA_TARGETS += version_inc
    PRE_TARGETDEPS += version_inc

    restaurant_qm.target = restaurant_qm
    restaurant_qm.commands = powershell -NoProfile -ExecutionPolicy Bypass -File $$shell_path($$PWD/compile_restaurant_qm.ps1)
    QMAKE_EXTRA_TARGETS += restaurant_qm
    PRE_TARGETDEPS += restaurant_qm
}


win32 {
    res_rc.depends += $$PWD/version.h
}

