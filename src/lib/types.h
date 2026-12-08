#ifndef MDCOL_LIB_TYPES
#define MDCOL_LIB_TYPES

#include "lib.h"
#include <string/module.h>

typedef enum
{
    TOK_NONE,
    TOK_EOF,
    TOK_TEXT,
    TOK_DOT,
    TOK_SPACE,
    // --- everything below stops a text section ---
    TOK_DASH,
    TOK_HASH,
    TOK_NL,
    TOK_STAR,
    TOK_EQ,
    TOK_BOPEN,
    TOK_BCLOSE,
    TOK_STRIKE,
    TOK_GT,
    TOK_LT,
    TOK_QUOTE,
    TOK_TICK,
    TOK_COLON,
    TOK_PIPE,
    TOK_SLASH,
    TOK_DOLLAR,
    TOK_AT,
    TOK_CARRET,
    TOK_NUM,
    TOK_count

} TokenType;

typedef struct
{
    TokenType type;
    int count;
} Token;

typedef struct
{
    Token token;
    int start_pos;
    int len;
} TokenPosition;

typedef struct
{
    str text;
    int pos;
} Tokenizer;

typedef struct
{
    TokenPosition* tokens;
    int token_count;
    int pos_idx;

    /* Line number starting at 1 */
    int line_no;
    /* line col starting at 1 */
    int col;

} Sectionizer;

typedef struct
{
    /* wildcard for the things that are in the middle */
    bool any_text;
    /* additional termination at end of line */
    bool eol_termination;

    Token pattern[4];

    int trig_idx;
    int term_idx;

    HlStyleType start;
    HlStyleType text;
    HlStyleType term;

    // TODO: extend to 1 per highlight color section etc
    StylingFlags flags;

} Highlight;

typedef struct
{
    bool found;
    bool eof;
    Highlight highlight;
} HighlightResult;

typedef enum
{
    SEC_NONE,
    SEC_EOF,
    SEC_HIGHLIGHT,
    SEC_TEXT_ACC,
} SectionType;

typedef struct
{
    SectionType type;
    Highlight hl;
    ColorRegion trigger;
    ColorRegion text;
    ColorRegion terminator;

} HighlightSection;

typedef struct
{
    bool eof;
    HighlightSection sections[2];
    int count;
} SectionResult;

typedef struct
{
    bool matched;
    TokenPosition token_pos;
} MatchResult;

#endif
