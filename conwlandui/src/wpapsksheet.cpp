#include "wpapsksheet.h"
#include "wpapsktextedit.h"
#include <connectionlistitem.h>
#include <simpleframe.h>
#include <QFile>
#include <QRegExp>
#include <QStringList>
#include <QTextStream>

namespace ConnUi {

class WpaPskSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit WpaPskSheetPrivate(WpaPskSheet *q)
        : QObject(q),
          q_ptr(q)
    {
    }

public slots:
    void wpaPskKeyChanged()
    {
        WpaPskSheet *q = q_ptr;
        if (edit->text().isEmpty()) {
            q->setAcceptEnabled(false);
        } else {
            q->setAcceptEnabled(true);
        }
    }

public:
    WpaPskSheet *q_ptr;
    WpaPskTextEdit *edit;
};

WpaPskSheet::WpaPskSheet(const QString &ssid)
    : EasyWlanSheet(ssid),
      d_ptr(new WpaPskSheetPrivate(this))
{
    setStyleName("Inverted");
    createContent();
    setAcceptEnabled(false);
}

QList<MWidget *> WpaPskSheet::configurationWidgets()
{
    QList<MWidget *> widgets;

    ConnectionListItem *item = new ConnectionListItem("ImageCellSecurity", 0);
    item->setTypeImageName("icon-m-common-wlan");
    item->setLabel(ssid());
    item->setSecurityImageName("icon-s-wlan-wpa");
    item->setAcceptedMouseButtons(0);

    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_wpapsk"));
    d_ptr->edit = new WpaPskTextEdit(frame);
    d_ptr->edit->setStyleName("CommonSingleInputFieldLabeled");
    QObject::connect(d_ptr->edit, SIGNAL(textChanged()), d_ptr, SLOT(wpaPskKeyChanged()));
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

WpaPskSheet::~WpaPskSheet()
{
}

void WpaPskSheet::done(bool accepted)
{
    if (accepted && !d_ptr->edit->validateKey()) {
        d_ptr->edit->setFocus();
        return;
    }
    SimpleSheet::done(accepted);
}

QString WpaPskSheet::wpaPsk()
{
    return d_ptr->edit->text();
}

}

#include "wpapsksheet.moc"
