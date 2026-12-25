#ifndef ACTIVESTORAGEWIDGET_H
#define ACTIVESTORAGEWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MBasicListItem>
#include <QString>

class QGraphicsItem;
class QGraphicsLayout;

class ActiveStorageWidget : public MBasicListItem    // sizeof 0x24
{
    Q_OBJECT

public:
    ActiveStorageWidget(const char *, QString, QGraphicsItem *);
    virtual ~ActiveStorageWidget();
    virtual QGraphicsLayout *createLayout();

public:
    void storageData() const;    // ?

private:
    // members: see notes
};

#endif
