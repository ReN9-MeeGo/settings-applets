#ifndef SIMPLEINPUTHANDLER_P_H
#define SIMPLEINPUTHANDLER_P_H

#include <MTextEdit>
#include <QList>
#include <QObject>
#include <QPointer>

class MSheet;
class QAction;
class QGraphicsItem;
class QGraphicsWidget;
class QTimer;

namespace ConnUi {

class SimpleInputHandler;

class SimpleInputHandlerPrivate : public QObject
{
    Q_OBJECT

public:
    SimpleInputHandlerPrivate(SimpleInputHandler *q, QGraphicsWidget *widget);
    virtual ~SimpleInputHandlerPrivate();

    void findTextEdits(QGraphicsItem *parent);
    QPointer<MTextEdit> textEditPointerForObject(QObject *object);
    QAction *getPositiveAction();
    void updateActionKey(MTextEdit *textEdit);

    SimpleInputHandler *q_ptr;    // 0x8
    MSheet *sheet;    // 0xc
    QGraphicsWidget *widget;    // 0x10
    QList<QPointer<MTextEdit> > textEdits;    // 0x14
    int attributeExtensionId;    // 0x18
    QTimer *timer;    // 0x1c

public slots:
    void createTextEditList();
    void textEditReturnPressed();
    void textEditGainedFocus();
    void textEditTextChanged();
};

}

#endif
