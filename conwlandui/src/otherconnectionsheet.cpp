#include "otherconnectionsheet.h"
#include "ssidtextedit.h"
#include <simpleframe.h>

namespace ConnUi {

class OtherConnectionSheetPrivate : public QObject
{
    Q_OBJECT

public:
    explicit OtherConnectionSheetPrivate(OtherConnectionSheet *q)
        : QObject(q),
          q_ptr(q)
    {
    }

public slots:
    void ssidChanged()
    {
        q_ptr->setAcceptEnabled(!edit->text().isEmpty());
    }

public:
    OtherConnectionSheet *q_ptr;
    SSIDTextEdit *edit;
};

OtherConnectionSheet::OtherConnectionSheet()
    : EasyWlanSheet(""),
      d_ptr(new OtherConnectionSheetPrivate(this))
{
    setTitle(qtTrId("qtn_conn_sic_other_title"));
    setStyleName("Inverted");
    createContent();
    setAcceptEnabled(false);
}

QList<MWidget *> OtherConnectionSheet::configurationWidgets()
{
    QList<MWidget *> widgets;
    SimpleFrame *frame = new SimpleFrame(qtTrId("qtn_conn_ssid"));
    d_ptr->edit = new SSIDTextEdit;
    d_ptr->edit->setStyleName("CommonSingleInputFieldLabeled");
    frame->setContent(d_ptr->edit);
    QObject::connect(d_ptr->edit, SIGNAL(textChanged()), d_ptr, SLOT(ssidChanged()));
    QObject::connect(d_ptr->edit, SIGNAL(returnPressed()), this, SLOT(accept()));
    widgets.append(frame);
    return widgets;
}

OtherConnectionSheet::~OtherConnectionSheet()
{
}

void OtherConnectionSheet::done(bool accepted)
{
    if (accepted && !d_ptr->edit->validateKey()) {
        d_ptr->edit->setFocus();
        return;
    }
    SimpleSheet::done(accepted);
}

QString OtherConnectionSheet::ssid()
{
    return d_ptr->edit->text();
}

}

#include "otherconnectionsheet.moc"
