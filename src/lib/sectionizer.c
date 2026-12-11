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

    /*
    if (curT.token.type == TOK_EOF) return;

    // NOTE: if we're before the TOK_EOF, we don't want to move on the
    //  next NL, because then the highlighter has a invalid line position
    //  Because NL doesn't count as the next line already, it just is the
    //  end of the current line
    if (sec->token_count == sec->pos_idx + 2)
    {
        int count = curT.token.count;
        // the last NL is not counted as col, and we're also skipping
        // the line count with it, because EOF is not a valid position
        if (curT.token.type == TOK_NL)
        {
            // removing the trailing eol from the calculation
            // but adding the rest back in
            count--;
            sec->line_no += count;
            if (count > 0)
            {
                sec->col = 1;
            }
        }
        else
        {
            // STFO: include the last NL or not?
            //  -> depends kind of if this NL always exists
            //  => But it only should matter for ansi printing anyway?!
            sec->col += count;
        }

        return;
    }*/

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

bool is_last_token(Sectionizer* sec)
{
    return sec->pos_idx >= sec->token_count - 1;
}

TokenPosition sec_consume_token(Sectionizer* sec)
{
    if (is_last_token(sec)) return sec->tokens[sec->token_count - 1];

    if (sec->pos_idx < sec->token_count)
    {
        // count the current token, so before advancing!
        sec_count_tokens(sec);
        sec->pos_idx++;
        // every time we consume something, we need to count it also!
    }

    return sec->tokens[sec->pos_idx];
}

Sectionizer sec_init()
{
    return (Sectionizer){.line_no = 1, .col = 1};
}

void set_section_start(Sectionizer* sec, ColorRegion* col)
{
    TokenPosition tpos = sec->tokens[sec->pos_idx];
    col->loc.start_line = sec->line_no;
    col->loc.start_col = sec->col;
    col->file_pos.start_pos = tpos.start_pos;

    if (DEBUG)
        str_printc("StartPos % for token % (tokenidx %/%)",
                   fmt_n(tpos.start_pos), fmt_n(tpos.token.type),
                   fmt_n(sec->pos_idx), fmt_n(sec->token_count));
}

void set_section_end(Sectionizer* sec, ColorRegion* col)
{
    int tokenIdx = is_last_token(sec) ? sec->token_count - 1 : sec->pos_idx;

    TokenPosition tpos = sec->tokens[tokenIdx];

    // diff between the start token, and the token after we switch
    col->file_pos.len = tpos.start_pos - col->file_pos.start_pos;
    col->loc.end_line = sec->line_no;
    col->loc.end_col = sec->col;

    if (DEBUG)
        str_printc("EndPos % for token % (tokenidx %/%)", fmt_n(tpos.start_pos),
                   fmt_n(tpos.token.type), fmt_n(sec->pos_idx),
                   fmt_n(sec->token_count));
}

/**
 * PERF: this is most likely the bottleneck for the section parsing
 * it runs for every single token
 * Even though the list is quite short, it's still 30 x TokenCount
 * (so ~30.000 Times for a 1KB File)
 *
 * Optimization is, to create a lookup table for the first token type?
 * -> OR can I even create a HashSet for every single pattern?
 *  => But for that I would need to compute a extra Hash for the pattern?
 *  IDEA: Actually, yes, I can do this with a BitSet, and then lookup based
 *        on the Bitset which would be quite optimal I think?
 *        Using Bitset encoding to directly access a pattern of 4 should be
 *        pretty easy -> it's 4x256 Patterns per int, which is more than we
 *        need, by alot!
 *  And I just need to compute the pattern per search call once, at the start
 *
 * STFO: The actualy problem is how to do the lookup for the int pattern then,
 *  because creating a ctable with 2 Mil entries, is not a good idea, then I
 *  would still need to cerate a perfect HashTable, but the question is how to
 *  compute the hash-value from the bit pattern
 *
 *  => Actually: Just a switch case for the pattern, that maps it to another
 *     enum would work, then I have a well defined, perfect hash table, with
 *     none of the complexities of computing specific hash sets etc
 */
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
    section.trigger.loc.style_id = hl.start;
    section.text.loc.style_id = hl.text;
    section.text.loc.style_flags = hl.flags;
    section.terminator.loc.style_id = hl.term;

    set_section_start(sec, &section.trigger);
    curT = sec_consume_token(sec);
    set_section_end(sec, &section.trigger);

    set_section_start(sec, &section.text);
    while (true)
    {
        if (matches(term, curT.token) || matches(FILE_END_TOKEN, curT.token) ||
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

    ASSERT(res->count < arrLen, "[FULL] Tried to add section no %i/%i.",
           res->count, arrLen);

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

    if (textSec.text.file_pos.len > 0)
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
