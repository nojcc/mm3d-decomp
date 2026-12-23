/* armcc 5.04 b82 matched TU. */
/* FUN_002eac6c (0x2EAC6C): ObjTree_Sway: sways less and less, and stops after 120 frames. Written from the game's code.
 */
#include "global.h"

struct Unk2EAC6C;
typedef void (*Unk2EAC6CActionFunc)(struct Unk2EAC6C* self, PlayState* play);

typedef struct Unk2EAC6C {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x6C];
    /* 0x264 */ Unk2EAC6CActionFunc actionFunc;
    /* 0x268 */ f32 swayAmplitude;
    /* 0x26C */ s16 swayAngle;
    /* 0x26E */ s16 swayVelocity;
    /* 0x270 */ s16 timer;
} Unk2EAC6C;

extern "C" {

void FUN_002eac6c(Unk2EAC6C* self, PlayState* play) {
    if (self->timer > 120) {
        self->actionFunc = (Unk2EAC6CActionFunc)FUN_002b9dd8;
        return;
    }
    Math_SmoothStepToF(&self->swayAmplitude, 0.0f, 0.1f, 91.0f, 18.0f);
    self->swayVelocity += 0xB6;
    self->swayAngle += self->swayVelocity;
    self->actor.shape.rot.x = Math_SinS(self->swayAngle) * self->swayAmplitude;
    self->actor.shape.rot.z = Math_CosS(self->swayAngle) * self->swayAmplitude;
    self->timer++;
}
}
