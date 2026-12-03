#ifndef MDCOL_LIB_MODULE
#define MDCOL_LIB_MODULE

#include "types.h"

#define DEBUG false
#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))
#define NOT(expr) !(expr)
#define not(expr) !(expr)

extern str COLOR_TABLE[HL_count];

Tokenizer tok_init(str content);
TokenPosition tok_next(Tokenizer* tok);
SectionResult sec_next(Sectionizer* sec);
Sectionizer sec_init();

#endif
