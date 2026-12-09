// Wart (Great Bay Temple mini-boss). From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Boss_04/z_boss_04.h; its fields at MM3D's offsets (Actor is 0x1F8 bytes), as far as the
// functions in this directory read them. MM3D's skeleton fields fill 0x1F8-0x5C8 (mm: SkelAnime and the joint and
// morph tables at 0x144-0x1F4); from unk_1F4 the fields are mm's 0x3D4 bytes on, and from unk_2C8 0x3F4 bytes on
// (a JntSph element is 0x50 bytes).
#ifndef MM3D_Z_BOSS_04_H
#define MM3D_Z_BOSS_04_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct Boss04;

typedef void (*Boss04ActionFunc)(struct Boss04*, PlayState*);

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_LARGE_EXPLOSION 1

typedef struct Boss04 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8_skel[0x3D0]; // MM3D's skeleton; mm's unk_1F8 is a field below
    /* 0x5C8 */ s16 unk_1F4;
    /* 0x5CA */ u8 unk_1F6;
    /* 0x5CB */ u8 unk_1F7;
    /* 0x5CC */ s16 unk_1F8;
    /* 0x5CE */ s16 unk_1FA;
    /* 0x5D0 */ char unk_5D0[0x2];
    /* 0x5D2 */ s16 unk_1FE;
    /* 0x5D4 */ s16 unk_200;
    /* 0x5D8 */ Boss04ActionFunc actionFunc;
    /* 0x5DC */ ColliderJntSph collider1;
    /* 0x5FC */ ColliderJntSphElement collider1Elements[1];
    /* 0x64C */ ColliderJntSph collider2;
    /* 0x66C */ ColliderJntSphElement collider2Elements[1];
    /* 0x6BC */ s16 unk_2C8;
    /* 0x6C0 */ f32 unk_2CC;
    /* 0x6C4 */ f32 unk_2D0;
    /* 0x6C8 */ s16 unk_2D4;
    /* 0x6CA */ s16 unk_2D6;
    /* 0x6CC */ s16 unk_2D8;
    /* 0x6CE */ s16 unk_2DA;
    /* 0x6D0 */ char unk_6D0[0x4];
    /* 0x6D4 */ s16 unk_2E0;
    /* 0x6D6 */ s16 unk_2E2;
    /* 0x6D8 */ Vec3f unk_2E4[16]; // the eyeballs' places, by EnTanron2's params
    /* 0x798 */ char unk_798[0x350];
    /* 0xAE8 */ s16 unk_6F4;
    /* 0xAEA */ s16 unk_6F6; // the eyeballs left
    /* 0xAEC */ f32 unk_6F8;
    /* 0xAF0 */ f32 unk_6FC;
    /* 0xAF4 */ f32 unk_700;
} Boss04;

#ifdef __cplusplus
}
#endif

#endif
