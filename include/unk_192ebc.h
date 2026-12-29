// The time FUN_00192ebc returns, in milliseconds, and the functions that take it apart.
#ifndef MM3D_UNK_192EBC_H
#define MM3D_UNK_192EBC_H

#include "global.h"

typedef struct Unk192EBC {
    s64 ms;
} Unk192EBC;

extern "C" {
Unk192EBC FUN_00192ebc(void);      // 0x192EBC: the time it is
s32 FUN_001bd21c(s64* time);       // 0x1BD21C: the year
s32 FUN_001bd274(s64* time);       // 0x1BD274: the month
s32 FUN_001bd15c(s64* time);       // 0x1BD15C: the day
s32 FUN_001bd1b4(const s64* time); // 0x1BD1B4: the hour
s32 FUN_001bd2cc(s64* time);       // 0x1BD2CC
}

#endif
