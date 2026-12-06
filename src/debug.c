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
    str trigText = str_replch(
        str_sub(content, cur.trigger.file_pos.start_pos,
                cur.trigger.file_pos.start_pos + cur.trigger.file_pos.len),
        '\n', NL);
    str textText =
        str_replch(str_sub(content, cur.text.file_pos.start_pos,
                           cur.text.file_pos.start_pos + cur.text.file_pos.len),
                   '\n', NL);
    str termText =
        str_replch(str_sub(content, cur.terminator.file_pos.start_pos,
                           cur.terminator.file_pos.start_pos +
                               cur.terminator.file_pos.len),
                   '\n', NL);

    str_printc("\n% (%:% - %:%) '%'", fmt_n(cur.trigger.loc.style_id),
               fmt_n(cur.trigger.loc.start_line),
               fmt_n(cur.trigger.loc.start_col),
               fmt_n(cur.trigger.loc.end_line), fmt_n(cur.trigger.loc.end_col),
               fmt_s(trigText));

    str_printc(">> | % (%:% - %:%) '%'", fmt_n(cur.text.loc.style_id),
               fmt_n(cur.text.loc.start_line), fmt_n(cur.text.loc.start_col),
               fmt_n(cur.text.loc.end_line), fmt_n(cur.text.loc.end_col),
               fmt_s(textText));
    str_printc(">> | % (%:% - %:%) '%'", fmt_n(cur.terminator.loc.style_id),
               fmt_n(cur.terminator.loc.start_line),
               fmt_n(cur.terminator.loc.start_col),
               fmt_n(cur.terminator.loc.end_line),
               fmt_n(cur.terminator.loc.end_col), fmt_s(termText));
    str_pool_reset((StrPoolOptions){.pool_idx = POOL_DEFAULT});
}
