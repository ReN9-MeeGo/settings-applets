#ifndef STORAGEWIDGET_H
#define STORAGEWIDGET_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <MStylableWidget>
#include <QString>

class QGraphicsItem;

class StorageWidget : public MStylableWidget    // sizeof 0x20
{

public:
    StorageWidget(const char *, QString, QGraphicsItem *);
    virtual ~StorageWidget();

public:
    void storageData() const;    // ?

private:
    // members: see notes
};

#endif
