// The class whose vtable address point is 0x63A44C (header at 0x63A444). No assert string names it. FUN_00175a88
// (0x175A88) holds the one instance, 0x71B000, the object func_00179AE8 fills lanes of. Its constructor (0x112CFC)
// clears +4, +8, +0xC and +0x34; its destructor (0x112D20) resets the vtable and calls FUN_00112af4. Its setup is
// DisplayBoardManager.cpp's FUN_001078ac: 0x105544 calls it on the object that 0x105528 constructs. It holds the
// frame's 2D draw queues (LAYOUT_DRAW_QUEUE_TOP and LAYOUT_DRAW_QUEUE_TOUCH in z3Dlayout.h are two of them, docs/hud.md
// "Minimap"): each has drawers and models. What LayoutDrawManager_Get returns is another object (0x6B35B0, vtable
// 0x63CD08), with queues of its own.
#ifndef MM3D_CLASS_0063A44C_H
#define MM3D_CLASS_0063A44C_H

#include "global.h"
#include "unk_79cec0.h"
#include "z3Dlayout.h"
#include "grezzo/class_0063c030.h"
#include "grezzo/class_0063c740.h"

#define BOARD_COUNT 48

struct Unk63A44C {
    Unk63A44C();          // 0x112CFC
    virtual ~Unk63A44C(); // [0] 0x112D20; [1] (deleting), [2] and [3] are 0

    /* 0x0004 */ s32 initialized;
    /* 0x0008 */ u32 unk_0008; // how many of drawers are in use (0x179A14, 0x179B1C)
    /* 0x000C */ u32 unk_000C; // how many of drawers2 and samplers are in use (0x191B6C, 0x191D10)
    /* 0x0010 */ char unk_0010[0x4];
    /* 0x0014 */ u32 queueCounts[LAYOUT_DRAW_QUEUE_COUNT]; // how many of each queue's drawers are in use
    /* 0x0034 */ Unk79CEC0* list;
    /* 0x0038 */ Unk79CEC0* lists[BOARD_COUNT];
    /* 0x00F8 */ Unk79CEC0* lists2[BOARD_COUNT];
    /* 0x01B8 */ Unk1F202C* samplers[BOARD_COUNT];
    /* 0x0278 */ Unk1F202C* samplers2[BOARD_COUNT];
    /* 0x0338 */ Unk63C030* drawers[BOARD_COUNT];
    /* 0x03F8 */ Unk63C030* drawers2[BOARD_COUNT];
    /* 0x04B8 */ Unk63C030* drawers3[BOARD_COUNT];
    /* 0x0578 */ Unk63C030* queues[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY];
    /* 0x3578 */ s32 priorities[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY]; // 0x1615AC sorts by them
    /* 0x6578 */ u32 unk_6578[LAYOUT_DRAW_QUEUE_COUNT]; // how many of each queue's models are in use
    /* 0x6598 */ struct Unk223EDC* unk_6598[LAYOUT_DRAW_QUEUE_COUNT][LAYOUT_DRAW_QUEUE_CAPACITY]; // the models
    /* 0x9598 */ s32 unk_9598[LAYOUT_DRAW_QUEUE_COUNT]
                             [LAYOUT_DRAW_QUEUE_CAPACITY]; // the models' priorities: 0x1B3DF8 sorts by them
}; // size = 0xC598: the same file's next object is at 0x727598

extern "C" {
void FUN_00112af4(Unk63A44C* self); // 0x112AF4: frees what FUN_001078ac makes
void FUN_001129ac(Unk63A44C* self, MtxF* arg1, MtxF* arg2, Vec3f* arg3, MtxF* arg4, MtxF* arg5,
                  Vec3f* arg6);        // 0x1129AC
extern const Unk79CEC0Desc D_0061FE10; // the draw lists' descriptions
extern const Unk79CEC0Desc D_0061FF28;
extern const Unk79CEC0Desc D_00620040;
}

#endif
