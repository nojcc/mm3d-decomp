// Soft sprite effects: the type of each, and the parameters its spawn function fills in.
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/tables/effect_ss_table.h and the
// effects' headers in src/overlays/effects. MM3D's spawn functions (z_effect_soft_sprite_old_init.cpp)
// compile to the same bytes over these, which confirms every field they write and each type's value.
#ifndef MM3D_Z3DEFFECT_H
#define MM3D_Z3DEFFECT_H

#include "color.h"
#include "z3Dmath.h"

struct Actor;
struct PlayState;
struct EffectSs;

typedef void (*EffectSsUpdateFunc)(struct PlayState* play, u32 index, struct EffectSs* effectSs);
typedef void (*EffectSsDrawFunc)(struct PlayState* play, u32 index, struct EffectSs* effectSs);

// One soft sprite effect; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/z64effect_ss.h.
// EffectSsSibuki_Update reads it at the N64 game's offsets.
typedef struct EffectSs {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ EffectSsUpdateFunc update;
    /* 0x28 */ EffectSsDrawFunc draw;
    /* 0x2C */ Vec3f vec;
    /* 0x38 */ void* gfx;
    /* 0x3C */ struct Actor* actor;
    /* 0x40 */ s16 regs[13]; // each effect's own; its file names them
    /* 0x5A */ u16 flags;
    /* 0x5C */ s16 life; // -1: the entry is free
    /* 0x5E */ u8 priority;
    /* 0x5F */ u8 type;
    // MM3D's: EffectSsEnIce_Init stores FUN_00231cb0's result in unk_68 and 1 in unk_6C.
    /* 0x60 */ void* unk_60;             // EffectEnIceBlock_Draw hands it to FUN_0021a1e4
    /* 0x64 */ class Unk63C030** unk_64; // FUN_001fd604's drawers, set by EffectSs_Spawn (0x22181C)
    /* 0x68 */ struct Model* unk_68;
    /* 0x6C */ s32 unk_6C;
    /* 0x70 */ struct EffectSs* next; // MM3D's: the entries are in lists
    /* 0x74 */ struct EffectSs* prev;
    /* 0x78 */ s32 unk_78; // its index in the table (0x175790)
} EffectSs;                // size = 0x7C (0x138ECC; mm's is 0x60)

// The heads of two of the lists (FUN_001d8e78).
extern EffectSs D_007962C0; // 0x7962C0, entries without a model
extern EffectSs D_0079633C; // 0x79633C, entries that keep theirs

typedef enum EffectSsType {
    /* 0x00 */ EFFECT_SS_DUST,
    /* 0x01 */ EFFECT_SS_KIRAKIRA,
    /* 0x02 */ EFFECT_SS_UNSET_02,
    /* 0x03 */ EFFECT_SS_BOMB2,
    /* 0x04 */ EFFECT_SS_BLAST,
    /* 0x05 */ EFFECT_SS_G_SPK,
    /* 0x06 */ EFFECT_SS_D_FIRE,
    /* 0x07 */ EFFECT_SS_BUBBLE,
    /* 0x08 */ EFFECT_SS_UNSET_08,
    /* 0x09 */ EFFECT_SS_G_RIPPLE,
    /* 0x0A */ EFFECT_SS_G_SPLASH,
    /* 0x0B */ EFFECT_SS_UNSET_0B,
    /* 0x0C */ EFFECT_SS_G_FIRE,
    /* 0x0D */ EFFECT_SS_LIGHTNING,
    /* 0x0E */ EFFECT_SS_DT_BUBBLE,
    /* 0x0F */ EFFECT_SS_HAHEN,
    /* 0x10 */ EFFECT_SS_STICK,
    /* 0x11 */ EFFECT_SS_SIBUKI,
    /* 0x12 */ EFFECT_SS_UNSET_12,
    /* 0x13 */ EFFECT_SS_UNSET_13,
    /* 0x14 */ EFFECT_SS_STONE1,
    /* 0x15 */ EFFECT_SS_HITMARK,
    /* 0x16 */ EFFECT_SS_FHG_FLASH,
    /* 0x17 */ EFFECT_SS_K_FIRE,
    /* 0x18 */ EFFECT_SS_SOLDER_SRCH_BALL,
    /* 0x19 */ EFFECT_SS_KAKERA,
    /* 0x1A */ EFFECT_SS_ICE_PIECE,
    /* 0x1B */ EFFECT_SS_EN_ICE,
    /* 0x1C */ EFFECT_SS_FIRE_TAIL,
    /* 0x1D */ EFFECT_SS_EN_FIRE,
    /* 0x1E */ EFFECT_SS_EXTRA,
    /* 0x1F */ EFFECT_SS_UNSET_1F,
    /* 0x20 */ EFFECT_SS_DEAD_DB,
    /* 0x21 */ EFFECT_SS_DEAD_DD,
    /* 0x22 */ EFFECT_SS_DEAD_DS,
    /* 0x23 */ EFFECT_SS_UNSET_23,
    /* 0x24 */ EFFECT_SS_ICE_SMOKE,
    /* 0x25 */ EFFECT_EN_ICE_BLOCK,
    /* 0x26 */ EFFECT_SS_SBN,
    /* 0x27 */ EFFECT_SS_MAX
} EffectSsType;

