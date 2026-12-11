#include "types.h"

const static int COUNT_WILDCARD = -1;
#define NL_ENDING                                                              \
    (Token)                                                                    \
    {                                                                          \
        .type = TOK_NL, .count = COUNT_WILDCARD                                \
    }
#define FILE_END_TOKEN                                                         \
    (Token)                                                                    \
    {                                                                          \
        .type = TOK_EOF, .count = COUNT_WILDCARD                               \
    }

static Highlight HIGHLIGHTS[] = {
    {
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_STAR, .count = 1},
                    {.type = TOK_STAR, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_DEFAULT,
        .text = HL_CURSIVE,
        .term = HL_HIDE_DEFAULT,
    },
    {
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_STAR, .count = 2},
                    {.type = TOK_STAR, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_DEFAULT,
        .text = HL_STRONG,
        .term = HL_HIDE_DEFAULT,
    },
    /* code blocks */
    {
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_TICK, .count = 1},
                    {.type = TOK_TICK, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_CODE_BLOCK_HIDE,
        .text = HL_CODE_BLOCK,
        .term = HL_CODE_BLOCK_HIDE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_TICK, .count = 3},
                    {.type = TOK_TICK, .count = 3}},
        .trig_idx = 0,
        .term_idx = 1,
        .flags = STYLE_FULL_WIDTH,
        .start = HL_CODE_BLOCK_HIDE,
        .text = HL_CODE_BLOCK,
        .term = HL_CODE_BLOCK_HIDE,
    },
    /* Marker section */
    {
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_EQ, .count = 2}, {.type = TOK_EQ, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_MARKER_HIDE,
        .text = HL_MARKER,
        .term = HL_MARKER_HIDE,
    },
    /* strings / quotes */
    {
        .any_text = true,
        .pattern = {{.type = TOK_QUOTE, .count = 1},
                    {.type = TOK_QUOTE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .text = HL_STRING,
        .start = HL_STRING,
        .term = HL_STRING,
    },
    /* links */
    {
        /* | ... ]] */
        .any_text = false,
        .eol_termination = true,
        .pattern =
            {
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                {.type = TOK_BCLOSE, .count = 2},
            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_LINK,
        .term = HL_HIDE_STRONG,
    },
    {
        /* [[ ... | */
        .any_text = false,
        .eol_termination = true,
        .pattern = {{.type = TOK_BOPEN, .count = 2},
                    {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                    {.type = TOK_PIPE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 2,
        .start = HL_HIDE_STRONG,
        .text = HL_HIDE_STRONG,
        .term = HL_HIDE_STRONG,
    },
    {
        /* LAST! - [[ ... ]] */
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_BOPEN, .count = 2},
                    {.type = TOK_BCLOSE, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_LINK,
        .term = HL_HIDE_STRONG,
    },
    /* headings */
    {
        .any_text = false,
        .pattern = {{.type = TOK_HASH, .count = 1},
                    {.type = TOK_SPACE, .count = 1},
                    {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                    NL_ENDING},
        .trig_idx = 0,
        .term_idx = 3,
        .flags = STYLE_FULL_WIDTH,
        .start = HL_H1,
        .text = HL_H1,
        // NOTE: apparently for nvim for the full line to work,
        //  this needs to include the same highlight, but for ANSI styling
        //  this doesn't really work
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .flags = STYLE_COL_WIDTH,
        .start = HL_H2,
        .text = HL_H2,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 3}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_H3,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 4}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_H4,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 5}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_H5,
        .term = HL_NONE,
    },
    /* TAGS */
    {
        // TODO: ANSI: hard reset before terminator
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_HASH, .count = 1},
                    {.type = TOK_SPACE, .count = COUNT_WILDCARD}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_TAG,
        .text = HL_TAG,
        .term = HL_NONE,
    },
    /* strike */
    {
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_STRIKE, .count = 1},
                    {.type = TOK_STRIKE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_STRIKE,
        .text = HL_STRIKE,
        .term = HL_STRIKE,
    },
    /* single stylings */
    {
        .any_text = true,
        .pattern = {{.type = TOK_DASH, .count = 3}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_H3,
        .text = HL_H3,
        .term = HL_H3,
    },
    /* Todo OPEN */
    {
        .any_text = false,
        .pattern =
            {
                {.type = TOK_BOPEN, .count = 1},
                {.type = TOK_SPACE, .count = 1},
                {.type = TOK_BCLOSE, .count = 1},
                {.type = TOK_SPACE, .count = 1},
            },
        .trig_idx = 0,
        .term_idx = 2,
        .start = HL_TODO_OPEN,
        .text = HL_TODO_OPEN,
        .term = HL_TODO_OPEN,

    },
    /* Closed todo */
    {
        .any_text = false,
        .pattern =
            {
                {.type = TOK_BOPEN, .count = 1},
                {.type = TOK_TEXT, .count = 1},
                {.type = TOK_BCLOSE, .count = 1},
                {.type = TOK_SPACE, .count = 1},
            },
        .trig_idx = 0,
        .term_idx = 2,
        .start = HL_TODO_CLOSED,
        .text = HL_TODO_CLOSED,
        .term = HL_TODO_CLOSED,

    },
    /* arrows -
     * runs these before the carrots, else they have wrong prio
     * should also run before unordered lists!
     */
    {
        .any_text = false,
        .pattern = {{.type = TOK_DASH, .count = 1},
                    {.type = TOK_GT, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_ARROW,
        .term = HL_ARROW,
    },
    {
        .any_text = false,
        .pattern = {{.type = TOK_EQ, .count = 1}, {.type = TOK_GT, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_ARROW_BIG,
        .term = HL_ARROW_BIG,
    },
    /* comment & quote blocks */
    {
        .any_text = true,
        .pattern = {{.type = TOK_GT, .count = 1}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_H3,
        .text = HL_COMMENT_BLOCK,
        .term = HL_NONE,
    },
    /* quote block */
    {
        .any_text = true,
        .pattern = {{.type = TOK_SLASH, .count = 1}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_QUOTE_BLOCK_HIDE,
        .text = HL_QUOTE_BLOCK_TEXT,
        .term = HL_NONE,
    },
    /* comment line */
    {
        .any_text = true,
        .pattern = {{.type = TOK_SLASH, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_COMMENT_TEXT,
        .term = HL_NONE,
    },
    /* color block */
    {
        .flags = STYLE_FULL_WIDTH,
        .any_text = true,
        .pattern = {{.type = TOK_PIPE, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_COLOR_BLOCK_BLUE,
        .text = HL_COLOR_BLOCK_BLUE_TEXT,
        .term = HL_NONE,
    },
    {
        .flags = STYLE_FULL_WIDTH,
        .any_text = true,
        .pattern = {{.type = TOK_TICK, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_COLOR_BLOCK_GREEN,
        .text = HL_COLOR_BLOCK_GREEN_TEXT,
        .term = HL_NONE,
    },
    {
        .flags = STYLE_FULL_WIDTH,
        .any_text = true,
        .pattern = {{.type = TOK_AT, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_COLOR_BLOCK_TURKIS,
        .text = HL_COLOR_BLOCK_TURKIS_TEXT,
        .term = HL_NONE,
    },
    {
        .flags = STYLE_FULL_WIDTH,
        .any_text = true,
        .pattern = {{.type = TOK_DOLLAR, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_COLOR_BLOCK_YELLOW,
        .text = HL_COLOR_BLOCK_YELLOW_TEXT,
        .term = HL_NONE,
    },
    {
        .flags = STYLE_FULL_WIDTH,
        .any_text = true,
        .pattern = {{.type = TOK_CARRET, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_COLOR_BLOCK_RED,
        .text = HL_COLOR_BLOCK_RED_TEXT,
        .term = HL_NONE,
    },

    /* line highlight block */
    {
        .any_text = true,
        .pattern = {{.type = TOK_GT, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .flags = STYLE_COL_WIDTH,
        .start = HL_H3,
        .text = HL_CONCLUSION,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .eol_termination = true,
        .pattern =
            {
                {.type = TOK_LT, .count = 1},
                {.type = TOK_GT, .count = 1},

            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_H3,
        .text = HL_STATEMENT,
        .term = HL_H3,
    },

    {
        .any_text = true,
        .eol_termination = true,
        .pattern =
            {
                {.type = TOK_LT, .count = 2},
                {.type = TOK_GT, .count = 2},

            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_H3,
        .text = HL_STATEMENT_STRONG,
        .term = HL_H3,
    },

    /* unordered list */
    {
        .any_text = false,
        .pattern =
            {
                {.type = TOK_DASH, .count = 1},
                {.type = TOK_SPACE, .count = 1},
            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_LIST,
        .text = HL_LIST,
        .term = HL_LIST,
    },
    /* ordered list */
    {
        .any_text = false,
        .pattern =
            {
                {.type = TOK_NUM, .count = COUNT_WILDCARD},
                {.type = TOK_DOT, .count = 1},
                {.type = TOK_SPACE, .count = 1},
            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_LIST,
        .text = HL_LIST,
        .term = HL_NONE,
    },

    {
        /* [ ... ] */
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_BOPEN, .count = 1},
                    {.type = TOK_BCLOSE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_BLOCK,
        .text = HL_BLOCK,
        .term = HL_BLOCK,
    },

    /* properties */
    {
        /* Property: Value */
        .any_text = false,
        .eol_termination = true,
        .pattern =
            {
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                {.type = TOK_COLON, .count = 1},
                {.type = TOK_SPACE, .count = 1},
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
            },
        .trig_idx = 0,
        .term_idx = 3,
        .start = HL_PROPERTY,
        .text = HL_H3,
        .term = HL_STRING,
    },
    {
        /* Property: <nothing> */
        .any_text = false,
        .pattern =
            {
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                {.type = TOK_COLON, .count = 1},
                {.type = TOK_SPACE, .count = 1},
            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_PROPERTY,
        .text = HL_H3,
    },
};
