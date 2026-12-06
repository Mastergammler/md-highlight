#ifndef MDCOL_LIB_MODULE
#define MDCOL_LIB_MODULE

#include "types.h"

#ifndef TEST_LIB_ENV
#define TEST_LIB_ENV false
#endif

#ifndef DEBUG
#define DEBUG false
#endif

#ifndef PROFILE
#define PROFILE true
#endif

#define LEN(arr) (sizeof(arr) / sizeof(arr[0]))
#define NOT(expr) !(expr)
#define not(expr) !(expr)

extern str COLOR_TABLE[HL_count];

Tokenizer tok_init(str content);
TokenPosition tok_next(Tokenizer* tok);
SectionResult sec_next(Sectionizer* sec);
Sectionizer sec_init();

#endif
