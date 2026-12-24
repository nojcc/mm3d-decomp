/* armcc 5.04 b82 matched TU. */
/* FUN_001bd15c (0x1BD15C): the day of a time in milliseconds. FUN_001bd21c (0x1BD21C): the year of a time in
 * milliseconds. FUN_001bd274 (0x1BD274): the month of a time in milliseconds. Written from the game's code. */
#include "global.h"

extern "C" {

s32 FUN_001bd15c(s64* time) {
    s32 day;

    FUN_001c12c0(NULL, NULL, &day, (*time + 0x395F7CFC8400LL) / 86400000 - 0xB2407);
    return day;
}

s32 FUN_001bd21c(s64* time) {
    s32 year;

    FUN_001c12c0(&year, NULL, NULL, (*time + 0x395F7CFC8400LL) / 86400000 - 0xB2407);
    return year;
}

s32 FUN_001bd274(s64* time) {
    s32 month;

    FUN_001c12c0(NULL, &month, NULL, (*time + 0x395F7CFC8400LL) / 86400000 - 0xB2407);
    return month;
}
}
