#include "lib/module.h"

// I guess close enough for now
#define ANSI_HIDDEN_FG str_static("\033[38;5;232m")
#define ANSI_BOLD str_static("\033[1m")
#define ANSI_EOL "\033[0K\033[%G\033[0m\033[0K\033[%G"
#define ANSI_EOL_OLD str_static("\033[80G\033[1K\033[1G")
#define ANSI_CUR_TO_EOL str_static("\033[s\033[80G\033[1K\033[u")
#define ANSI_FULL_LINE str_static("\033[0K")
#define ANSI_RESET str_static("\033[0m")

#define COLOR_COL 80

/*
 * Because i need to create my string types I can't put them into the table
 * directly, because they would need to be compile time constants
 */
static void ansi_init_color_table()
{
    COLOR_TABLE[HL_NONE] = (str){};
    COLOR_TABLE[HL_HIDE_DEFAULT] = str_static("\033[38;5;244m");
    COLOR_TABLE[HL_HIDE_STRONG] = str_static("\033[38;5;238m");
    COLOR_TABLE[HL_CURSIVE] = str_static("\033[3;38;5;222m");
    COLOR_TABLE[HL_STATEMENT] = str_static("\033[38;5;222m");
    COLOR_TABLE[HL_ARROW_BIG] = str_static("\033[1;38;5;111m");
    COLOR_TABLE[HL_STRONG] = str_static("\033[1;38;5;217m");
    COLOR_TABLE[HL_STRING] = str_static("\033[38;5;149m");
    COLOR_TABLE[HL_TODO_OPEN] = str_static("\033[0;38;5;071m");
    COLOR_TABLE[HL_TODO_CLOSED] = str_static("\033[38;5;71;48;5;023m");
    COLOR_TABLE[HL_LINK] = str_static("\033[38;5;111m");
    COLOR_TABLE[HL_MARKER] = str_static("\033[1;38;5;232;48;5;222m");
    COLOR_TABLE[HL_MARKER_HIDE] = str_static("\033[1;38;5;222;48;5;222m");
    COLOR_TABLE[HL_STRIKE] = str_static("\033[9m");
    COLOR_TABLE[HL_CODE_BLOCK] = str_static("\033[38;5;248;48;5;235m");
    COLOR_TABLE[HL_CODE_BLOCK_HIDE] = str_static("\033[38;5;242;48;5;235m");
    COLOR_TABLE[HL_ZZZ_LIGHT_RED] = str_static("\033[38;5;210m");
    COLOR_TABLE[HL_H4] = str_static("\033[38;5;217m");
    COLOR_TABLE[HL_H5] = str_static("\033[38;5;224m");
    COLOR_TABLE[HL_H3] = str_static("\033[38;5;203m");
    COLOR_TABLE[HL_ZZZ_GRAY] = str_static("\033[38;5;248m");
    COLOR_TABLE[HL_COMMENT_BLOCK] = str_static("\033[38;5;138m");
    COLOR_TABLE[HL_CONCLUSION] = str_static("\033[38;5;222;48;5;98m");
    COLOR_TABLE[HL_ZZZ_RED_ON_PINK] = str_static("\033[38;5;196;48;5;98m");
    COLOR_TABLE[HL_H1] = str_static("\033[4;38;5;203;48;5;52m");
    COLOR_TABLE[HL_TAG] = str_static("\033[38;5;203;48;5;52m");
    COLOR_TABLE[HL_H2] = str_static("\033[4;38;5;203m");
    COLOR_TABLE[HL_LIST] = str_static("\033[1;38;5;225m");
    COLOR_TABLE[HL_ARROW] = str_static("\033[0;38;5;182m");
    COLOR_TABLE[HL_STATEMENT_STRONG] = str_static("\033[1;38;5;219m");
    COLOR_TABLE[HL_BLOCK] = str_static("\033[38;5;222m");
    COLOR_TABLE[HL_PROPERTY] = str_static("\033[0;38;5;147m");

    COLOR_TABLE[HL_COMMENT_TEXT] = str_static("\033[38;5;243m");
    COLOR_TABLE[HL_QUOTE_BLOCK_HIDE] = str_static("\033[38;5;242;48;5;242m");
    COLOR_TABLE[HL_QUOTE_BLOCK_TEXT] = str_static("\033[3;38;5;248m");
    COLOR_TABLE[HL_COLOR_BLOCK_BLUE] = str_static("\033[38;5;068;48;5;068m");
    COLOR_TABLE[HL_COLOR_BLOCK_BLUE_TEXT] =
        str_static("\033[3;38;5;147;48;5;235m");

    COLOR_TABLE[HL_COLOR_BLOCK_RED] = str_static("\033[38;5;210;48;5;210m");
    COLOR_TABLE[HL_COLOR_BLOCK_RED_TEXT] =
        str_static("\033[3;38;5;217;48;5;235m");
    COLOR_TABLE[HL_COLOR_BLOCK_GREEN] = str_static("\033[38;5;150;48;5;150m");
    COLOR_TABLE[HL_COLOR_BLOCK_GREEN_TEXT] =
        str_static("\033[3;38;5;151;48;5;235m");
    COLOR_TABLE[HL_COLOR_BLOCK_TURKIS] = str_static("\033[38;5;116;48;5;116m");
    COLOR_TABLE[HL_COLOR_BLOCK_TURKIS_TEXT] =
        str_static("\033[3;38;5;152;48;5;235m");
    COLOR_TABLE[HL_COLOR_BLOCK_YELLOW] = str_static("\033[38;5;186;48;5;186m");
    COLOR_TABLE[HL_COLOR_BLOCK_YELLOW_TEXT] =
        str_static("\033[3;38;5;187;48;5;235m");
}
