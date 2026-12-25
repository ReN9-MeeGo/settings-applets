#ifndef DISPLAYWIDGET_H
#define DISPLAYWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MAbstractCellCreator>
#include <MSheet>
#include <QModelIndex>
#include <QString>
#include "displaylangitem.h"

class MDismissEvent;
class MWidget;

class DisplayWidget : public MSheet    // sizeof 0x40
{
    Q_OBJECT

public:
    DisplayWidget();
    virtual ~DisplayWidget();
    virtual void polishEvent();
    virtual void retranslateUi();
    virtual void dismissEvent(MDismissEvent *);

protected slots:
    virtual void onLanguageSelected();
    void onItemClicked(const QModelIndex &);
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

public:
    void initWidget();    // ?
    void selectCurrentLanguage();    // ?
    void currentLanguageProxyIndex();    // ?
    void langIdProxyIdx(const QString &);    // ?
    void translateModelIndex(const QModelIndex &);    // ?
    void changeLanguageDialog();    // ?
    void retranslateUiWidgets();    // ?
    void addHeader();    // ?
    void selectItem(const QModelIndex &);    // ?
    void setDoneButtonEnabled(bool);
    void getLayout();    // ?
    void title() const;    // ?

private:
    // members: see notes
};

class DisplayLangCellCreator : public MAbstractCellCreator<DisplayLangItem>    // sizeof 0x1c
{

public:
    DisplayLangCellCreator();
    virtual ~DisplayLangCellCreator();
    virtual void updateCell(const QModelIndex &, MWidget *) const;    // ?

public:
    void formatText(QString) const;    // ?

private:
    // members: see notes
};

#endif
