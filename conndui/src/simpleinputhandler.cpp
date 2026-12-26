// objdiff-rename: T.* T.clone1
#include "simpleinputhandler.h"
#include "simpleinputhandler_p.h"
#include <MBasicSheetHeader>
#include <MInputMethodState>
#include <MSceneWindow>
#include <MSheet>
#include <QAction>
#include <QGraphicsScene>
#include <QTimer>
#include <QValidator>

namespace ConnUi {

void SimpleInputHandlerPrivate::textEditGainedFocus()
{
    QPointer<MTextEdit> textEdit = textEditPointerForObject(sender());
    if (!textEdit) {
        qWarning("SheetInputHandlerPrivate::textEditGainedFocus() unknown sender!");
        return;
    }

    QString label("");
    if (textEdit == textEdits.last()) {
        QAction *action = getPositiveAction();
        if (action) {
            label = action->text();
        } else {
            label = qtTrId("qtn_comm_command_done");
        }
    } else {
        label = qtTrId("qtn_comm_next");
    }
    MInputMethodState::instance()->setExtendedAttribute(attributeExtensionId, "/keys", "actionKey", "label", label);
    MInputMethodState::instance()->setExtendedAttribute(attributeExtensionId, "/keys", "actionKey", "highlighted",
                                                        true);
    updateActionKey(textEdit);
}

SimpleInputHandler::SimpleInputHandler(QGraphicsWidget *widget)
    : QObject(widget),
      d_ptr(new SimpleInputHandlerPrivate(this, widget))
{
}

// NONMATCHING: one pointer compare has its operands swapped, in both copies of it (bisim equal)
void SimpleInputHandlerPrivate::textEditReturnPressed()
{
    QPointer<MTextEdit> textEdit = textEditPointerForObject(sender());
    if (!textEdit) {
        qWarning("SheetInputHandlerPrivate::textEditReturnPressed() unknown sender!");
    } else {
        int i = textEdits.indexOf(textEdit) + 1;
        while (i < textEdits.count() && !(textEdit = textEdits[i])) {
            i++;
        }
        if (textEdit && i < textEdits.count()) {
            textEdit->setFocus();
        } else {
            QAction *action = getPositiveAction();
            if (action) {
                action->trigger();
            } else {
                MInputMethodState::closeSoftwareInputPanel();
                if (textEdit) {
                    textEdit->clearFocus();
                }
            }
        }
    }
}

void SimpleInputHandlerPrivate::updateActionKey(MTextEdit *textEdit)
{
    bool enabled = true;
    if (textEdit == textEdits.last()) {
        QAction *action = getPositiveAction();
        if (action) {
            enabled = action->isEnabled();
        }
    }
    bool acceptable = !textEdit->validator() || textEdit->hasAcceptableInput();
    bool keyEnabled = enabled && acceptable;
    MInputMethodState::instance()->setExtendedAttribute(attributeExtensionId, "/keys", "actionKey", "enabled",
                                                        keyEnabled);
}

void SimpleInputHandlerPrivate::findTextEdits(QGraphicsItem *parent)
{
    if (!parent) {
        return;
    }
    foreach (QGraphicsItem *item, parent->childItems()) {
        MTextEdit *textEdit = qobject_cast<MTextEdit *>(item->toGraphicsObject());
        if (textEdit) {
            if (textEdit->isVisible()) {
                disconnect(textEdit, 0, this, 0);
                textEdit->attachToolbar(attributeExtensionId);
                // Kept in the order of the positions; the original compares x first.
                bool inserted = false;
                for (int i = 0; i < textEdits.count(); i++) {
                    QPointF pos = textEdit->scenePos();
                    QPointF other = textEdits.at(i)->scenePos();
                    if (pos.x() < other.x() || (pos.x() == other.x() && other.y() > pos.y())) {
                        textEdits.insert(i, textEdit);
                        inserted = true;
                        break;
                    }
                }
                if (!inserted) {
                    textEdits.append(textEdit);
                }
            }
        } else {
            findTextEdits(item);
        }
    }
}

SimpleInputHandlerPrivate::~SimpleInputHandlerPrivate()
{
    MInputMethodState::instance()->unregisterAttributeExtension(attributeExtensionId);
    attributeExtensionId = -1;
}

void SimpleInputHandlerPrivate::createTextEditList()
{
    timer->stop();
    if (widget && widget->scene()) {
        connect(widget->scene(), SIGNAL(changed(QList<QRectF>)), timer, SLOT(start()), Qt::UniqueConnection);
    }
    bool wasEmpty = textEdits.isEmpty();
    textEdits.clear();
    if (sheet && sheet->centralWidget()) {
        findTextEdits(sheet->centralWidget());
    } else if (widget) {
        disconnect(widget, 0, this, SLOT(createTextEditList()));
        findTextEdits(widget);
    }

    foreach (QPointer<MTextEdit> textEdit, textEdits) {
        if (textEdit) {
            connect(textEdit, SIGNAL(returnPressed()), this, SLOT(textEditReturnPressed()));
            connect(textEdit, SIGNAL(gainedFocus(Qt::FocusReason)), this, SLOT(textEditGainedFocus()));
            connect(textEdit, SIGNAL(textChanged()), this, SLOT(textEditTextChanged()));
        }
    }

    if (wasEmpty && !textEdits.isEmpty() && textEdits.first() && textEdits.first()->text().isEmpty()) {
        textEdits.first()->setFocus();
    }
}

QAction *SimpleInputHandlerPrivate::getPositiveAction()
{
    if (!sheet || !sheet->headerWidget()) {
        return 0;
    }
    MBasicSheetHeader *header = qobject_cast<MBasicSheetHeader *>(sheet->headerWidget());
    if (!header) {
        qWarning("SheetInputHandlerPrivate::getPositiveAction() unable to handle sheet header, "
                 "which is not MBasicSheetHeader!");
        return 0;
    }
    return header->positiveAction();
}

SimpleInputHandlerPrivate::SimpleInputHandlerPrivate(SimpleInputHandler *q, QGraphicsWidget *widget)
    : QObject(q),
      q_ptr(q),
      sheet(qobject_cast<MSheet *>(widget)),
      widget(widget),
      attributeExtensionId(-1)
{
    MSceneWindow *sceneWindow = qobject_cast<MSceneWindow *>(widget);
    if (sceneWindow) {
        if (sceneWindow->sceneWindowState() == MSceneWindow::Appeared) {
            createTextEditList();
        } else {
            connect(sceneWindow, SIGNAL(appeared()), this, SLOT(createTextEditList()));
        }
    } else {
        MWidget *mWidget = qobject_cast<MWidget *>(widget);
        if (!mWidget || mWidget->isOnDisplay()) {
            createTextEditList();
        } else {
            connect(mWidget, SIGNAL(displayEntered()), this, SLOT(createTextEditList()));
        }
    }

    attributeExtensionId = MInputMethodState::instance()->registerAttributeExtension(QString());
    timer = new QTimer(this);
    timer->setSingleShot(true);
    timer->setInterval(100);
    connect(timer, SIGNAL(timeout()), this, SLOT(createTextEditList()));
}

QPointer<MTextEdit> SimpleInputHandlerPrivate::textEditPointerForObject(QObject *object)
{
    if (textEdits.isEmpty()) {
        qWarning("SheetInputHandlerPrivate::textEditPointerForObject() without text edits!");
        return QPointer<MTextEdit>();
    }
    MTextEdit *textEdit = qobject_cast<MTextEdit *>(object);
    if (!textEdit) {
        qWarning("SheetInputHandlerPrivate::textEditPointerForObject() non-text edit object!");
        return QPointer<MTextEdit>();
    }
    QPointer<MTextEdit> pointer(textEdit);
    if (!textEdits.contains(pointer)) {
        qWarning("SheetInputHandlerPrivate::textEditPointerForObject() non recorded text edit!");
        return QPointer<MTextEdit>();
    }
    return pointer;
}

void SimpleInputHandlerPrivate::textEditTextChanged()
{
    QPointer<MTextEdit> textEdit = textEditPointerForObject(sender());
    if (!textEdit) {
        qWarning("SheetInputHandlerPrivate::textEditTextChanged() unknown sender!");
        return;
    }
    updateActionKey(textEdit);
}

SimpleInputHandler::~SimpleInputHandler()
{
}

}
