#include "internal.h"

str COLOR_TABLE[HL_count];

// NOTE: Negative values lead to problems!
static TokenType TEST_TABLE[255] = {
    ['\n'] = TOK_NL,       ['*'] = TOK_STAR,   ['='] = TOK_EQ,
    ['`'] = TOK_TICK,      ['#'] = TOK_HASH,   ['['] = TOK_BOPEN,
    [']'] = TOK_BCLOSE,    ['~'] = TOK_STRIKE, ['>'] = TOK_CARRET_GT,
    ['<'] = TOK_CARRET_LT, [' '] = TOK_SPACE,  ['"'] = TOK_QUOTE,
    ['-'] = TOK_DASH,      ['.'] = TOK_DOT,    [':'] = TOK_COLON,
    ['|'] = TOK_PIPE,
};

ProgramArgs read_args(int argc, char** argv)
{
    ProgramArgs args = {};
    if (argc >= 2)
    {
        args.source_file = str_static(argv[1]);
        args.valid = true;
    }

    return args;
}

/* testing non mglibc environment */
int main_runlib(int argc, char** argv)
{
    init(6);

    ProgramArgs args = read_args(argc, argv);
    if (NOT(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    str content = file_read_all(args.source_file);

    if (PROFILE)
        str_printc("File: % (% B)", fmt_s(args.source_file),
                   fmt_n(content.len));

    RegionList list =
        parse_md_highlights(content.chars, content.len, (ParserOpt){});

    str_printc("Got % sections", fmt_n(list.count));
    for (int i = 0; i < list.count; i++)
    {
        str_printc("Section: [%] %:% - %:%", fmt_n(list.locations[i].style_id),
                   fmt_n(list.locations[i].start_line),
                   fmt_n(list.locations[i].start_col),
                   fmt_n(list.locations[i].end_line),
                   fmt_n(list.locations[i].end_col));
    }

    return 0;
}

// STFO: Can i just color the symbols with the bg color or something to hide
//  them, without actually having to remove them?
int main_ansi(int argc, char** argv)
{
    init_program(64 * 4048, 6 * 4048);
    ansi_init_color_table();
    ProgramArgs args = read_args(argc, argv);

    if (NOT(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    str content = file_read_all(args.source_file);

    Timer timer = {};
    timer_start(&timer);
    StrBuilder strb = strb_init();

    RegionList list = parse_md_highlights(
        content.chars, content.len, (ParserOpt){.include_file_pos = true});

    // changing allocator to dyn memory, instead of lib one
    Prog.mem_ctx = ctx_init_default(&Prog.dyn_mem);
    for (int i = 0; i < list.count; i++)
    {
        ansi_colorize_region(content, list.regions[i], &strb);
    }

    float tokenizingTime = -1;
    float sectionizingTime = timer_elapsed_ms(&timer);
    float parsingTime = timer_ms_since_start(&timer);

    str_print(strb_build(&strb));
    float strbTime = timer_elapsed_ms(&timer);

    str_printc("| % ms Tokens | % ms Coloring | % ms Parsing | % ms Print",
               fmt_f(tokenizingTime, 3), fmt_f(sectionizingTime, 3),
               fmt_f(parsingTime, 3), fmt_f(strbTime, 3));
    str_printc(">> File size: % :: % lines :: % Tokens (% KB Storage)",
               fmt_n(content.len),

               /* -1 because we're looking always at the next line
                * as if we're at the start of the line
                * and for the last line, this would be the line after
                * EOF, which we substract here
                */
               fmt_n(list.line_count), fmt_n(list.token_count),
               fmt_n(list.token_count * sizeof(Token) / 1024));

    return 0;
}

int main(int argc, char** argv)
{
    if (TEST_LIB_ENV)
        return main_runlib(argc, argv);
    else
        return main_ansi(argc, argv);
}

// FIXME: CRASH - when the text contains a % it tries to find a formatter
//  -> But there is ofc none there, how can I fix this?
//  => Allow a NO_FORMAT mode, that just treats everything as raw string
//     input
//  strb_build()
