#include "types.h"

extern str COLOR_TABLE[HL_count];

// I guess close enough for now
#define ANSI_HIDDEN_FG str_static("\033[38;5;232m")
#define ANSI_BOLD str_static("\033[1m")
#define ANSI_EOL "\033[0K\033[%G\033[0m\033[0K\033[%G"
#define ANSI_EOL_OLD str_static("\033[80G\033[1K\033[1G")
#define ANSI_CUR_TO_EOL str_static("\033[s\033[80G\033[1K\033[u")
#define ANSI_FULL_LINE str_static("\033[0K")
#define ANSI_RESET str_static("\033[0m")

#define COUNT_WILDCARD -1
#define COLOR_COL 80

/*
 * Because i need to create my string types I can't put them into the table
 * directly, because they would need to be compile time constants
 */
static void init_color_table()
{
    COLOR_TABLE[HL_NONE] = (str){};
    COLOR_TABLE[HL_HIDE] = str_static("\033[38;5;244m");
    COLOR_TABLE[HL_HIDE_STRONG] = str_static("\033[38;5;238m");
    COLOR_TABLE[HL_YELL] = str_static("\033[3;38;5;222m");
    COLOR_TABLE[HL_LYELL] = str_static("\033[38;5;222m");
    COLOR_TABLE[HL_YELL_BOLD] = str_static("\033[1;38;5;111m");
    COLOR_TABLE[HL_RED_BOLD] = str_static("\033[1;38;5;217m");
    COLOR_TABLE[HL_GREEN] = str_static("\033[38;5;149m");
    COLOR_TABLE[HL_DARK_GREEN] = str_static("\033[0;38;5;071m");
    COLOR_TABLE[HL_LGREEN_ON_DGREEN] = str_static("\033[38;5;71;48;5;023m");
    COLOR_TABLE[HL_BLUE] = str_static("\033[38;5;111m");
    COLOR_TABLE[HL_BLACK_ON_YELL] = str_static("\033[1;38;5;232;48;5;222m");
    COLOR_TABLE[HL_YELL_ON_YELL] = str_static("\033[1;38;5;222;48;5;222m");
    COLOR_TABLE[HL_STRIKE] = str_static("\033[9m");
    COLOR_TABLE[HL_GRAY_ON_BLACK] = str_static("\033[38;5;248;48;5;235m");
    COLOR_TABLE[HL_GRAY_ON_BLACK_HIDE] = str_static("\033[38;5;242;48;5;235m");
    COLOR_TABLE[HL_LIGHT_RED] = str_static("\033[38;5;210m");
    COLOR_TABLE[HL_LIGHTER_RED] = str_static("\033[38;5;217m");
    COLOR_TABLE[HL_LIGHTEST_RED] = str_static("\033[38;5;224m");
    COLOR_TABLE[HL_RED] = str_static("\033[38;5;203m");
    COLOR_TABLE[HL_GRAY] = str_static("\033[38;5;248m");
    COLOR_TABLE[HL_DARK_GRAY] = str_static("\033[38;5;243m");
    COLOR_TABLE[HL_YELL_ON_PINK] = str_static("\033[38;5;222;48;5;98m");
    COLOR_TABLE[HL_RED_ON_PINK] = str_static("\033[38;5;196;48;5;98m");
    COLOR_TABLE[HL_RED_ON_RED_UNDER] = str_static("\033[4;38;5;203;48;5;52m");
    COLOR_TABLE[HL_RED_ON_RED] = str_static("\033[38;5;203;48;5;52m");
    COLOR_TABLE[HL_RED_UNDER] = str_static("\033[4;38;5;203m");
    COLOR_TABLE[HL_LIGHT_ON_PINK] = str_static("\033[1;38;5;225m");
    COLOR_TABLE[HL_PURPLE] = str_static("\033[0;38;5;182m");
    COLOR_TABLE[HL_DPURPLE] = str_static("\033[1;38;5;219m");
    COLOR_TABLE[HL_LORANGE] = str_static("\033[38;5;222m");
    COLOR_TABLE[HL_SOFT_PURPLE] = str_static("\033[0;38;5;147m");
}

const static Token NL_ENDING = {.type = TOK_NL, .count = COUNT_WILDCARD};

