// The Moon and its effects. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fall/z_en_fall.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FALL_H
#define MM3D_Z_EN_FALL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's offsets.
typedef struct {
    /* 0x00 */ u8 modelIndex;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f velocity;
    /* 0x1C */ Vec3s rot;
    /* 0x22 */ char unk_22[0x6]; // MM3D's effect is 0x28 bytes (mm's 0x24)
} EnFallDebrisEffect;            // size = 0x28

#define EN_FALL_DEBRIS_EFFECT_COUNT 25 // mm's 50

extern EnFallDebrisEffect debrisEffects[EN_FALL_DEBRIS_EFFECT_COUNT]; // 0x79A23C

typedef struct EnFall {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 dayStartTime;
    /* 0x1FA */ s16 currentDay;
    /* 0x1FC */ u16 flags;
    /* 0x1FE */ char unk_1FE[0x2];
    /* 0x200 */ f32 scale;
    /* 0x204 */ union {
        f32 eyeGlowIntensity;
        f32 fireballIntensity;
        f32 fireRingAlpha;
    };
    /* 0x208 */ union {
        s32 fireballAlpha;
        s32 activeDebrisEffectCount;
    };
    /* 0x20C */ s16 fireWallYScale;
    /* 0x20E */ u8 unk_20E; // MM3D's: the moon is drawn only while it is set
    /* 0x20F */ char unk_20F[0x1];
    /* 0x210 */ void (*actionFunc)(struct EnFall*, PlayState*);
    /* 0x214 */ struct Model* unk_214; // MM3D's: the model of the fireball or the Moon's Tear, made at its first draw
} EnFall;

#define FLAG_FIRE_BALL_INTENSIFIES (1 << 0)
#define FLAG_FIRE_RING_APPEARS (1 << 1)
#define NA_SE_IT_DM_RING_EXPLOSION 0x1000229
#define EN_FALL_TYPE(thisx) (((thisx)->params & 0xF80) >> 7)
#define EN_FALL_TYPE_LODMOON_INVERTED_STONE_TOWER 12 // mm's EnFallType

#define CLEAR_TAG_PARAMS(type) (type)
#define CLEAR_TAG_LARGE_EXPLOSION 1

void EnFall_OpenMouthMoon_Draw(Actor* thisx, PlayState* play);                                 // 0x3F9484
void EnFall_StoppedOpenMouthMoon_PerformCutsceneActions(struct EnFall* self, PlayState* play); // 0x25A0C4
void EnFall_MoonsTear_Draw(Actor* thisx, PlayState* play);                                     // 0x4800E8
void FUN_00416d08(struct EnFall* self, PlayState* play);          // mm's EnFall_MoonsTear_DoNothing; a bare bx lr
void EnFall_MoonsTear_Fall(struct EnFall* self, PlayState* play); // 0x416D0C
void EnFall_Moon_Draw(Actor* thisx, PlayState* play);             // 0x3CE4AC
void FUN_003ce5c4(Actor* thisx, PlayState* play);                 // 0x3CE5C4, mm's EnFall_Update
void EnFall_Moon_AdjustScaleAndPosition(struct EnFall* self, PlayState* play); // 0x316DDC
void EnFall_Moon_PerformDefaultActions(struct EnFall* self, PlayState* play);  // 0x57A148
void EnFall_Fireball_Draw(Actor* thisx, PlayState* play);                      // 0x4248FC
void EnFall_Fireball_Update(Actor* thisx, PlayState* play);                    // 0x424A00
void EnFall_FireRing_Update(Actor* thisx, PlayState* play);                    // 0x457254
s32 EnFall_RisingDebris_InitializeEffect(struct EnFall* self);                 // 0x2A2EA4

#ifdef __cplusplus
}
#endif

#endif
