#include "internal.h"

void ansi_colorize_region(str content, ColorRegion region, StrBuilder* strb)
{
    str text = str_sub(content, region.file_pos.start_pos,
                       region.file_pos.start_pos + region.file_pos.len);
    strb_add(COLOR_TABLE[region.loc.style_id], strb, &Prog.dyn_mem);

    if (region.loc.style_flags & STYLE_FULL_WIDTH)
    {
        strb_add(ANSI_FULL_LINE, strb, &Prog.dyn_mem);
    }
    else if (region.loc.style_flags & STYLE_COL_WIDTH)
    {
        // TODO: get col width value form somewhere
        int colWidth = 80;
        // Apply color -> erase till end, for background
        // -> Reset to erase last columns (at col 80)
        // Reapply styling - this is the ansi workaround
        strb_add(
            str_formatc(ANSI_EOL, fmt_n(colWidth), fmt_n(region.loc.start_col)),
            strb, &Prog.dyn_mem);
        strb_add(COLOR_TABLE[region.loc.style_id], strb, &Prog.dyn_mem);
    }

    strb_add(text, strb, &Prog.dyn_mem);
    strb_add(ANSI_RESET, strb, &Prog.dyn_mem);
}

void ansi_colorize_section(str content, HighlightSection section,
                           StrBuilder* strb)
{
    if (section.trigger.file_pos.len > 0)
    {
        ColorRegion col = section.trigger;
        str text = str_sub(content, col.file_pos.start_pos,
                           col.file_pos.start_pos + col.file_pos.len);
        strb_add(COLOR_TABLE[col.loc.style_id], strb, &Prog.dyn_mem);

        // TODO: one per items, to get the right one!
        if (section.hl.flags & STYLE_FULL_WIDTH)
        {
            strb_add(ANSI_FULL_LINE, strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    if (section.text.file_pos.len > 0)
    {
        ColorRegion col = section.text;
        str text = str_sub(content, col.file_pos.start_pos,
                           col.file_pos.start_pos + col.file_pos.len);
        strb_add(COLOR_TABLE[col.loc.style_id], strb, &Prog.dyn_mem);

        // TODO: get col width value form somewhere
        int colWidth = 80;
        if (section.hl.flags & STYLE_COL_WIDTH)
        {
            // Apply color -> erase till end, for background
            // -> Reset to erase last columns (at col 80)
            // Reapply styling - this is the ansi workaround
            strb_add(str_formatc(ANSI_EOL, fmt_n(colWidth),
                                 fmt_n(section.text.loc.start_col)),
                     strb, &Prog.dyn_mem);
            strb_add(COLOR_TABLE[col.loc.style_id], strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    if (section.terminator.file_pos.len > 0)
    {
        ColorRegion col = section.terminator;
        str text = str_sub(content, col.file_pos.start_pos,
                           col.file_pos.start_pos + col.file_pos.len);

        // HACK: not the best solution, but for testing now it works
        if (text.len >= 1 && text.chars[0] == '\n')
        {
            strb_add(ANSI_RESET, strb, &Prog.dyn_mem);
        }
        else
        {
            strb_add(COLOR_TABLE[col.loc.style_id], strb, &Prog.dyn_mem);
        }

        strb_add(text, strb, &Prog.dyn_mem);
    }

    strb_add(ANSI_RESET, strb, &Prog.dyn_mem);
}