static Highlight HIGHLIGHTS[] = {
    {
        .any_text = true,
        .pattern = {{.type = TOK_STAR, .count = 1},
                    {.type = TOK_STAR, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE,
        .text = HL_YELL,
        .term = HL_HIDE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_STAR, .count = 2},
                    {.type = TOK_STAR, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE,
        .text = HL_RED_BOLD,
        .term = HL_HIDE,
    },
    /* code blocks */
    {
        .any_text = true,
        .pattern = {{.type = TOK_TICK, .count = 1},
                    {.type = TOK_TICK, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_GRAY_ON_BLACK_HIDE,
        .text = HL_GRAY_ON_BLACK,
        .term = HL_GRAY_ON_BLACK_HIDE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_TICK, .count = 3},
                    {.type = TOK_TICK, .count = 3}},
        .trig_idx = 0,
        .term_idx = 1,
        .flags = STYLE_FULL_WIDTH,
        .start = HL_GRAY_ON_BLACK_HIDE,
        .text = HL_GRAY_ON_BLACK,
        .term = HL_GRAY_ON_BLACK_HIDE,
    },
    /* Marker section */
    {
        .any_text = true,
        .pattern = {{.type = TOK_EQ, .count = 2}, {.type = TOK_EQ, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_YELL_ON_YELL,
        .text = HL_BLACK_ON_YELL,
        .term = HL_YELL_ON_YELL,
    },
    /* strings / quotes */
    {
        .any_text = true,
        .pattern = {{.type = TOK_QUOTE, .count = 1},
                    {.type = TOK_QUOTE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .text = HL_GREEN,
        .start = HL_GREEN,
        .term = HL_GREEN,
    },
    /* links */
    {
        /* | ... ]] */
        .any_text = false,
        .pattern =
            {
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                {.type = TOK_BCLOSE, .count = 2},
            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_BLUE,
        .text = HL_RED,
        .term = HL_HIDE_STRONG,
    },
    {
        /* [[ ... | */
        .any_text = false,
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
        .pattern = {{.type = TOK_BOPEN, .count = 2},
                    {.type = TOK_BCLOSE, .count = 2}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_HIDE_STRONG,
        .text = HL_BLUE,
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
        .start = HL_RED_ON_RED_UNDER,
        .text = HL_RED_ON_RED_UNDER,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_RED_UNDER,
        .text = HL_RED_UNDER,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 3}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .text = HL_RED,
        .start = HL_HIDE_STRONG,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 4}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .text = HL_LIGHTER_RED,
        .start = HL_HIDE_STRONG,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_HASH, .count = 5}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .text = HL_LIGHTEST_RED,
        .start = HL_HIDE_STRONG,
        .term = HL_NONE,
    },
    /* TAGS */
    {
        // TODO: hard reset before terminator
        .any_text = true,
        .eol_termination = true,
        .pattern = {{.type = TOK_HASH, .count = 1},
                    {.type = TOK_SPACE, .count = COUNT_WILDCARD}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_RED_ON_RED,
        .text = HL_RED_ON_RED,
        .term = HL_NONE,
    },
    /* strike */
    {
        .any_text = true,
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
        .start = HL_RED,
        .text = HL_RED,
        .term = HL_RED,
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
        .start = HL_DARK_GREEN,
        .text = HL_DARK_GREEN,
        .term = HL_DARK_GREEN,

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
        .start = HL_LGREEN_ON_DGREEN,
        .text = HL_LGREEN_ON_DGREEN,
        .term = HL_LGREEN_ON_DGREEN,

    },
    /* arrows -
     * runs these before the carrots, else they have wrong prio
     * should also run before unordered lists!
     */
    {
        .any_text = false,
        .pattern = {{.type = TOK_DASH, .count = 1},
                    {.type = TOK_CARRET_GT, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_PURPLE,
        .term = HL_PURPLE,
    },
    {
        .any_text = false,
        .pattern = {{.type = TOK_EQ, .count = 1},
                    {.type = TOK_CARRET_GT, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_YELL_BOLD,
        .term = HL_YELL_BOLD,
    },
    /* comment & quote blocks */
    {
        .any_text = true,
        .pattern = {{.type = TOK_CARRET_GT, .count = 1}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_RED,
        .text = HL_DARK_GRAY,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern = {{.type = TOK_CARRET_GT, .count = 2}, NL_ENDING},
        .trig_idx = 0,
        .term_idx = 1,
        .flags = STYLE_COL_WIDTH,
        .start = HL_RED,
        .text = HL_YELL_ON_PINK,
        .term = HL_NONE,
    },
    {
        .any_text = true,
        .pattern =
            {
                {.type = TOK_CARRET_LT, .count = 1},
                {.type = TOK_CARRET_GT, .count = 1},

            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_RED,
        .text = HL_LYELL,
        .term = HL_RED,
    },

    {
        .any_text = true,
        .pattern =
            {
                {.type = TOK_CARRET_LT, .count = 2},
                {.type = TOK_CARRET_GT, .count = 2},

            },
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_RED,
        .text = HL_YELL_ON_PINK,
        .term = HL_RED,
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
        .start = HL_LIGHT_ON_PINK,
        .text = HL_LIGHT_ON_PINK,
        .term = HL_LIGHT_ON_PINK,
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
        .start = HL_LIGHT_ON_PINK,
        .text = HL_LIGHT_ON_PINK,
        .term = HL_NONE,
    },

    {
        /* [ ... ] */
        .any_text = true,
        .pattern = {{.type = TOK_BOPEN, .count = 1},
                    {.type = TOK_BCLOSE, .count = 1}},
        .trig_idx = 0,
        .term_idx = 1,
        .start = HL_LORANGE,
        .text = HL_LORANGE,
        .term = HL_LORANGE,
    },

    /* properties */
    {
        /* Property: Value */
        .any_text = false,
        .pattern =
            {
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
                {.type = TOK_COLON, .count = 1},
                {.type = TOK_SPACE, .count = 1},
                {.type = TOK_TEXT, .count = COUNT_WILDCARD},
            },
        .trig_idx = 0,
        .term_idx = 3,
        .start = HL_SOFT_PURPLE,
        .text = HL_RED,
        .term = HL_GREEN,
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
        .start = HL_SOFT_PURPLE,
        .text = HL_RED,
        .term = HL_RED,
    },
};
