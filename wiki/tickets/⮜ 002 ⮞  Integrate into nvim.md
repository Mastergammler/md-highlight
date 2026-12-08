#ticket/open

# Nvim integration preparation

## Tasks
- [x] Return type to a color range format (from/to/col/line)
- [x] Check lua integration & how to pass it
- [x] Create shared header
- [x] Compile library file
- [x] Flatten array structure
- [x] Implement lib method
- [x] Setup Lib Build
- [x] Handle memory properly (free unused etc)
- [x] Handle lib init properly
- [x] Nvim integration
    - [x] Load header + lib via ffi
    - [x] Implement parsing method
    - [x] Map color regions
    - [x] Apply during file change
    - [x] Disable treesitter
- [x] Cross platform
    - [x] Built on mac
    - [x] Check integration on mac
- [x] Fixing
    - [x] Don't use pre processor directives in `lib.h`
    - [x] EOF needs to stop teh while loops
    - [x] NL needs to terminate most things (it's better handling)
- [ ] Stylingns
    - [ ] Apply eol stylings etc

## Description

>> This is working nicely it seems for now

```hello
there
```
