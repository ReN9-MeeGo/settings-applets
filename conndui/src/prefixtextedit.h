#ifndef PREFIXTEXTEDIT_H
#define PREFIXTEXTEDIT_H

// Draft from tools/genheaders.py with changes by hand. "?" marks a return type that is not known yet.

#include "connduicommon_export.h"
#include <MTextEdit>
#include <QObject>
#include <QString>

class QGraphicsItem;

namespace ConnUi {

class PrefixTextEditPrivate : public QObject
{
    Q_OBJECT

public:
    virtual ~PrefixTextEditPrivate();

public slots:
    void updateTextLeftMargin();

private:
    // members: see notes
};

class CONNDUICOMMON_EXPORT PrefixTextEdit : public MTextEdit
{
    Q_OBJECT
    Q_PROPERTY(QString prefix READ prefix WRITE setPrefix)

public:
    explicit PrefixTextEdit(QGraphicsItem *);
    virtual ~PrefixTextEdit();

public:
    void setPrefix(const QString &);
    QString prefix() const;

private:
    // members: see notes
};

}

#endif
