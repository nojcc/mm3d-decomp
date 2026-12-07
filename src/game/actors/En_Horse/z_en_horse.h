// Epona and the other horses. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Horse/z_en_horse.h, as far as the functions that read it need.
#ifndef MM3D_Z_EN_HORSE_H
#define MM3D_Z_EN_HORSE_H

#include "global.h"

#define ACTOR_EN_HORSE 0xD

#define ENHORSE_ACTION_INACTIVE 1
#define ENHORSE_ACTION_FOLLOW_PLAYER 3

#define ENHORSE_TURNING_TO_PLAYER (1 << 15)

#define ENHORSE_ANIM_WALK 4
#define ENHORSE_ANIM_TROT 5
#define ENHORSE_ANIM_GALLOP 7 // mm's 6
#define ENHORSE_ANIM_9 9      // MM3D's own moving animation

#define HORSE_TYPE_2 2

#define NA_SE_EV_HORSE_RUN 0x100025A
#define NA_SE_EV_KID_HORSE_RUN 0x1000299

#define ENHORSE_ANIM_LINK_CHILD_00BDE0 ((struct AnimationHeader*)21) // mm's object_horse_link_child_Anim_00BDE0

typedef struct EnHorse {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 action; // ENHORSE_ACTION_*: a byte here, where mm's is an s32
    /* 0x1F9 */ char unk_1F9[0xB];
    /* 0x204 */ u8 type; // HORSE_TYPE_*, the index of sAnimationHeaders
    /* 0x205 */ char unk_205[0x13];
    /* 0x218 */ SkelAnime skelAnime; // mm's skin.skelAnime
    /* 0x2A0 */ char unk_2A0[0xC98];
    /* 0xF38 */ u32 stateFlags; // ENHORSE_*
    /* 0xF3C */ char unk_F3C[0x20];
    /* 0xF5C */ u8 animIndex; // ENHORSE_ANIM_*
    /* 0xF5D */ char unk_F5D[0x3];
    /* 0xF60 */ f32 curFrame;
    /* 0xF64 */ char unk_F64[0x214];
    /* 0x1178 */ s32 cueChannel;
} EnHorse;

#ifdef __cplusplus
extern "C" {
#endif

extern struct AnimationHeader** sAnimationHeaders[]; // 0x00679174, by type then ENHORSE_ANIM_*

void EnHorse_ResolveCollision(EnHorse* self, PlayState* play, CollisionPoly* colPoly);            // 0x4D8DB0
void EnHorse_StartMovingAnimation(EnHorse* self, u8 animIndex, f32 morphFrames, f32 startFrames); // 0x515CB8

#ifdef __cplusplus
}
#endif

#endif
