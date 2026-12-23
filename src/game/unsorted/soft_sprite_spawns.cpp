/* armcc 5.04 b82 matched TU. */
/* FUN_0023af14 (0x23AF14): spawns the soft sprite EFFECT_SS_STICK at a position. FUN_003f3708 (0x3F3708): spawns the
 * soft sprite EFFECT_SS_STONE1 at a position. Written from the game's code. */
#include "global.h"

typedef struct Unk23AF14Init {
    /* 0x0 */ Vec3f pos;
    /* 0xC */ s16 unk_C;
} Unk23AF14Init;

typedef struct Unk3F3708Init {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ s32 unk_C;
    /* 0x10 */ s32 unk_10;
} Unk3F3708Init;

extern "C" {

static inline void Vec3f_Set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

void FUN_0023af14(PlayState* play, Vec3f* pos, s16 arg2) {
    Unk23AF14Init init;

    Vec3f_Set(&init.pos, pos->x, pos->y, pos->z);
    init.unk_C = arg2;
    EffectSs_Spawn(play, EFFECT_SS_STICK, 128, &init);
}

void FUN_003f3708(PlayState* play, Vec3f* pos, s32 arg2, s32 arg3) {
    Unk3F3708Init init;

    Vec3f_Set(&init.pos, pos->x, pos->y, pos->z);
    init.unk_C = arg2;
    init.unk_10 = arg3;
    EffectSs_Spawn(play, EFFECT_SS_STONE1, 128, &init);
}
}
