/* armcc 5.04 b82 matched TU. */
/* FUN_002c0c84 (0x2C0C84): sets the actor up, once its switch is set. Written from the game's code. */
#include "global.h"

typedef struct Unk2C0C84 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x1E];
    /* 0x216 */ u8 alpha;
} Unk2C0C84;

extern "C" {

bool FUN_002c0c84(Unk2C0C84* self, PlayState* play) {
    Actor_SetScale(&self->actor, 0.1f);
    if ((((u32)self->actor.params >> 9) & 0x7F) != 0x7F && !Flags_GetSwitch(play, (self->actor.params >> 9) & 0x7F)) {
        return false;
    }
    FUN_0036da10(play);
    self->alpha = gCommonData.save.isNight != 0 ? 0 : 255;
    return true;
}
}
