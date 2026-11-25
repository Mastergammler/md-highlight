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

// STFO: Can i just color the symbols with the bg color or something to hide
//  them, without actually having to remove them?
int main(int argc, char** argv)
{
    init_program(64 * 4048);
    init_color_table();
    ProgramArgs args = read_args(argc, argv);

    if (NOT(args.valid))
    {
        str_printc("Usage: <md-file>");
        return -1;
    }

    str content = file_read_all(args.source_file);

    Timer timer = {};
    timer_start(&timer);

    Tokenizer tok = tok_init(content);
    Sectionizer sec = sec_init();
    StrBuilder strb = strb_init();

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
        ansi_colorize(content, cur, &strb);
    }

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
               fmt_n(sec.line_no - 1), fmt_n(sec.token_count),
               fmt_n(sec.token_count * sizeof(TokenPosition) / 1024));

    return 0;
}

// FIXME: CRASH - when the text contains a % it tries to find a formatter
//  -> But there is ofc none there, how can I fix this?
//  => Allow a NO_FORMAT mode, that just treats everything as raw string
//     input
//  strb_build()
