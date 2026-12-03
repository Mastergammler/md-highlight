/*
 * Shared header for nvim integration
 * holds all values that ffi needs access to
 * -> it should only contain stdlib dependencies
 * => For programming use the module.h as usual
 *
 * Because ffi doesn't procces predirectives, we need to exclude them here
 * Headers <stddef.h> and <stdint.h> are already included
 */
typedef enum
{
    STYLE_FULL_WIDTH = 0x1,
    STYLE_COL_WIDTH = 0x1 << 1
} StylingFlags;

typedef enum
{
    HL_NONE,
    HL_ARROW,
    HL_ARROW_BIG,
    HL_BLOCK,
    HL_CODE_BLOCK,
    HL_CODE_BLOCK_HIDE,
    HL_COMMENT,
    HL_CONCLUSION,
    HL_CURSIVE,
    HL_H1,
    HL_H2,
    HL_H3,
    HL_H4,
    HL_H5,
    HL_HIDE_DEFAULT,
    HL_HIDE_STRONG,
    HL_LINK,
    HL_LIST,
    HL_MARKER,
    HL_MARKER_HIDE,
    HL_PROPERTY,
    HL_STATEMENT,
    HL_STATEMENT_STRONG,
    HL_STRIKE,
    HL_STRING,
    HL_STRONG,
    HL_TAG,
    HL_TODO_CLOSED,
    HL_TODO_OPEN,
    HL_ZZZ_GRAY,
    HL_ZZZ_LIGHT_RED,
    HL_ZZZ_RED_ON_PINK,
    HL_count
} HlStyleType;

typedef struct
{
    int start_line;
    int start_col;
    int end_line;
    int end_col;
    int style_flags;
    HlStyleType style_id;

    // TODO: move somewhere, because not used for nvim?
    //  -> This is extra / outside information
    /* pos in text file from token */
    int start_pos;
    int len;

} ColorRegion;

typedef struct
{
    ColorRegion* sections;
    int count;
    int token_count;
    int line_count;
} RegionList;

/********************* INTERFACE ****************************/

/*
 * Allocates the memory for the parser in terms of pages
 * => At least one page
 */
void init(int pageCount);
RegionList parse_md_highlights(const char* text, size_t len);
