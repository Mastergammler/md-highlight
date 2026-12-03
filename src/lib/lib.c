#include "internal.h"

#define DEFAULT_PAGE_SIZE 4096

static Arena LibMemory = {};
static AllocContext LibMemCtx = {};
// TODO: do i need this pointer definition here, or is it a leftover?
StringMemory* StrMem;
static StringMemory LibStrings = {};

/*
 * Wiring up array & string pool usage
 */
void init(int pageCount)
{
    if (pageCount < 1) pageCount = 1;
    long pageSize = sysconf(_SC_PAGESIZE);
    if (pageSize <= 0) pageSize = DEFAULT_PAGE_SIZE;

    // we only allocate, if we're in a environment where mglibc was not
    // initialized yet. Else we expect that the calling program controls
    // the memory and sizes
    if (!MglibcAllocCtx)
    {
        MglibcAllocCtx = &LibMemCtx;
        LibMemCtx = ctx_init_default(&LibMemory);
        arena_init(&LibMemory, pageCount * pageSize);

        // we don't actually need string pooling
        str_pool_prepare(LibMemCtx, &LibStrings, 1);
        define_pool(0, 2024, .is_default = true);
        str_pool_finalize(LibMemCtx);
    }
}

RegionList parse_md_highlights(const char* text, size_t len)
{
    RegionList result = {};
    // init not called
    // if (LibMemory.capacity == 0) return result;

    arena_reset(&LibMemory);
    str content = {.chars = text, .len = len, .is_slice = true};

    Tokenizer tok = tok_init(content);
    Sectionizer sec = sec_init();

    TokenPosition curTpos = {};

    while (curTpos.token.type != TOK_EOF)
    {
        curTpos = tok_next(&tok);
        int err = arr_append(sec.tokens, curTpos);
    }
    sec.token_count = arr_len(sec.tokens);

    HighlightSection* secArr = NULL;

    SectionResult sRes = {};
    while (not(sRes.eof))
    {
        sRes = sec_next(&sec);
        if (sRes.count == 1)
        {
            arr_append(secArr, sRes.sections[0]);
        }
        else if (sRes.count == 2)
        {
            arr_append(secArr, sRes.sections[0]);
            arr_append(secArr, sRes.sections[1]);
        }
    }

    // TODO: how does this use my own arena etc?
    //  -> how would that work? It should use the default allocator
    //  -> Which I need to set in the init I think
    for (int i = 0; i < arr_len(secArr); i++)
    {
        HighlightSection cur = secArr[i];

        if (cur.trigger.len > 0)
        {
            arr_append(result.sections, cur.trigger);
            result.count++;
        }
        if (cur.text.len > 0)
        {
            arr_append(result.sections, cur.text);
            result.count++;
        }
        if (cur.terminator.len > 0)
        {
            arr_append(result.sections, cur.terminator);
            result.count++;
        }
    }

    /* -1 because we're looking always at the next line
     * as if we're at the start of the line
     * and for the last line, this would be the line after
     * EOF, which we substract here
     */
    result.token_count = sec.token_count;
    result.line_count = sec.line_no - 1;

    // TODO: figure out actual memory use

    return result;
}
