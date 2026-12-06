#include "internal.h"

#define DEFAULT_PAGE_SIZE 4096

static Arena LibMemory = {};
static Arena DynMemory = {};

static AllocContext LibMemCtx = {};
// TODO: do i need this pointer definition here, or is it a leftover?
StringMemory* StrMem;
static StringMemory LibStrings = {};

bool enough_space(Arena arena, int requiredSpace)
{
    return arena.capacity - arena.cursor >= requiredSpace;
}

int mem_avail()
{
    Arena mem = *(Arena*)MglibcAllocCtx->alloc;
    return mem.capacity - mem.cursor;
}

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
        arena_init(&LibMemory, pageCount * pageSize);
        LibMemCtx = ctx_init_default(&LibMemory);

        if (TEST_LIB_ENV)
        {
            // For testing
            str_pool_prepare(LibMemCtx, &LibStrings, 2);
            define_pool(0, 3072, .is_default = true);
            define_pool(1, 256, .is_print = true);
        }
        else
        {
            // we don't actually need string pooling
            str_pool_prepare(LibMemCtx, &LibStrings, 1);
            define_pool(0, 0, .is_default = true);
        }

        str_pool_finalize(LibMemCtx);

        DynMemory.capacity = LibMemory.capacity - LibMemory.cursor;
        DynMemory.memory = arena_use(&LibMemory, DynMemory.capacity);

        // we're overriding the previously used context, to set the
        // dyn memory, so we only use the section AFTER the strings!
        LibMemCtx = ctx_init_default(&DynMemory);
    }
}

void append_if_present(RegionList* result, ColorRegion reg, bool includeFilePos)
{
    // NOTE: this is again a special handling for the ANSI case
    //  Because if we test, we need to print the text also
    //  That is why we need the file positions, as well as every single region
    //  Else we can not print uncolored regions
    //
    //  But when the lib is using it, all this is not required, then we can just
    //  filter them out and save memory
    bool hasStyleInLibMode = not(includeFilePos) && reg.loc.style_id > 0;
    if (reg.file_pos.len > 0) // || hasStyleInLibMode)
    {
        // TODO: Can I maybe avoid checking on every single iteration?
        //  -> I mean perf is likely YAGNI, but it seems a bit icky
        if (includeFilePos)
        {
            if (enough_space(*(Arena*)MglibcAllocCtx->alloc, sizeof(reg)))
            {
                arr_append(result->regions, reg);
                result->count++;
            }
        }
        else if (enough_space(*(Arena*)MglibcAllocCtx->alloc, sizeof(reg.loc)))
        {
            arr_append(result->locations, reg.loc);
            result->count++;
        }
    }
}

/**
 * We don't need to save the sections in an array
 * It's completely unecessary and wast's a ton of space
 * Not saving them will save about 50% of memory
 */
void process_section(RegionList* result, HighlightSection cur,
                     bool includeFilePos)
{
    append_if_present(result, cur.trigger, includeFilePos);
    append_if_present(result, cur.text, includeFilePos);
    append_if_present(result, cur.terminator, includeFilePos);
}

// TODO: handle not including file pos
RegionList parse_md_highlights(const char* text, size_t len, ParserOpt opt)
{
    RegionList result = {};
    // init not called
    // if (LibMemory.capacity == 0) return result;

    arena_reset(&DynMemory);
    str content = {.chars = text, .len = len, .is_slice = true};

    result.mem.text = len;
    result.mem.avail = mem_avail();

    Tokenizer tok = tok_init(content);
    Sectionizer sec = sec_init();

    TokenPosition curTpos = {};

    Timer timer = {};
    timer_start(&timer);

    // PERF: TODO: handle via lookahead buffer
    while (curTpos.token.type != TOK_EOF)
    {
        curTpos = tok_next(&tok);
        if (enough_space(*(Arena*)MglibcAllocCtx->alloc, 2 * sizeof(curTpos)))
        {
            int err = arr_append(sec.tokens, curTpos);
        }
        else
        {
            // we're adding it to the result for debugging purposes
            // -> these are not processed further
            result.token_count++;

            // case, we skipped all others
            if (curTpos.token.type == TOK_EOF)
            {
                arr_append(sec.tokens, curTpos);
            }
        }

        if (result.token_count > 1000000) break;
    }
    sec.token_count = arr_len(sec.tokens);

    float tokenTime = timer_elapsed_ms(&timer);
    if (PROFILE) str_printc("Mem available: % B", fmt_n(mem_avail()));

    SectionResult sRes = {};
    while (not(sRes.eof))
    {
        sRes = sec_next(&sec);
        if (sRes.count == 1)
        {
            process_section(&result, sRes.sections[0], opt.include_file_pos);
        }
        else if (sRes.count == 2)
        {
            process_section(&result, sRes.sections[0], opt.include_file_pos);
            process_section(&result, sRes.sections[1], opt.include_file_pos);
        }
    }

    float sectionTime = timer_elapsed_ms(&timer);

    /* -1 because we're looking always at the next line
     * as if we're at the start of the line
     * and for the last line, this would be the line after
     * EOF, which we substract here
     */
    result.token_count += sec.token_count;
    result.line_count = sec.line_no - 1;

    int tokenCount = sec.token_count;
    result.mem.tokens_actual = tokenCount * sizeof(TokenPosition);
    result.mem.tokens_req = result.token_count * sizeof(TokenPosition);

    int memSize = sizeof(HighlightLoc);
    if (opt.include_file_pos) memSize += sizeof(FilePosition);
    result.mem.regions = result.count * memSize;

    if (PROFILE)
    {
        str_printc(
            "TextSize: %B | Mem Capacity: %B | Tokens: % (%B) | Regions: "
            "% (%B) | % B Left ",
            fmt_n(result.mem.text), fmt_n(result.mem.avail), fmt_n(tokenCount),
            fmt_n(result.mem.tokens_actual), fmt_n(result.count),
            fmt_n(result.mem.regions), fmt_n(mem_avail()));
        str_printc("Tokens: % ms | Regions: % ms", fmt_f(tokenTime, 3),
                   fmt_f(sectionTime, 3));
    }

    return result;
}
