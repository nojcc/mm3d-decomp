// An animation task, as MM3D keeps it in PlayState.animTaskQueue (FUN_00232168 gives the next one). The names are from
// zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64animation.h: AnimTask and, for the two values the fills here
// store, AnimTaskType. MM3D keeps the type after the data.
#ifndef MM3D_UNK_229128_H
#define MM3D_UNK_229128_H

#include "global.h"

typedef enum AnimTaskType { ANIMTASK_COPY = 1, ANIMTASK_INTERP = 2 } AnimTaskType;

typedef struct AnimTask {
    /* 0x00 */ char unk_00[0x8];
    /* 0x08 */ u8 group; // D_006A0158.unk_8, mm's sCurAnimTaskGroup
    /* 0x09 */ u8 vecCount;
    /* 0x0C */ SkelJoint* dest; // FUN_00229128 gives an interpolation its base here
    /* 0x10 */ SkelJoint* src;  // the copy's source, the interpolation's base
    /* 0x14 */ SkelJoint* mod;
    /* 0x18 */ f32 weight;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ u8 type; // ANIMTASK_*
} AnimTask;             // size = 0x24

#endif
