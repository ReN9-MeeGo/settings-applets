#include "nfcapplet.h"
#include "nfcbrief.h"
#include "nfcwidget.h"
#include "nfcadapter.h"
#include <MAction>
#include <MLocale>

Q_EXPORT_PLUGIN2(nfcapplet, ConnUi::NfcApplet)

namespace ConnUi {

NfcApplet::NfcApplet()
    : adapter(0)
{
    adapter = NfcAdapter::defaultAdapter();
}

NfcApplet::~NfcApplet()
{
    delete adapter;
}

void NfcApplet::init()
{
    MLocale locale;
    locale.installTrCatalog("conn-dui-nfc");
    MLocale::setDefault(locale);
}

DcpWidget *NfcApplet::constructWidget(int)
{
    return mainPage();
}

DcpWidget *NfcApplet::mainPage()
{
    if (!widget) {
        widget = new NfcWidget(adapter);
    }
    return widget;
}

DcpBrief *NfcApplet::constructBrief(int)
{
    return new NfcBrief(0);
}

QString NfcApplet::title() const
{
    return QString();
}

QVector<MAction *> NfcApplet::viewMenuItems()
{
    return QVector<MAction *>();
}

}
