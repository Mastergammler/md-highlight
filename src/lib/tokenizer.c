#include "internal.h"

// short circuit behaviour on result type
#define _sc_(tokenFn)                                                          \
    do                                                                         \
    {                                                                          \
        MatchResult res = (tokenFn);                                           \
        if (res.matched) return res.token;                                     \
    } while (0)

static char SYMBOL_TABLE[] = {
    [TOK_NL] = '\n',    [TOK_STAR] = '*',   [TOK_EQ] = '=',
    [TOK_TICK] = '`',   [TOK_HASH] = '#',   [TOK_BOPEN] = '[',
    [TOK_BCLOSE] = ']', [TOK_STRIKE] = '~', [TOK_GT] = '>',
    [TOK_LT] = '<',     [TOK_SPACE] = ' ',  [TOK_QUOTE] = '"',
    [TOK_DASH] = '-',   [TOK_DOT] = '.',    [TOK_COLON] = ':',
    [TOK_PIPE] = '|',   [TOK_SLASH] = '/',  [TOK_DOLLAR] = '$',
    [TOK_AT] = '@',     [TOK_CARRET] = '^',
};

static TokenType TOKEN_TABLE[255] = {
    ['\n'] = TOK_NL,    ['*'] = TOK_STAR,   ['='] = TOK_EQ,
    ['`'] = TOK_TICK,   ['#'] = TOK_HASH,   ['['] = TOK_BOPEN,
    [']'] = TOK_BCLOSE, ['~'] = TOK_STRIKE, ['>'] = TOK_GT,
    ['<'] = TOK_LT,     [' '] = TOK_SPACE,  ['"'] = TOK_QUOTE,
    ['-'] = TOK_DASH,   ['.'] = TOK_DOT,    [':'] = TOK_COLON,
    ['|'] = TOK_PIPE,   ['/'] = TOK_SLASH,  ['$'] = TOK_DOLLAR,
    ['@'] = TOK_AT,     ['^'] = TOK_CARRET,
};

Tokenizer tok_init(str content)
{
    return (Tokenizer){.text = content};
}

MatchResult tok_consume_match(Tokenizer* tok, TokenType type)
{
    MatchResult res = {};

    while (tok->text.chars[tok->pos] == SYMBOL_TABLE[type])
    {
        if (NOT(res.matched))
        {
            res.matched = true;
            res.token_pos =
                (TokenPosition){.token = {.type = type}, .start_pos = tok->pos};
        }

        res.token_pos.token.count++;
        res.token_pos.len++;
        tok->pos++;
    }

    return res;
}

int tok_consume(Tokenizer* tok, int len)
{
    int lenClamped = len;
    if (tok->pos + len >= tok->text.len)
    {
        int overshoot = (tok->pos + len) - tok->text.len;
        lenClamped = len - overshoot;
    }

    tok->pos += lenClamped;
    return lenClamped;
}

bool tok_lookahead(Tokenizer* tok, str matchList)
{
    int laPos = tok->pos + 1;
    if (laPos >= tok->text.len) return false;

    return str_matches_any(tok->text.chars[laPos], matchList);
}

bool tok_peek(Tokenizer* tok, str matchList)
{
    if (tok->pos >= tok->text.len) return false;

    return str_matches_any(tok->text.chars[tok->pos], matchList);
}

/*
 * Peeks the current char without changing the tokenizers position
 */
bool tok_peekc(Tokenizer* tok, char c)
{
    if (tok->pos >= tok->text.len) return false;
    return tok->text.chars[tok->pos] == c;
}

bool tok_isnum(Tokenizer* tok)
{
    if (tok->pos >= tok->text.len) return false;

    char cur = tok->text.chars[tok->pos];
    return cur >= '0' && cur <= '9';
}

TokenType determine_tok_after(int num, Tokenizer* tok)
{
    int tokenPos = tok->pos + num;
    if (tokenPos >= tok->text.len) return TOK_NONE;

    unsigned char cur = tok->text.chars[tokenPos];

    // if the symbol doesn't exist, we will just get 0
    // WARN: the char has to be unsigned for this to not fail
    TokenType type = TOKEN_TABLE[cur];

    ASSERT(type >= 0 && type < TOK_count,
           "Type %i should be in range for char %c", type, cur);

    return type;
}

TokenPosition tok_next(Tokenizer* tok)
{
    if (tok->pos >= tok->text.len)
        return (TokenPosition){.token = {.type = TOK_EOF},
                               .start_pos = tok->pos};

    TokenType specialType = determine_tok_after(0, tok);

    if (specialType > TOK_NONE)
    {
        TokenPosition tpos = {.token = {.type = specialType},
                              .start_pos = tok->pos};

        while (tok_peekc(tok, SYMBOL_TABLE[specialType]))
        {
            int consumed = tok_consume(tok, 1);
            tpos.len += consumed;
            tpos.token.count += consumed;
        }

        return tpos;
    }

    if (tok_isnum(tok))
    {
        TokenPosition tpos = {.token = {.type = TOK_NUM},
                              .start_pos = tok->pos};

        while (tok_isnum(tok))
        {
            int consumed = tok_consume(tok, 1);
            tpos.len += consumed;
            tpos.token.count += consumed;
        }

        return tpos;
    }

    TokenPosition tpos = {.token = {.type = TOK_TEXT}, .start_pos = tok->pos};

    do
    {
        int actual = tok_consume(tok, 1);
        tpos.len += actual;
        // we're counting the chars in the text also
        tpos.token.count += actual;

        // reached text end
        if (NOT(actual)) return tpos;

        TokenType tt = determine_tok_after(0, tok);
        if (tt >= TOK_SPACE) break;

        // checking for end token
    } while (NOT(tok_peekc(tok, TOK_NL)));

    return tpos;
}
