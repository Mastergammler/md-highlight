#include "internal.h"

bool matches(Token hlToken, Token cur)
{
    return cur.type == hlToken.type &&
           (cur.count == hlToken.count || hlToken.count == COUNT_WILDCARD);
}

bool other_than(Token hlToken, Token cur)
{
    return !(matches(hlToken, cur));
}

void sec_count_tokens(Sectionizer* sec)
{
    TokenPosition curT = sec->tokens[sec->pos_idx];
    if (curT.token.type == TOK_NL)
    {
        sec->line_no += curT.token.count;
        sec->col = 1;
    }
    else
    {
        sec->col += curT.token.count;
    }
}

TokenPosition sec_consume_token(Sectionizer* sec)
{
    if (sec->pos_idx < sec->token_count)
    {
        // count the current token, so before advancing!
        sec_count_tokens(sec);
        sec->pos_idx++;
        // every time we consume something, we need to count it also!
    }

    // FIXME: this could theoretically crash if I try to access the token after
    // it -> because usually it's the EOF token that we user here
    return sec->tokens[sec->pos_idx];
}

Sectionizer sec_init()
{
    return (Sectionizer){.line_no = 1, .col = 1};
}

void set_section_start(Sectionizer* sec, ColorRegion* col)
{
    TokenPosition tpos = sec->tokens[sec->pos_idx];
    col->start_line = sec->line_no;
    col->start_col = sec->col;
    col->start_pos = tpos.start_pos;

    if (DEBUG)
        str_printc("StartPos % for token % (tokenidx %/%)",
                   fmt_n(tpos.start_pos), fmt_n(tpos.token.type),
                   fmt_n(sec->pos_idx), fmt_n(sec->token_count));
}

void set_section_end(Sectionizer* sec, ColorRegion* col)
{
    // TODO: ASSERT this
    if (sec->pos_idx >= sec->token_count) return;

    TokenPosition tpos = sec->tokens[sec->pos_idx];
    // diff between the start token, and the token after we switch
    col->len = tpos.start_pos - col->start_pos;
    col->end_line = sec->line_no;
    col->end_col = sec->col;

    if (DEBUG)
        str_printc("EndPos % for token % (tokenidx %/%)", fmt_n(tpos.start_pos),
                   fmt_n(tpos.token.type), fmt_n(sec->pos_idx),
                   fmt_n(sec->token_count));
}

HighlightResult search_highlight(Sectionizer* sec)
{
    TokenPosition curT = sec->tokens[sec->pos_idx];
    if (curT.token.type == TOK_EOF) return (HighlightResult){.eof = true};

    for (int i = 0; i < LEN(HIGHLIGHTS); i++)
    {
        Highlight hl = HIGHLIGHTS[i];

        if (hl.any_text)
        {
            Token trig = hl.pattern[hl.trig_idx];
            Token term = hl.pattern[hl.term_idx];

            if (matches(trig, curT.token))
            {
                return (HighlightResult){.highlight = hl, .found = true};
            }
        }
        else
        {
            Token trig = hl.pattern[hl.trig_idx];
            Token term = hl.pattern[hl.term_idx];

            int lenAvail = sec->token_count - 1 - sec->pos_idx;

            bool matched = true;
            for (int i = 0; i < LEN(hl.pattern); i++)
            {
                Token cur = hl.pattern[i];
                if (cur.type == TOK_NONE) break;

                int tokenIdx = sec->pos_idx + i;

                // reached EOF before pattern matched
                if (tokenIdx >= sec->token_count)
                {
                    matched = false;
                    break;
                }

                matched &= matches(cur, sec->tokens[tokenIdx].token);
            }

            if (matched)
                return (HighlightResult){.highlight = hl, .found = true};
        }
    }

    return (HighlightResult){};
}

HighlightSection process_highlight(Sectionizer* sec, Highlight hl)
{
    TokenPosition curT = sec->tokens[sec->pos_idx];
    Token trig = hl.pattern[hl.trig_idx];
    Token term = hl.pattern[hl.term_idx];

    HighlightSection section = {.hl = hl, .type = SEC_HIGHLIGHT};
    section.trigger.style_id = hl.start;
    section.text.style_id = hl.text;
    section.terminator.style_id = hl.term;

    set_section_start(sec, &section.trigger);
    curT = sec_consume_token(sec);
    set_section_end(sec, &section.trigger);

    set_section_start(sec, &section.text);
    while (true)
    {
        // HACK: Currently we don't handle token end properly, which leads
        //  to a endless loop, because the terminator is never found
        if (matches(term, curT.token) || matches(FILE_END_TOKEN, curT.token) ||
            //(matches(NL_ENDING, curT.token)))
            (hl.eol_termination && matches(NL_ENDING, curT.token)))
            break;

        curT = sec_consume_token(sec);
    }
    set_section_end(sec, &section.text);

    set_section_start(sec, &section.terminator);
    sec_consume_token(sec);
    set_section_end(sec, &section.terminator);

    return section;
}

void sec_push(SectionResult* res, HighlightSection section)
{
    int arrLen = LEN(res->sections);

    if (res->count >= arrLen)
    {
        str_printc("[FULL] Tried to add section no %/%.", fmt_n(res->count),
                   fmt_n(arrLen));
        return;
    }

    res->sections[res->count++] = section;
}

SectionResult sec_next(Sectionizer* sec)
{
    SectionResult res = {};
    if (sec->pos_idx >= sec->token_count) return (SectionResult){.eof = true};

    HighlightResult hlRes = {};
    HighlightSection textSec = {.type = SEC_TEXT_ACC};

    set_section_start(sec, &textSec.text);
    while (NOT((hlRes = search_highlight(sec)).found) && NOT(hlRes.eof))
    {
        sec_consume_token(sec);
    }
    set_section_end(sec, &textSec.text);

    if (textSec.text.len > 0)
    {
        sec_push(&res, textSec);
    }

    if (hlRes.eof)
    {
        res.eof = true;
    }
    else if (hlRes.found)
    {
        sec_push(&res, process_highlight(sec, hlRes.highlight));
    }

    return res;
}
