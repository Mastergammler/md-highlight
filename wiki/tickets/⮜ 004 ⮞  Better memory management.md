# Improving memory management

#ticket/open

## Tasks
- [x] Optimizing struct memory usage
    - [x] Shrink types
    - [x] Remove unneeded data from them
    - [x] Filtering out empty stylings
- [x] Fixing crashes when out of memory
- [x] Adding ability to debug memory
- [ ] Clearing old memory sections?
    - [ ] ~Implementing circular buffer?~
    - [x] Change to on-demand parsing
    - [ ] Create lookahead buffer for tokens (based on pattern length)
- [x] Improve token lookup

## Description

*Main issue:* When the file get's too big, it crashes [[nvim]] because the 
arena can't allocate more space

*Secondary problem:* 
- Freeing memory is not as simple, because I don't reallocate space at the 
  beginning
  -> I would need to implement some [[circular buffer]] handling
  -> This would probably work, beacuse the memory handling is strictly 
     [[sequential]] here

>> It's better to do the things just on demand, because freeing doesn't work
    -> The problem is, that we need most of the data, before it is copied
    -> We wouldn't actually save much, but we can do it on demand
    -> Biggest memory usage are the sections anyway, and we don't actually
       need to store them

#### Struct size
- We can just limit most things to 16B uint -> 65536 file length is very 
  reasonable
  -> Flags + hl types for 256 also sufficient
- We can remove the len & pos data, by splitting the struct up
    -> And adding a test / ansi / lean / line mode for nvim only
    -> Where we only allocate one of the structs!

=> After memory structure optimization, we now have reduced the memory usage 
   by 70% (when using ansi), which is already quite good [16x]
   -> We now landed at about [5x] the file size
   -> when removing the token array, we can then land around [1.25x]
      size only, and if I do some bit packing, maybe I can get to [1:1]

      < With filtering out styleid=0 regions, we're already at [0.8x] only >

      > But there the question is, if it's worth the [[complexity]], because 
      > Then I prolly have to unpack during reading, which makes the 
      > implementation more difficult after that ...

>> These values are just averages, actual size depend on the content of the file
    -> Because it differs how many different sections are on the page

