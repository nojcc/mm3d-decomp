// The large snowball actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SNOWBALL_H
#define MM3D_Z_OBJ_SNOWBALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OBJSNOWBALL_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x3F)
#define OBJSNOWBALL_GET_7F00(thisx) (((thisx)->params >> 8) & 0x7F)

struct ObjSnowball;

typedef void (*ObjSnowballActionFunc)(struct ObjSnowball*, PlayState*);

typedef struct ObjSnowball {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderJntSph collider;
    /* 0x218 */ char unk_218[0x50];
    /* 0x268 */ ObjSnowballActionFunc actionFunc; // mm's 0x1A4
    /* 0x26C */ char unk_26C[0x61];
    /* 0x2CD */ s8 unk_209;
    /* 0x2CE */ s8 unk_20A; // mm's names, after their offsets there
    /* 0x2CF */ s8 unk_20B;
    /* 0x2D0 */ char unk_2D0[0x4];
    /* 0x2D4 */ s8 unk_210;
    /* 0x2D5 */ s8 unk_211;  // mm's names, after their offsets there
    /* 0x2D6 */ s8 unk_2D6;  // MM3D's; ObjSnowball_Update draws no shadow while it is set
    /* 0x2D8 */ void* model; // MM3D's
} ObjSnowball;               // size = 0x2DC (at least)

void func_80B04350(ObjSnowball* self, PlayState* play); // 0x581964
void func_80B0457C(ObjSnowball* self, PlayState* play); // 0x340674
void ObjSnowball_Update(Actor* thisx, PlayState* play); // 0x4AA1A0

// mm's ObjSnowballStruct2
typedef struct ObjSnowballStruct2 {
    /* 0x0 */ s16 actorId;
    /* 0x2 */ s16 unk_02;
    /* 0x4 */ void (*unk_04)(ObjSnowball*, PlayState*);
} ObjSnowballStruct2; // size = 0x8

extern Color_RGBA8 D_0068BE58; // mm's D_80B04FB4
extern Color_RGBA8 D_0068BE5C; // mm's D_80B04FB8
extern ObjSnowballStruct2 D_0068BE7C[];

void FUN_00445010(ObjSnowball* self, PlayState* play); // 0x445010
void FUN_004454e4(ObjSnowball* self, PlayState* play); // 0x4454E4

static inline void func_80B03FF8(ObjSnowball* self, PlayState* play) {
    s16 rotY = self->actor.home.rot.y;
    ObjSnowballStruct2* sp18 = &D_0068BE7C[rotY];

    if (sp18->unk_04 != NULL) {
        sp18->unk_04(self, play);
    }

    Actor_PlaySfx(&self->actor, NA_SE_EV_SNOWBALL_BROKEN);

    if (rotY == 5) {
        Flags_SetSwitch(play, OBJSNOWBALL_GET_SWITCH_FLAG(&self->actor));
    }
}

#ifdef __cplusplus
}
#endif

#endif
