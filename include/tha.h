// The two-ended arena (src/game/TwoHeadArena.cpp), as mm's include/tha.h.
#ifndef MM3D_THA_H
#define MM3D_THA_H

#include "global.h"

typedef struct TwoHeadArena {
    /* 0x0 */ size_t size;
    /* 0x4 */ void* start;
    /* 0x8 */ void* head;
    /* 0xC */ void* tail;
} TwoHeadArena; // size = 0x10

extern "C" {
void THA_Init(TwoHeadArena* tha, void* start, size_t size); // 0x1393A4
void* THA_AllocTailAlign16(TwoHeadArena* tha, size_t size); // 0x14C324
s32 FUN_0014e314(TwoHeadArena* tha);                        // 0x14E314: the bytes left
void FUN_001393b8(TwoHeadArena* tha);                       // 0x1393B8: clears its four words
}

#endif
