// PROVISIONAL: the part of libndefhelper1 that nfctagreadpermissiondialog uses. No SDK header
// exists; the signature is the exported symbol, the return type follows from its use.
#ifndef URINDEFRECORD_H
#define URINDEFRECORD_H

class QByteArray;

class URINDEFRecord
{
public:
    const QByteArray &getURI() const;
};

#endif
