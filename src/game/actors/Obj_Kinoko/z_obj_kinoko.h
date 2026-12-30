// The magic mushroom. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kinoko/z_obj_kinoko.h. MM3D's spores are new.
#ifndef MM3D_Z_OBJ_KINOKO_H
#define MM3D_Z_OBJ_KINOKO_H

#include "global.h"
#include "color.h"
#include "unk_actor_multi_effect.h"

// MM3D's: one of the spores that rise from it (0x466664 moves them, 0x466524 draws them).
typedef struct ObjKinokoSpore {
    /* 0x00 */ s16 timer; // 0 when it's free
    /* 0x02 */ s16 alpha;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f velocity;
    /* 0x1C */ f32 scale;
} ObjKinokoSpore; // size = 0x20

#define OBJ_KINOKO_SPORE_MAX 8

typedef struct ObjKinoko {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ Unk21ACB4* effect;
    /* 0x1FC */ ObjKinokoSpore spores[OBJ_KINOKO_SPORE_MAX];
    /* 0x2FC */ char unk_2FC[0x4];
} ObjKinoko; // size = 0x300 (0x68B47C)

#endif
