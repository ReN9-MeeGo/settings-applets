#ifndef STORAGEWIDGET_H
#define STORAGEWIDGET_H

#include <MStylableWidget>

class StorageData;

//! Storage row with a title, the usage and a progress bar.
class StorageWidget : public MStylableWidget    // sizeof 0x20
{
public:
    StorageWidget(const char *path, QString title, QGraphicsItem *parent = 0);
    virtual ~StorageWidget();

    StorageData *storageData() const;

private:
    class Private;
    Private *d;     // 0x1c
};

#endif
