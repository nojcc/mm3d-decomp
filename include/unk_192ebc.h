// The time FUN_00192ebc returns, in milliseconds, and the functions that take it apart.
#ifndef MM3D_UNK_192EBC_H
#define MM3D_UNK_192EBC_H

#include "global.h"

typedef struct Unk192EBC {
    s64 ms;
} Unk192EBC;

// A time split into its date and time of day.
typedef struct Unk19890C {
    /* 0x0 */ s32 year;
    /* 0x4 */ s8 month;
    /* 0x5 */ s8 day;
    /* 0x6 */ s8 unk_6;
    /* 0x7 */ s8 hour;
    /* 0x8 */ s8 minute;
    /* 0x9 */ s8 second;
    /* 0xA */ s16 unk_A;
} Unk19890C; // size = 0xC

extern "C" {
Unk192EBC FUN_00192ebc(void);            // 0x192EBC: the time it is
s32 FUN_001bd21c(s64* time);             // 0x1BD21C: the year
s32 FUN_001bd274(s64* time);             // 0x1BD274: the month
s32 FUN_001bd15c(s64* time);             // 0x1BD15C: the day
s32 FUN_001bd1b4(const s64* time);       // 0x1BD1B4: the hour
s32 FUN_001bd2cc(s64* time);             // 0x1BD2CC
Unk19890C FUN_0019890c(const s64* time); // 0x19890C

// 0x17B73C: writes the time it is, "yyyy:mm:dd hh:mm:ss"
void FUN_0017b73c(char* buffer);
}

#endif
