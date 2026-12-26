#ifndef PREFIXTEXTEDIT_H
#define PREFIXTEXTEDIT_H

#include <MTextEdit>
#include "connduicommon_export.h"

namespace ConnUi {

class PrefixTextEditPrivate;

class CONNDUICOMMON_EXPORT PrefixTextEdit : public MTextEdit    // sizeof 0x20
{
    Q_OBJECT
    Q_PROPERTY(QString prefix READ prefix WRITE setPrefix)

public:
    explicit PrefixTextEdit(QGraphicsItem *parent = 0);
    virtual ~PrefixTextEdit();

    void setPrefix(const QString &prefix);
    QString prefix() const;

private:
    friend class PrefixTextEditPrivate;
    PrefixTextEditPrivate *d_ptr;    // 0x1c
};

}

#endif
