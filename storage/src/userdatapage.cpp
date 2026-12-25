#include "userdatapage.h"
#include <MLabel>
#include <QGraphicsLinearLayout>

class UserDataPage::Private     // empty
{
};

UserDataPage::UserDataPage(QGraphicsWidget *parent) :
    DcpWidget(parent),
    d(0)
{
    d = new Private;

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    setLayout(layout);

    MLabel *header = new MLabel("stuff under MyDocs");
    header->setStyleName("CommonHeaderInverted");
    layout->addItem(header);
    layout->addStretch();
}

UserDataPage::~UserDataPage()
{
    if (d) {
        delete d;
        d = 0;
    }
}