typedef enum FhgFlashType {
    /* 0 */ FHGFLASH_LIGHTBALL,
    /* 1 */ FHGFLASH_SHOCK
} FhgFlashType;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ u8 type;
    /* 0x0D */ u8 customColor;
    /* 0x0E */ s16 scale;
    /* 0x10 */ Color_RGBA8 primColor;
    /* 0x14 */ Color_RGBA8 envColor;
} EffectSsGSplashInitParams; // size = 0x18

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s16 radius;
    /* 0x0E */ s16 radiusMax;
    /* 0x10 */ s16 life;
} EffectSsGRippleInitParams; // size = 0x14

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scaleStep;
    /* 0x28 */ s16 alpha;
    /* 0x2A */ s16 alphaStep;
    /* 0x2C */ s16 fadeDelay;
    /* 0x30 */ s32 life;
} EffectSsDFireInitParams; // size = 0x34

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ Color_RGBA8 primColor;
    /* 0x28 */ Color_RGBA8 envColor;
    /* 0x2C */ s16 scale;
    /* 0x2E */ s16 scaleStep;
    /* 0x30 */ s16 life;
    /* 0x32 */ u16 drawFlags;
    /* 0x34 */ u8 updateMode;
} EffectSsDustInitParams; // size = 0x38

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ Color_RGBA8 primColor;
    /* 0x28 */ Color_RGBA8 envColor;
    /* 0x2C */ s16 scale;
    /* 0x2E */ s16 scaleStep;
    /* 0x30 */ s16 scaleStepDecay;
    /* 0x32 */ s16 life;
} EffectSsBlastInitParams; // size = 0x34

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ u8 params;
    /* 0x28 */ struct Actor* actor;
    /* 0x2C */ u8 type;
} EffectSsFhgFlashInitParams; // size = 0x30

typedef enum EffectSsEnIceType {
    /* 0 */ ENICE_TYPE_FLYING,
    /* 1 */ ENICE_TYPE_NORMAL
} EffectSsEnIceType;

typedef struct EffectSsEnIceInitParams {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ f32 scale;
    /* 0x14 */ Vec3f velocity;
    /* 0x20 */ Vec3f accel;
    /* 0x2C */ Color_RGBA8 primColor;
    /* 0x30 */ Color_RGBA8 envColor;
    /* 0x34 */ s32 life;
    /* 0x38 */ s16 type;
} EffectSsEnIceInitParams; // size = 0x3C

