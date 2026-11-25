#ifndef MDCOL_TYPES
#define MDCOL_TYPES

#include <string/module.h>

typedef struct
{
    bool valid;
    str source_file;
} ProgramArgs;

typedef struct
{
    bool open;
    FILE* stream;
    int len;
    str path;
} FsRes;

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
    TOK_CARRET_GT,
    TOK_CARRET_LT,
    TOK_QUOTE,
    TOK_TICK,
    TOK_COLON,
    TOK_PIPE,
    TOK_NUM
} TokenType;

typedef enum
{
    HL_NONE,
    HL_BLACK_ON_YELL,
    HL_BLUE,
    HL_LORANGE,
    HL_GRAY,
    HL_DARK_GRAY,
    HL_GRAY_ON_BLACK,
    HL_GRAY_ON_BLACK_HIDE,
    HL_GREEN,
    HL_DARK_GREEN,
    HL_LGREEN_ON_DGREEN,
    HL_HIDE,
    HL_HIDE_STRONG,
    HL_LIGHT_RED,
    HL_LIGHTER_RED,
    HL_LIGHTEST_RED,
    HL_RED_BOLD,
    HL_RED,
    HL_STRIKE,
    HL_SOFT_PURPLE,
    HL_YELL_ON_PINK,
    HL_RED_ON_PINK,
    HL_RED_ON_RED_UNDER,
    HL_RED_ON_RED,
    HL_RED_UNDER,
    HL_YELL,
    HL_YELL_BOLD,
    HL_LYELL,
    HL_LIGHT_ON_PINK,
    HL_PURPLE,
    HL_DPURPLE,
    HL_YELL_ON_YELL,
    HL_count
} HighlightColor;

typedef enum
{
    SECP_NONE,
    /* = trigger */
    SECP_INIT,
    SECP_TEXT,
    SECP_TEXT_REPEAT,
    /* = terminator */
    SECP_TERM,
    /* = after */
    SECP_RESET

} HlSectionPos;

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
    char sym;
    int count;
} ColorType;

typedef struct
{
    bool active;
    /* special case for additionally terminate on new line as well */
    bool nl_termination;

    bool full_width;

    /* for background color */
    int col_width;

    Token trigger;
    Token terminator;

    HighlightColor start;
    HighlightColor text;
    HighlightColor term;

} HighlightOld;

typedef enum
{
    STYLE_FULL_WIDTH = 0x1,
    STYLE_COL_WIDTH = 0x1 << 1
} StylingFlags;

typedef struct
{
    /* wildcard for the things that are in the middle */
    bool any_text;
    /* additional termination at end of line */
    bool eol_termination;

    Token pattern[4];

    int trig_idx;
    int term_idx;

    HighlightColor start;
    HighlightColor text;
    HighlightColor term;

    // TODO: extend to 1 per highlight color section etc
    StylingFlags flags;

} Highlight;

typedef struct
{
    bool found;
    bool eof;

    Highlight highlight;

} HighlightResult;

typedef struct
{
    HighlightColor styling;
    int start_line;
    int start_col;
    int end_line;
    int end_col;

    /* pos in text file from token */
    int start_pos;
    int len;

} ColorSection;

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

    bool reset_now;

    ColorSection trigger;
    ColorSection text;
    ColorSection terminator;

} HighlightSection;

typedef struct
{
    str text;
    int pos;

    [[deprecated("Use new highlight")]]
    HighlightOld highlight;
    [[deprecated("Use new highlight")]]
    HlSectionPos cur_section;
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
    bool matched;
    TokenPosition token_pos;
} MatchResult;

typedef struct
{
    bool eof;
    HighlightSection sections[2];
    int count;
} SectionResult;

typedef struct
{
    str* arr;
} StrBuilder;

#endif
