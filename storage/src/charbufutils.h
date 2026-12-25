#ifndef CHARBUFUTILS_H
#define CHARBUFUTILS_H

class charbufutils
{
public:
    //! Returns "path/name", allocated with new[]
    static char *appendPath(const char *path, const char *name);
};

#endif
