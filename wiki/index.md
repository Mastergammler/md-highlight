# Index


## Ideas
- [Coloring PERF] Optimize lookup table by creating a index like structure
    -> Order section list by first token (preserve internal order)
    -> Index points to first entry of first token + count
        => Reduces the numbers of lookups in the loop by ALOT

    > NOTE: Currently, this the tokenizer is the bigger bottleneck

```c
struct IndexEntry
{
    int count;
    int offset;
    TokenType token;
}
```
- [MEM-USE] Just have a "buffer" of lookahead length of the current 
  tokens, then I don't need to save the whole Token array all the time
  (which is around 16 KB / 2KB file)
  -> Just have a ring buffer kind of structure, that I can fill with it or 
     something
  
  > Just need to pay attention, to the wildcard sections, because they could 
  > be a flexible length, with then exceeds the buffer or smth
  > But for the usual case it should not be a problem, I could just limit
  > to 16 Token entries, which is way more than I usually need

- [Tokenizer PERF] Check for `if letter`, to not go through the whole symbol
  table every time -> this should catch 80% of cases or something already

## Questions
- Would it be better, to just tokenize, and then analyze the token stream, 
  instead of having a lookahead inside the tokenizer itself?
    -> It might even be more performant that way, 
       than to check against every single lookahead during tokenizing phase?


