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
    HL_COMMENT_BLOCK,
    HL_COMMENT_TEXT,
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
    HL_COLOR_BLOCK_BLUE,
    HL_COLOR_BLOCK_BLUE_TEXT,
    HL_COLOR_BLOCK_YELLOW,
    HL_COLOR_BLOCK_YELLOW_TEXT,
    HL_COLOR_BLOCK_RED,
    HL_COLOR_BLOCK_RED_TEXT,
    HL_COLOR_BLOCK_GREEN,
    HL_COLOR_BLOCK_GREEN_TEXT,
    HL_COLOR_BLOCK_TURKIS,
    HL_COLOR_BLOCK_TURKIS_TEXT,
    HL_QUOTE_BLOCK_HIDE,
    HL_QUOTE_BLOCK_TEXT,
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
    uint16_t start_line;
    uint16_t start_col;
    uint16_t end_line;
    uint16_t end_col;

    uint8_t style_flags;
    uint8_t style_id;
} HighlightLoc;

typedef struct
{
    int start_pos;
    int len;
} FilePosition;

/*
 * NOTE: Memory optimization:
 * We limit all types to 16bit types, to save half the memory
 * Because then need to allocate less
 * But this also means, we can not have files > 65536 lines
 * and lines > 65536 - this would overflow, but this is a
 * unreasonable limit anyway
 * The highlighting would fail way earlier, because we would need much more
 * memory to allocate all these lines anyway, we just need to be aware,
 * that this is a know limitation
 *
 * For styles and flags we limit to 8 byte => 256 style types is plenty
 * -> And we currently only have 2 flags, while 8 are available
 */
typedef struct
{
    HighlightLoc loc;
    FilePosition file_pos;

} ColorRegion;

typedef struct
{
    int text;
    int avail;
    int tokens_actual;
    int tokens_req;
    int regions;

} MemProfile;

typedef struct
{
    // NOTE: we only ever use one of this two, the other is optional
    //  -> So it might make sense to check the pointer?
    //  => Because we can not create two different arrays!
    ColorRegion* regions;
    HighlightLoc* locations;

    /* count for locations and positions, which are bascially
     * a split struct, but synchronized indexes */
    int count;

    int token_count;
    int line_count;

    MemProfile mem;
} RegionList;

typedef struct
{
    /* will include the FilePos struct in the result object, which will be
     * empty if not set! -> For debugging / ansi needs only */
    bool include_file_pos;
} ParserOpt;

/********************* INTERFACE ****************************/

/*
 * Allocates the memory for the parser in terms of pages
 * => At least one page
 */
void init(int pageCount);
RegionList parse_md_highlights(const char* text, size_t len, ParserOpt opt);
