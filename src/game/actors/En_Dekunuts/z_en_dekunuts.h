// The Mad Scrub. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dekunuts/z_en_dekunuts.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DEKUNUTS_H
#define MM3D_Z_EN_DEKUNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDekunuts;

#define ENDEKUNUTS_BODYPART_MAX 8
#define ENDEKUNUTS_GET_FF00_0 0
#define ENDEKUNUTS_GET_FF00_1 1
#define ENDEKUNUTS_GET_FF00_2 2

typedef void (*EnDekunutsActionFunc)(struct EnDekunuts*, PlayState*);

typedef struct EnDekunuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x410];
    /* 0x694 */ void* model;
    /* 0x698 */ EnDekunutsActionFunc actionFunc;
    /* 0x69C */ u8 unk_18C; // mm's names, after their offsets there
    /* 0x69D */ u8 unk_18D;
    /* 0x69E */ u8 drawDmgEffType;
    /* 0x69F */ char unk_69F[0x1];
    /* 0x6A0 */ s16 unk_190; // mm's name, after its offset there
    /* 0x6A2 */ s16 unk_192;
    /* 0x6A4 */ s16 unk_194; // mm's name, after its offset there
    /* 0x6A6 */ char unk_6A6[0x2];
    /* 0x6A8 */ f32 drawDmgEffAlpha;
    /* 0x6AC */ f32 drawDmgEffScale;
    /* 0x6B0 */ f32 drawDmgEffFrozenSteamScale;
    /* 0x6B4 */ Vec3f bodyPartsPos[ENDEKUNUTS_BODYPART_MAX];
    /* 0x714 */ ColliderCylinder collider;
} EnDekunuts;

#define DEKU_SCRUB_ANIM_BURROW ((struct AnimationHeader*)2) // mm's gDekuScrubBurrowAnim, an index
#define DEKU_SCRUB_ANIM_SPIT ((struct AnimationHeader*)0)   // mm's gDekuScrubSpitAnim, an index
#define DEKU_SCRUB_ANIM_DAMAGE ((struct AnimationHeader*)1) // mm's gDekuScrubDamageAnim, an index
#define DEKU_SCRUB_ANIM_DIE ((struct AnimationHeader*)3)    // mm's gDekuScrubDieAnim, an index
#define DEKU_SCRUB_ANIM_DAMAGE_LAST_FRAME 21                // mm's Animation_GetLastFrame(&gDekuScrubDamageAnim)
#define DEKU_SCRUB_ANIM_RUN 9                               // mm's gDekuScrubRunAnim, an index
#define DEKU_SCRUB_ANIM_LOOK_AROUND 5                       // mm's gDekuScrubLookAroundAnim, an index
#define DEKU_SCRUB_ANIM_UP ((struct AnimationHeader*)6)     // mm's gDekuScrubUpAnim, an index
#define DEKU_SCRUB_ANIM_PANTING 7                           // mm's gDekuScrubPantingAnim, an index
#define DEKU_SCRUB_ANIM_IDLE ((struct AnimationHeader*)8)   // mm's gDekuScrubIdleAnim, an index

#define DEKU_FLOWER_TYPE_PINK_WITH_INITIAL_BOUNCE 1
#define OBJECT_DEKUNUTS_MM3D 0x40       // MM3D's id
#define DEKU_SCRUB_FLOWER_FRAGMENT_DL 3 // mm's gDekuScrubFlowerFragmentDL, an index

extern Color_RGBA8 D_808BEF90; // 0x0067325C, func_808BE4D4's prim color
extern Color_RGBA8 D_808BEF94; // 0x00673260, func_808BE4D4's env color

void func_808BDEF8(EnDekunuts* self, PlayState* play); // 0x55AD20
void func_808BDD54(EnDekunuts* self, PlayState* play); // 0x2FCB90
void func_808BE4D4(EnDekunuts* self, PlayState* play); // 0x555400
void func_808BE22C(EnDekunuts* self, PlayState* play); // 0x563A18
void func_808BDFB8(EnDekunuts* self, PlayState* play); // 0x27BE70
void func_808BE358(EnDekunuts* self, PlayState* play); // 0x279BF0
void func_808BE3FC(EnDekunuts* self, PlayState* play); // 0x565F4C
void func_808BDA4C(EnDekunuts* self, PlayState* play); // 0x27406C
void func_808BD8D8(EnDekunuts* self, PlayState* play); // 0x37A170
void func_808BD7D4(EnDekunuts* self, PlayState* play); // 0x37DF34
void func_808BD870(EnDekunuts* self);                  // 0x46C61C
void func_808BD428(EnDekunuts* self);                  // 0x3BC5D0
void func_808BD49C(EnDekunuts* self, PlayState* play); // 0x2A682C
void func_808BE6C4(EnDekunuts* self, PlayState* play); // 0x56F3B8
void func_808BDF60(EnDekunuts* self);                  // 0x37CADC

static inline void func_808BDC9C(EnDekunuts* self) {
    FUN_00515538(&self->skelAnime, DEKU_SCRUB_ANIM_BURROW, -5.0f);
    self->unk_190 = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_NUTS_DOWN);
    self->actionFunc = func_808BDD54;
}

#ifdef __cplusplus
}
#endif

#endif
