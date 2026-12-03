#ifndef MDCOL_TYPES
#define MDCOL_TYPES

#include <string/module.h>

typedef struct
{
    bool valid;
    str source_file;
} ProgramArgs;

typedef struct
{
    bool open;
    FILE* stream;
    int len;
    str path;
} FsRes;

typedef struct
{
    char sym;
    int count;
} ColorType;

typedef struct
{
    str* arr;
} StrBuilder;

#endif
