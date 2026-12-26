#ifndef SUMWIDGET_H
#define SUMWIDGET_H

#include <MStylableWidget>

class StorageData;

//! Total size of the storages that were added.
class SumWidget : public MStylableWidget    // sizeof 0x20
{
    Q_OBJECT

public:
    explicit SumWidget(QGraphicsItem *parent = 0);
    virtual ~SumWidget();

    void addStorageWidget(StorageData *data);
    void removeStorageWidget(StorageData *data);

public slots:
    void updateContent();

protected:
    virtual void enterDisplayEvent();

private:
    class Private;
    Private *d;     // 0x1c
};

#endif
