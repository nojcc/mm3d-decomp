// DisplayBoardManager.cpp's object, as far as its setup (FUN_001078ac, 0x1078AC) writes it.
#ifndef MM3D_UNK_1078AC_H
#define MM3D_UNK_1078AC_H

#include "global.h"
#include "unk_79cec0.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"

#define BOARD_COUNT 48

typedef struct Unk1078AC {
    /* 0x0000 */ char unk_0000[0x4];
    /* 0x0004 */ s32 initialized;
    /* 0x0008 */ char unk_0008[0xC];
    /* 0x0014 */ u32 unk_0014[8];
    /* 0x0034 */ Unk79CEC0* list;
    /* 0x0038 */ Unk79CEC0* lists[BOARD_COUNT];
    /* 0x00F8 */ Unk79CEC0* lists2[BOARD_COUNT];
    /* 0x01B8 */ Unk1F202C* samplers[BOARD_COUNT];
    /* 0x0278 */ Unk1F202C* samplers2[BOARD_COUNT];
    /* 0x0338 */ Unk63C030* drawers[BOARD_COUNT];
    /* 0x03F8 */ Unk63C030* drawers2[BOARD_COUNT];
    /* 0x04B8 */ Unk63C030* drawers3[BOARD_COUNT];
    /* 0x0578 */ u8 unk_0578[0x3000];
    /* 0x3578 */ u8 unk_3578[0x3000];
    /* 0x6578 */ u32 unk_6578[8];
    /* 0x6598 */ u8 unk_6598[0x3000];
    /* 0x9598 */ u8 unk_9598[0x3000];
} Unk1078AC;

extern "C" {
extern const Unk79CEC0Desc D_0061FE10; // the draw lists' descriptions
extern const Unk79CEC0Desc D_0061FF28;
extern const Unk79CEC0Desc D_00620040;
}

#endif
