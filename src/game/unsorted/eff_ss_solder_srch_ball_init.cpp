/* armcc 5.04 b82 matched TU. */
/* FUN_004f947c (0x4F947C): mm's EffectSsSolderSrchBall_Init: sets the effect up from its parameters, for ten frames.
 * CopyF32 copies a float where the game copies it through a core register. Written from the game's code. */
#include "global.h"

#define rFlags regs[0]
#define rUnused regs[1]

typedef struct EffectSsSolderSrchBallInitParams {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ Vec3f accel;
    /* 0x24 */ s16 unused;
    /* 0x28 */ s16* playerDetected;
    /* 0x2C */ s16 flags;
} EffectSsSolderSrchBallInitParams;

extern "C" {

static inline void Vec3f_CopyWords(Vec3f* dst, const Vec3f* src) {
    CopyF32(&dst->x, &src->x);
    CopyF32(&dst->y, &src->y);
    CopyF32(&dst->z, &src->z);
}

u32 FUN_004f947c(PlayState* play, u32 index, EffectSs* self, void* initParamsx) {
    EffectSsSolderSrchBallInitParams* initParams = (EffectSsSolderSrchBallInitParams*)initParamsx;

    Vec3f_CopyWords(&self->pos, &initParams->pos);
    Vec3f_CopyWords(&self->velocity, &initParams->velocity);
    Vec3f_CopyWords(&self->accel, &initParams->accel);
    self->update = EffectSsSolderSrchBall_Update;
    if (!(initParams->flags & 1)) {
        self->draw = (EffectSsDrawFunc)FUN_00500e44;
    }
    self->life = 10;
    self->rUnused = initParams->unused;
    self->rFlags = initParams->flags;
    self->actor = (Actor*)initParams->playerDetected;
    return 1;
}
}
