// z_map_exp.c's data as far as the C reads it: the minimap's rectangle on the touch screen and mm's sLastRoomNum,
// reached from one address (Map_Update).
#ifndef MM3D_UNK_6891EC_H
#define MM3D_UNK_6891EC_H

#include "types.h"

typedef struct Unk6891EC {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ s16 width;
    /* 0x6 */ s16 height;
    /* 0x8 */ s16 lastRoomNum; // mm's sLastRoomNum
} Unk6891EC;

#ifdef __cplusplus
extern "C" {
#endif

extern Unk6891EC D_006891EC;

#ifdef __cplusplus
}
#endif

#endif
