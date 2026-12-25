#ifndef STORAGEDATA_H
#define STORAGEDATA_H

#include <QObject>

class MLabel;
class MProgressIndicator;
class QGraphicsGridLayout;

//! Usage of one file system with the widgets that show it.
class StorageData : public QObject    // sizeof 0xc
{
    Q_OBJECT

public:
    StorageData(const char *path, QObject *parent = 0);
    virtual ~StorageData();

    void updateUsageInfo();
    quint64 totalAvailableSpace();
    MProgressIndicator *progressIndicator() const;
    MLabel *sizeLabel() const;

    //! The layout with the size and the progress bar, the caller becomes its owner
    QGraphicsGridLayout *storageLayout() const;

public slots:
    void updateUsage();

private:
    class Private;
    Private *d;     // 0x8
};

#endif
