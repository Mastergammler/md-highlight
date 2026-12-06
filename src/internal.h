#ifndef MDHIGH_INTERNAL
#define MDHIGH_INTERNAL

#include "types.h"

#include "colors.h"

#include "lib/module.h"
#include <alloc/module.h>
#include <measure/module.h>
#include <string/macros.h>
#include <string/module.h>

// sizeof includes null terminator
#define LITLEN(strLit) ((sizeof strLit) - 1)

typedef enum
{
    POOL_DEFAULT,
    POOL_PRINT,
    POOL_DISPLAY,
    POOL_count
} StrPools;

typedef struct
{
    // Timer timer;
    Arena mem;
    Arena dyn_mem;
    Arena lib_mem;
    AllocContext mem_ctx;
    StringMemory strings;

} Program;

extern Program Prog;

void init_program(uint64_t memory, uint64_t libMemory);

FsRes file_open(str path);
str file_read_all(str path);
void file_close(FsRes res);

StrBuilder strb_init();
void strb_add(str text, StrBuilder* builder, Arena* arrMem);
str strb_build(StrBuilder* builder);
void ansi_colorize_section(str content, HighlightSection section,
                           StrBuilder* strb);
void ansi_colorize_region(str content, ColorRegion region, StrBuilder* strb);

void debug_print_token(Tokenizer* tok, TokenPosition curTpos);
void debug_print_section(str content, HighlightSection cur);

#endif