// The trail effect; mm's EffectBlure, with MM3D's sizes (sEffectInfoTable) and the fields its functions read.
typedef struct EffectBlureElement {
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 timer;
    /* 0x08 */ Vec3f p1;
    /* 0x14 */ Vec3f p2;
    /* 0x20 */ s16 unk_20;
    /* 0x22 */ u16 flags;
} EffectBlureElement; // size = 0x24

typedef struct EffectBlure {
    /* 0x000 */ EffectBlureElement elements[16];
    /* 0x240 */ char unk_240[0x8];
    /* 0x248 */ u16 flags; // mm's, from EffectBlureInit2.flags
    /* 0x24A */ char unk_24A[0x6];
    /* 0x250 */ u8 p1StartColor[4];
    /* 0x254 */ u8 p2StartColor[4];
    /* 0x258 */ u8 p1EndColor[4];
    /* 0x25C */ u8 p2EndColor[4];
    /* 0x260 */ u8 numElements;
    /* 0x261 */ u8 elemDuration;
    /* 0x262 */ char unk_262[0x1];
    /* 0x263 */ u8 drawMode; // mm's, from EffectBlureInit2.drawMode
    /* 0x264 */ char unk_264[0x8];
    /* 0x26C */ class Unk79CEC0* unk_26C;
    /* 0x270 */ struct Unk63C030* unk_270;
    /* 0x274 */ char unk_274[0x12];
    /* 0x286 */ u8 unk_286; // MM3D's: the texture of D_007987D8, counted from 1
    /* 0x287 */ char unk_287[0x1];
} EffectBlure; // size = 0x288

struct Unk1F202C;

#ifdef __cplusplus
extern "C" {
#endif
// The trails' draw lists' descriptions.
extern const struct Unk79CEC0Desc D_0066B3A4;
extern const struct Unk79CEC0Desc D_0066B4BC;
extern const struct Unk79CEC0Desc D_0066B5D4;
extern const struct Unk79CEC0Desc D_0066B6EC;
extern const struct Unk79CEC0Desc D_0066B804;
extern const struct Unk79CEC0Desc D_0066B91C;
extern const struct Unk79CEC0Desc D_0066BA34;
void FUN_0050d164(struct PlayState* play, s32 type); // 0x50D164: makes D_007987D8[type - 1] at its first use
extern struct Unk1F202C* D_007987D8[26];             // 0x007987D8: FUN_004ee3e4 frees them
void FUN_004ee3e4(void);                             // 0x4EE3E4: the trails' EffectInfo.unk_18; frees D_007987D8
#ifdef __cplusplus
}
#endif

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ f32 yPosOffset;
    /* 0x10 */ f32 yPosRandScale;
    /* 0x14 */ f32 xzPosRandScale;
    /* 0x18 */ f32 scale;
} EffectSsBubbleInitParams; // size = 0x1C

typedef struct {
    /* 0x00 */ Vec3f pos;
} EffectSsGFireInitParams; // size = 0xC

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scaleMax;
    /* 0x26 */ u8 type;
} EffectSsKFireInitParams; // size = 0x28

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scoreIndex;
} EffectSsExtraInitParams; // size = 0x28

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
} EffectSsIceSmokeInitParams; // size = 0x28

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ Color_RGBA8 primColor;
    /* 0x28 */ Color_RGBA8 envColor;
    /* 0x2C */ s16 scale;
    /* 0x2E */ s16 life;
    /* 0x30 */ s16 colorProfile;
    /* 0x32 */ s16 randXZ; // randomly moves in the xz plane if true
    /* 0x34 */ u8 customColor;
} EffectSsDtBubbleInitParams; // size = 0x3C

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Color_RGBA8 primColor;
    /* 0x10 */ Color_RGBA8 envColor;
    /* 0x14 */ s16 scale;
    /* 0x16 */ s16 yaw;
    /* 0x18 */ s16 life;
    /* 0x1A */ s16 numBolts;
} EffectSsLightningInitParams; // size = 0x1C

