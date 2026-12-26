#ifndef DISPLAYWIDGET_H
#define DISPLAYWIDGET_H

#include "displaylangitem.h"
#include "systemcontrol.h"
#include <MAbstractCellCreator>
#include <MSheet>
#include <QModelIndex>

class MDismissEvent;
class MLabel;
class MList;
class MMessageBox;
class MModalSceneWindow;
class QGraphicsLinearLayout;

//! Creates the languages, with the text of the live filter highlighted.
class DisplayLangCellCreator : public MAbstractCellCreator<DisplayLangItem>    // sizeof 0x1c
{
public:
    DisplayLangCellCreator();

    virtual void updateCell(const QModelIndex &index, MWidget *cell) const;

    void setHighlightText(const QString &text) { highlightText = text; }

private:
    QString formatText(QString text) const;

    QString highlightText;      // 0x14
    QString highlightStyle;     // 0x18
};

//! Sheet to select a language.
class DisplayWidget : public MSheet    // sizeof 0x40
{
    Q_OBJECT

public:
    DisplayWidget();
    virtual ~DisplayWidget();

    QString title() const;

    virtual void polishEvent();
    virtual void retranslateUi();

protected:
    virtual void dismissEvent(MDismissEvent *event);

protected slots:
    virtual void onLanguageSelected();
    void onItemClicked(const QModelIndex &index);
    void onChangeLanguageDialogAccepted();
    void onChangeLanguageDialogRejected();
    void startSpinner();
    void changeLanguageAndClose();
    void changeOrientation(M::Orientation orientation);
    void scrollToSelected();
    void liveFilteringTextChangedSlot();
    void hideEmptyTextEdit();
    void filteringVKBSlot();
    void showTextEdit(bool show);
    void displayEnteredSlot();
    void showFullScreenMessage(const QString &label1, const QString &label2);
    void acceptLanguage();
    void cancelSheet();
    void hideVKB();

private:
    void initWidget();
    void addHeader();
    void retranslateUiWidgets();
    void setDoneButtonEnabled(bool enabled);
    void selectCurrentLanguage();
    void selectItem(const QModelIndex &index);
    QModelIndex currentLanguageProxyIndex();
    QModelIndex langIdProxyIdx(const QString &language);
    //! Maps an index of the language model through the proxy models of the list
    QModelIndex translateModelIndex(const QModelIndex &index);
    MMessageBox *changeLanguageDialog();
    QGraphicsLinearLayout *getLayout();

    DisplayLangCellCreator *cellCreator;    // 0x1c
    MList *list;                            // 0x20
    MMessageBox *dialog;                    // 0x24
    MModalSceneWindow *spinner;             // 0x28
    SystemControl systemControl;            // 0x2c
    bool selectable;                        // 0x34, false during a change
    MLabel *titleLabel;                     // 0x38
    QString selectedLanguage;               // 0x3c
};

#endif
