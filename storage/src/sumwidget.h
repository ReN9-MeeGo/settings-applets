#ifndef SUMWIDGET_H
#define SUMWIDGET_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include <MStylableWidget>

class QGraphicsItem;
class StorageData;

class SumWidget : public MStylableWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit SumWidget(QGraphicsItem *);
    virtual ~SumWidget();
    virtual void enterDisplayEvent();

public slots:
    void updateContent();

public:
    void addStorageWidget(StorageData *);    // ?
    void removeStorageWidget(StorageData *);    // ?

private:
    // members: see notes
};

#endif
