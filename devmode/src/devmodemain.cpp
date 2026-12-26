#include "devmodemain.h"
#include "devmodewidget.h"
#include <MLabel>
#include <MSeparator>
#include <QGraphicsLinearLayout>
#include <QTextCodec>

DevModeMain::DevModeMain(QGraphicsWidget *parent) :
    DcpWidget(parent)
{
    initMain();
}

DevModeMain::~DevModeMain()
{
}

void DevModeMain::initMain()
{
    QTextCodec::setCodecForCStrings(QTextCodec::codecForName("UTF-8"));

    header = new MLabel;
    header->setStyleName("CommonHeaderInverted");

    MSeparator *separator = new MSeparator;
    separator->setStyleName("CommonHeaderDividerInverted");

    widget = new DevModeWidget(this);

    QGraphicsLinearLayout *layout = new QGraphicsLinearLayout(Qt::Vertical);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addItem(header);
    layout->addItem(separator);
    layout->setItemSpacing(1, 18);
    layout->addItem(widget);
    layout->addStretch();
    setLayout(layout);

    retranslateUi();
}

void DevModeMain::retranslateUi()
{
    header->setText(qtTrId("qtn_devmode_appname"));
}
