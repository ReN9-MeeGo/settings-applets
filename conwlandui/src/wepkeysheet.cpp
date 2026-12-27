#include "wepkeysheet.h"
#include "wepkeytextedit.h"
#include <connectionlistitem.h>
#include <simpleframe.h>
#include <QFile>
#include <QRegExp>
#include <QStringList>
#include <QTextStream>

namespace ConnUi {

class WepKeySheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit WepKeySheetPrivate(WepKeySheet *q)
        : QObject(q),
          q_ptr(q)
    {
    }

public slots:
    void wepKeyChanged()
    {
        WepKeySheet *q = q_ptr;
        if (edit->text().isEmpty()) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

public:
    WepKeySheet *q_ptr;
    WepKeyTextEdit *edit;
};

WepKeySheet::WepKeySheet(const QString &ssid)
    : EasyWlanSheet(ssid),
      d_ptr(new WepKeySheetPrivate(this))
{
    setStyleName("Inverted");
    createContent();
    setAcceptEnabled(false);
}

QList<MWidget *> WepKeySheet::configurationWidgets()
{
    QList<MWidget *> widgets;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wep");
    item->setAcceptedMouseButtons(0);

    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wep_key"));
    d_ptr->edit = new WepKeyTextEdit(frame);
    d_ptr->edit->setStyleName("CommonSingleInputFieldLabeled");
    QObject::connect(d_ptr->edit, SIGNAL(textChanged()), d_ptr, SLOT(wepKeyChanged()));
    frame->setContent(d_ptr->edit);

#ifndef NON_MATCHING
    // Known keys: lines of "ssid key"
    QFile file("/usr/share/conn-dui-wlan/wlankeys.txt");
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream stream(&file);
        while (!stream.atEnd()) {
            QString line = stream.readLine();
            QStringList parts = line.split(QRegExp("\\s+"));
            if (parts.size() > 1) {
                if (parts[0] == ssid()) {
                    d_ptr->edit->insert(parts[1]);
                    break;
                }
            }
        }
        file.close();
    }

#endif
    widgets.append(item);
    widgets.append(frame);
    QObject::connect(d_ptr->edit, SIGNAL(returnPressed()), this, SLOT(accept()));
    return widgets;
}

WepKeySheet::~WepKeySheet()
{
}

void WepKeySheet::done(bool accepted)
{
    if (accepted && !d_ptr->edit->validateKey()) {
        d_ptr->edit->setFocus();
        return;
    }
    SimpleSheet::done(accepted);
}

QString WepKeySheet::wepKey()
{
    return d_ptr->edit->text();
}

}

#include "wepkeysheet.moc"
