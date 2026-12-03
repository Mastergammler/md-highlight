#include "internal.h"

str token_type(TokenType type)
{
    switch (type)
    {
        case TOK_SPACE: return str_static("SPACE");
        case TOK_HASH: return str_static("HASH");
        case TOK_TEXT: return str_static("TEXT");
        case TOK_NL: return str_static("NL");
        case TOK_EOF: return str_static("EOF");
        case TOK_EQ: return str_static("EQ");
        case TOK_STAR: return str_static("STAR");
        case TOK_TICK: return str_static("TICK");
        case TOK_DASH: return str_static("DASH");
        case TOK_COLON: return str_static("COLON");
        case TOK_BOPEN: return str_static("BOPEN");
        case TOK_BCLOSE: return str_static("BCLOSE");
        case TOK_NUM: return str_static("NUM");
        case TOK_DOT: return str_static("DOT");
        case TOK_NONE: return str_static(">> NONE <<");
        default: return str_formatc("TODO(%)", fmt_n(type));
    }
}

void debug_print_token(Tokenizer* tok, TokenPosition curTpos)
{
    if (DEBUG)
    {
        str dbgText = curTpos.token.type != TOK_NL
                          ? str_sub(tok->text, curTpos.start_pos,
                                    curTpos.start_pos + curTpos.len)
                          : str_static("<nl>");
        str_printc("Token: [%|%] '%'", fmt_s(token_type(curTpos.token.type)),
                   fmt_n(curTpos.token.count), fmt_s(dbgText));
    }
}

static char NL_LIT[] = "<nl>";
static str NL = {.len = LITLEN(NL_LIT),
                 .chars = NL_LIT,
                 .is_static = true,
                 .null_terminated = true};

void debug_print_section(str content, HighlightSection cur)
{
    str trigText = str_replch(str_sub(content, cur.trigger.start_pos,
                                      cur.trigger.start_pos + cur.trigger.len),
                              '\n', NL);
    str textText = str_replch(
        str_sub(content, cur.text.start_pos, cur.text.start_pos + cur.text.len),
        '\n', NL);
    str termText =
        str_replch(str_sub(content, cur.terminator.start_pos,
                           cur.terminator.start_pos + cur.terminator.len),
                   '\n', NL);

    str_printc("\n% (%:% - %:%) '%'", fmt_n(cur.trigger.style_id),
               fmt_n(cur.trigger.start_line), fmt_n(cur.trigger.start_col),
               fmt_n(cur.trigger.end_line), fmt_n(cur.trigger.end_col),
               fmt_s(trigText));

    str_printc(">> | % (%:% - %:%) '%'", fmt_n(cur.text.style_id),
               fmt_n(cur.text.start_line), fmt_n(cur.text.start_col),
               fmt_n(cur.text.end_line), fmt_n(cur.text.end_col),
               fmt_s(textText));
    str_printc(">> | % (%:% - %:%) '%'", fmt_n(cur.terminator.style_id),
               fmt_n(cur.terminator.start_line),
               fmt_n(cur.terminator.start_col), fmt_n(cur.terminator.end_line),
               fmt_n(cur.terminator.end_col), fmt_s(termText));
    str_pool_reset((StrPoolOptions){.pool_idx = POOL_DEFAULT});
}
