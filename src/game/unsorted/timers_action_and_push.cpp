/* armcc 5.04 b82 matched TU. */
/* FUN_0038a66c (0x38A66C): counts its timers down, runs its action and slides by its push. Written from the game's
 * code. */
#include "global.h"

struct Unk38A66C;

typedef void (*Unk38A66CFunc)(Unk38A66C* self, PlayState* play);

struct Unk38A66C {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ Unk38A66CFunc actionFunc;
    /* 0x01FC */ char unk_01FC[0x4];
    /* 0x0200 */ u16 frame;
    /* 0x0202 */ char unk_0202[0x2];
    /* 0x0204 */ s16 timers[3];
    /* 0x020A */ char unk_020A[0x6];
    /* 0x0210 */ s16 unk_0210;
    /* 0x0212 */ s16 unk_0212;
    /* 0x0214 */ char unk_0214[0x5654];
    /* 0x5868 */ f32 pushX;
    /* 0x586C */ f32 pushZ;
    /* 0x5870 */ char unk_5870[0x2];
    /* 0x5872 */ s16 unk_5872;
};

static inline void CopyVec3f(Vec3f* dst, Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

extern "C" {

void FUN_0038a66c(Actor* thisx, PlayState* play) {
    Unk38A66C* self = (Unk38A66C*)thisx;
    s32 i;

    self->frame++;
    for (i = 0; i < 3; i++) {
        DECR(self->timers[i]);
    }
    DECR(self->unk_5872);
    DECR(self->unk_0210);
    DECR(self->unk_0212);
    self->actionFunc(self, play);
    CopyVec3f(&self->actor.focus.pos, &self->actor.world.pos);
    self->actor.world.pos.x += self->pushX;
    self->actor.world.pos.z += self->pushZ;
    Math_ApproachZeroF(&self->pushX, 1.0f, 1.0f);
    Math_ApproachZeroF(&self->pushZ, 1.0f, 1.0f);
}
}
