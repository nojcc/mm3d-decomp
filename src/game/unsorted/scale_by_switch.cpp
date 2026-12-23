/* armcc 5.04 b82 matched TU. */
/* FUN_004463e0 (0x4463E0): scales up while its switch is set, and down again. Written from the game's code. */
#include "global.h"

typedef struct Unk4463E0 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1D];
    /* 0x215 */ u8 switchFlag;
} Unk4463E0;

extern "C" {

void FUN_004463e0(Unk4463E0* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.scale.x, Flags_GetSwitch(play, self->switchFlag) ? 1.0f : 0.1f, 0.2f, 0.3f, 0.06f);
}
}
