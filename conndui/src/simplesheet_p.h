#ifndef SIMPLESHEET_P_H
#define SIMPLESHEET_P_H

#include <QObject>
#include <QString>

class MBasicSheetHeader;
class MLabel;
class QGraphicsLinearLayout;
class QGraphicsWidget;

namespace ConnUi {

class SimpleSheet;

class SimpleSheetPrivate : public QObject
{
    Q_OBJECT

public:
    SimpleSheetPrivate(SimpleSheet *q);
    virtual ~SimpleSheetPrivate();

    void createHeader();
    void createTitleLabel();
    void createCentralWidget();

    Q_DECLARE_PUBLIC(SimpleSheet)
    SimpleSheet *q_ptr;    // 0x8
    MBasicSheetHeader *header;    // 0xc
    MLabel *titleLabel;    // 0x10
    QString title;    // 0x14
    QGraphicsLinearLayout *layout;    // 0x18
    QGraphicsWidget *content;    // 0x1c
    bool acceptEnabled;    // 0x20
    bool accepted;    // 0x21
    bool rejected;    // 0x22

public slots:
    void setStyleNames();
    void disappeared();
};

}

#endif
