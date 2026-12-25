#ifndef ACTIVESTORAGEWIDGET_H
#define ACTIVESTORAGEWIDGET_H

#include <MBasicListItem>

class StorageData;

//! Storage row that can be clicked, with a drill down arrow.
class ActiveStorageWidget : public MBasicListItem    // sizeof 0x24
{
    Q_OBJECT

public:
    ActiveStorageWidget(const char *path, QString title, QGraphicsItem *parent = 0);
    virtual ~ActiveStorageWidget();

    StorageData *storageData() const;

protected:
    virtual QGraphicsLayout *createLayout();

private:
    class Private;
    Private *d;     // 0x20
};

#endif
