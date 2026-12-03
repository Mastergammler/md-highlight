#include "internal.h"

str COLOR_TABLE[HL_count];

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
int main(int argc, char** argv)
{
    //   init(32);

    // init_program(64 * 4048);
    // ansi_init_color_table();
    ProgramArgs args = read_args(argc, argv);

    if (NOT(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    str content = file_read_all(args.source_file);
    RegionList list = parse_md_highlights(content.chars, content.len);

    for (int i = 0; i < list.count; i++)
    {
        str_printc("Section: %:% - %\n", fmt_n(list.sections[i].start_line),
                   fmt_n(list.sections[i].start_col),
                   fmt_n(list.sections[i].style_id));
    }

    return 0;
}

// STFO: Can i just color the symbols with the bg color or something to hide
//  them, without actually having to remove them?
int main2(int argc, char** argv)
{
    init_program(64 * 4048);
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

    init(0);
    RegionList list = parse_md_highlights(content.chars, content.len);
    /*Tokenizer tok = tok_init(content);
    Sectionizer sec = sec_init();

    // collect tokens
    TokenPosition curTpos = {};

    while (curTpos.token.type != TOK_EOF)
    {
        curTpos = tok_next(&tok);
        debug_print_token(&tok, curTpos);
        int err = arr_append(sec.tokens, curTpos);
    }
    sec.token_count = arr_len(sec.tokens);
    float tokenizingTime = timer_elapsed_ms(&timer);

    HighlightSection* secArr = NULL;

    SectionResult sRes = {};
    while (NOT(sRes.eof))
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

    for (int i = 0; i < arr_len(secArr); i++)
    {
        HighlightSection cur = secArr[i];
        // debug_print_section(content, cur);
        ansi_colorize_section(content, cur, &strb);
    }*/

    for (int i = 0; i < list.count; i++)
    {
        ansi_colorize_region(content, list.sections[i], &strb);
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
               fmt_n(list.token_count * sizeof(TokenPosition) / 1024));

    return 0;
}

// FIXME: CRASH - when the text contains a % it tries to find a formatter
//  -> But there is ofc none there, how can I fix this?
//  => Allow a NO_FORMAT mode, that just treats everything as raw string
//     input
//  strb_build()
