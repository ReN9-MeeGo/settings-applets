#ifndef REGIONCONF_H
#define REGIONCONF_H

// DRAFT made by tools/genheaders.py. "?" marks a return type that is not known yet.

#include <QString>

class FuncBase;

class RegionConf
{

public:
    RegionConf();
    virtual ~RegionConf();

public:
    void getAvailableRegions();    // ?
    void fillRegionList();    // ?
    void fastRegionName(const QString &);    // ?
    void readRegionConfig(FuncBase &);    // ?

private:
    // members: see notes
};

class FuncBase
{

public:
    virtual ~FuncBase();

private:
    // members: see notes
};

class ListFillerFunc : public FuncBase
{

public:
    virtual ~ListFillerFunc();
    virtual void operator()(QString &, QString &);    // ?

private:
    // members: see notes
};

class FinderFunc : public FuncBase
{

public:
    virtual ~FinderFunc();
    virtual void operator()(QString &, QString &);    // ?

private:
    // members: see notes
};

#endif