typedef struct {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ Vec3f velocity;
    /* 0x1C */ Vec3f accel;
    /* 0x28 */ s16 scale;
} EffectEnIceBlockInitParams; // size = 0x2C

typedef struct {
    /* 0x00 */ struct Actor* actor;
    /* 0x04 */ Vec3f pos;
    /* 0x10 */ s16 scale;
    /* 0x12 */ s16 params;
    /* 0x14 */ s16 flags;
    /* 0x16 */ s16 bodyPart;
} EffectSsEnFireInitParams; // size = 0x18

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scaleStep;
    /* 0x28 */ Color_RGBA8 primColor;
    /* 0x2C */ Color_RGBA8 envColor;
    /* 0x30 */ s32 life;
} EffectSsDeadDbInitParams; // size = 0x34

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scaleStep;
    /* 0x28 */ s16 alpha;
    /* 0x2C */ s32 life;
} EffectSsDeadDsInitParams; // size = 0x30

typedef enum {
    /* 0 */ DEADDD_TYPE_0,
    /* 1 */ DEADDD_TYPE_1
} EffectSsDeadDdType;

typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scaleStep;
    /* 0x28 */ Color_RGBA8 primColor;
    /* 0x2C */ Color_RGBA8 envColor;
    /* 0x30 */ s16 alphaStep;
    /* 0x34 */ s32 life;
    /* 0x38 */ f32 randPosScale;
    /* 0x3C */ s32 randIter;
    /* 0x40 */ u8 type;
} EffectSsDeadDdInitParams; // size = 0x44

// mm's, with a byte at 0x29 that EffectSsBomb2_SpawnLayered clears.
typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 scale;
    /* 0x26 */ s16 scaleStep;
    /* 0x28 */ u8 drawMode;
    /* 0x29 */ u8 unk_29;
} EffectSsBomb2InitParams; // size = 0x2C

// mm's EffectSsKirakiraInitParams. EffectSsKirakira_SpawnDispersed fills every field.
typedef struct {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ Color_RGBA8 primColor;
    /* 0x28 */ Color_RGBA8 envColor;
    /* 0x2C */ s16 alphaStep;
    /* 0x2E */ s16 scale;
    /* 0x30 */ s32 life;
    /* 0x34 */ s16 rotSpeed;
    /* 0x36 */ s16 yaw;
    /* 0x38 */ u8 updateMode;
} EffectSsKirakiraInitParams; // size = 0x3C

// mm's, with a halfword at 0x6 that EffectSsHitmark_Spawn sets to 1 after the position.
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ s16 scale;
    /* 0x06 */ s16 unk_06;
    /* 0x08 */ Vec3f pos;
} EffectSsHitmarkInitParams; // size = 0x14

#ifdef __cplusplus
extern "C" {
#endif

// The spawners (z_effect_soft_sprite_old_init.cpp), as far as other files call them.
void EffectSsBlast_SpawnWhiteCustomScale(struct PlayState* play, Vec3f* pos, Vec3f* velocity, Vec3f* accel, s16 scale,
                                         s16 scaleStep, s16 life);                                   // 0x451B10
void EffectSsGRipple_Spawn(struct PlayState* play, Vec3f* pos, s16 radius, s16 radiusMax, s16 life); // 0x1F4CB4
void EffectSsEnIce_Spawn(struct PlayState* play, Vec3f* pos, f32 scale, Vec3f* velocity, Vec3f* accel,
                         Color_RGBA8* primColor, Color_RGBA8* envColor, s32 life); // 0x49A5B4

// 0x3F33F4
u32 EffectSsDFire_Init(struct PlayState* play, u32 index, EffectSs* self, void* initParamsx);
// 0x4C9D48: EffectSsDFire's draw
void FUN_004c9d48(struct PlayState* play, u32 index, EffectSs* self);
// 0x4C9EF0
void EffectSsDFire_Update(struct PlayState* play, u32 index, EffectSs* self);

#ifdef __cplusplus
}
#endif

#endif
