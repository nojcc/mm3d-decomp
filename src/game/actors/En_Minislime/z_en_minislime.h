// The Gekko's small slimes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Minislime/z_en_minislime.h, as far as the functions in this directory read it; its fields
// at MM3D's offsets (Actor is 0x1F8 bytes).
#ifndef MM3D_Z_EN_MINISLIME_H
#define MM3D_Z_EN_MINISLIME_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMinislime;

typedef void (*EnMinislimeActionFunc)(struct EnMinislime*, PlayState*);

// From zeldaret/mm's z_en_bigslime.h: the Gekko room's top.
#define GBT_ROOM_5_CENTER_Y -390.0f
#define GBT_ROOM_5_MAX_Y (GBT_ROOM_5_CENTER_Y + 300.0f)
#define GBT_ROOM_5_MIN_Y (GBT_ROOM_5_CENTER_Y - 300.0f)

typedef enum {
    /* 0x0 */ MINISLIME_DISAPPEAR, // Either Bigslime is active or Gekko is defeated
    /* 0x1 */ MINISLIME_INIT_FALL, // Initial fall when Gekko first calls
    /* 0x2 */ MINISLIME_BREAK_BIGSLIME,
    /* 0x3 */ MINISLIME_IDLE,
    /* 0x4 */ MINISLIME_FORM_BIGSLIME,
    /* 0x5 */ MINISLIME_SETUP_DISAPPEAR,
    /* 0x6 */ MINISLIME_UNUSED,
    /* 0x7 */ MINISLIME_DEFEAT_IDLE,
    /* 0x8 */ MINISLIME_DEFEAT_MELT,
    /* 0x9 */ MINISLIME_DESPAWN,
    /* 0xA */ MINISLIME_SETUP_GEKKO_THROW,
    /* 0xB */ MINISLIME_GEKKO_THROW
} MinislimeState;

// EnBigslime, as far as EnMinislime_AddIceShardEffect reads it; from zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Bigslime/z_en_bigslime.h, at MM3D's offsets.
#define BIGSLIME_NUM_VTX 162

typedef struct EnBigslimeIceShardEffect {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ s16 isEnabled;
    /* 0x1A */ Vec3s rot;
    /* 0x20 */ f32 scale;
} EnBigslimeIceShardEffect; // size = 0x24

typedef struct EnBigslime {
    /* 0x0000 */ char unk_0000[0x1348];
    /* 0x1348 */ EnBigslimeIceShardEffect iceShardEffect[BIGSLIME_NUM_VTX + 150];
} EnBigslime;

typedef struct EnMinislime {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnMinislimeActionFunc actionFunc;
    /* 0x1FC */ u8 frozenAlpha;
    /* 0x1FD */ u8 id; // 0-14, each of the 15 minislimes gets a unique number
    /* 0x1FE */ union {
        s16 bounceTimer;
        s16 frozenTimer;
        s16 growShrinkTimer;
        s16 idleTimer;
        s16 knockbackTimer;
        s16 meltTimer;
        s16 throwTimer;
    };
    /* 0x200 */ s16 attackTimer;
    /* 0x202 */ char unk_202[0x2];
    /* 0x204 */ f32 frozenScale;
    /* 0x208 */ Vec3f shakeRefPos;
    /* 0x214 */ ColliderCylinder collider;
} EnMinislime;

void EnMinislime_GekkoThrow(EnMinislime* self, PlayState* play);  // 0x274670
void EnMinislime_MoveToGekko(EnMinislime* self, PlayState* play); // 0x3BB2F4
void EnMinislime_SetupFall(EnMinislime* self, PlayState* play);   // 0x2FAE28

#ifdef __cplusplus
}
#endif

#endif
