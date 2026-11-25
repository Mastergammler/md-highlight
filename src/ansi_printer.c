#include "internal.h"

void ansi_colorize(str content, HighlightSection section, StrBuilder* strb)
{
    if (section.trigger.len > 0)
    {
        ColorSection col = section.trigger;
        str text = str_sub(content, col.start_pos, col.start_pos + col.len);
        strb_add(COLOR_TABLE[col.styling], strb, &Prog.dyn_mem);

        // TODO: one per items, to get the right one!
        if (section.hl.flags & STYLE_FULL_WIDTH)
        {
            strb_add(ANSI_FULL_LINE, strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    if (section.text.len > 0)
    {
        ColorSection col = section.text;
        str text = str_sub(content, col.start_pos, col.start_pos + col.len);
        strb_add(COLOR_TABLE[col.styling], strb, &Prog.dyn_mem);

        // TODO: get col width value form somewhere
        int colWidth = 80;
        if (section.hl.flags & STYLE_COL_WIDTH)
        {
            // Apply color -> erase till end, for background
            // -> Reset to erase last columns (at col 80)
            // Reapply styling - this is the ansi workaround
            strb_add(str_formatc(ANSI_EOL, fmt_n(colWidth),
                                 fmt_n(section.text.start_col)),
                     strb, &Prog.dyn_mem);
            strb_add(COLOR_TABLE[col.styling], strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    if (section.terminator.len > 0)
    {
        ColorSection col = section.terminator;
        str text = str_sub(content, col.start_pos, col.start_pos + col.len);

        // HACK: not the best solution, but for testing now it works
        if (text.len >= 1 && text.chars[0] == '\n')
        {
            strb_add(ANSI_RESET, strb, &Prog.dyn_mem);
        }
        else
        {
            strb_add(COLOR_TABLE[col.styling], strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    strb_add(ANSI_RESET, strb, &Prog.dyn_mem);
}

void add_section_color(Tokenizer* tok, StrBuilder* strb)
{
    // TODO: the special colorings should be part of the
    // auctual color mappings, since it's dependant on the color
    // that came before!

    switch (tok->cur_section)
    {
        case SECP_NONE: break;
        case SECP_INIT:
            strb_add(COLOR_TABLE[tok->highlight.start], strb, &Prog.dyn_mem);
            if (tok->highlight.full_width)
            {
                strb_add(ANSI_FULL_LINE, strb, &Prog.dyn_mem);
            }
            break;
        case SECP_TEXT:
            strb_add(COLOR_TABLE[tok->highlight.text], strb, &Prog.dyn_mem);
            if (tok->highlight.col_width > 0)
            {
                // NOTE: this save hack only works till we resize the terminal
                //  -> which is fine I suppose, then we just need to refresh
                //  => And nvim probably handles it differently anyway

                // terminal col starts at 1
                strb_add(str_formatc(ANSI_EOL, fmt_n(tok->highlight.col_width),
                                     fmt_n(tok->highlight.trigger.count + 1)),
                         strb, &Prog.dyn_mem);
                strb_add(COLOR_TABLE[tok->highlight.text], strb, &Prog.dyn_mem);
            }
            break;
        case SECP_TEXT_REPEAT:
            // the text section can have multiple tokens insiede
            // -> But we only need to apply the color once, the first time
            // => Or just accumulate them all into one
            break;
        case SECP_TERM:
            strb_add(COLOR_TABLE[tok->highlight.term], strb, &Prog.dyn_mem);
            break;
        case SECP_RESET: /*highlight_reset(tok, strb);*/ break;
        default:
            str_printc("ERR: Section was: %", fmt_n(tok->cur_section));
            break;
    }
}
