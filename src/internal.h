#ifndef SMATCH_INTERNAL
#define SMATCH_INTERNAL

#include "types.h"

#include "colors.h"

#include <alloc/module.h>
#include <measure/module.h>
#include <string/macros.h>
#include <string/module.h>

#define DEBUG false
#define NOT(expr) !(expr)
#define not(expr) !(expr)
#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))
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
    AllocContext mem_ctx;
    StringMemory strings;

} Program;

extern Program Prog;

void init_program(uint64_t memory);

FsRes file_open(str path);
str file_read_all(str path);
void file_close(FsRes res);

Tokenizer tok_init(str content);
TokenPosition tok_next(Tokenizer* tok);
SectionResult sec_next(Sectionizer* sec);
Sectionizer sec_init();

StrBuilder strb_init();
void strb_add(str text, StrBuilder* builder, Arena* arrMem);
str strb_build(StrBuilder* builder);
void ansi_colorize(str content, HighlightSection section, StrBuilder* strb);

void debug_print_token(Tokenizer* tok, TokenPosition curTpos);
void debug_print_section(str content, HighlightSection cur);

#endif
