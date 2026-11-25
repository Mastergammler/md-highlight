---
MyProperty: Something here
---
# Basic colorigns

#ticket/done 

[STATE] Didn't quite finish the extra thing, but I want to check first how 
        it integrates with the rest, generally it shoulds be fine

## Tasks
- [x] Hanlding `[[ ... ]]` - open close symbols
- [x] Tokenizer
    - [x] Starting and stopping
    - [x] Differentiatie between single and double
    - [x] Detect endings
    - [x] Color sub tokens differently
    - [x] Different start & end handling
    - [x] Headline & Tag patterns
- [x] Later handlings
    - [x] Handling `-` lines
    - [x] Handling `- [ ]`
    - [x] Handling `- [x]`
    - [x] Handling `->` & `=>`
    - [x] Single [blocks]
    - [x] Properties `Something:` => LineStart/Space | Text | : | Text? | NL
    - [x] `---` Single token
    - [x] `[[ ... | ... ]]` handling (TOK_TEXT as end token with LA?)
    - [x] Handling `n.` lines
- [x] Code blocks
    - [x] Handling `>>` - pink
    - [x] Handling `>` - Usual
    - [x] Fix Code block proper handling
    - [x] Fix code black again (state machine issue?)
- [x] Extra stuff
    - [x] End of line highlights - H1 full width
    - [x] Special length highlights `>> etc`
        - [x] Space skipped ...
    - [ ] ~H2 underline end of line?~
- [x] Parser Improvements
    - [x] Parse into token array first
    - [x] Parse Highlight Sections
    - [x] Create Pattern parser
    - [ ] ~Fix state machine?~
    - [x] Link handling working properly
- [x] End of line abort
    - [x] End of line handlign for tags
- [ ] Last cleanups
    - [ ] Proper highlight definition handling
        - [ ] Extra style definiton per styling
    - [ ] Hard Reset for stopping a highligt section?
        - [ ] Hard reset for NL automatically
        - [ ] Hard reset definition per styling

[[links etc]]
[[a long link|ll]]
[[this is a link - hello]]
## Descriptions

**What do i want**
- Matching numbered lists
    -> Detecting `1234567890`
    -> Followed by `.`
        >> We should not do things like that

*Text questions*
- Should things like numbers or '.' or '-' break up text sections?
    -> Probably not, there are only certain symbols that stop text!
    -> The question would be, which parts should it be
    => This is mostly not necessary anymore

<< As it turns out, it doesn't make sense to accumulate tokens into the text >>
    -> The reason is simple, because space has a meaning in certain context
    -> It is not job of the tokenizer to handle this!


>> In order to parse links properly, i need text subsection coloring!
>> But now we have to sections
    >> And even indented ones work!
