/* armcc 5.04 b82 matched TU. */
/* FUN_00143764 (0x143764): whether the player of the class at vtable 0x63C328 is playing inAnim. Written from the
 * game's code. */
#include "global.h"
#include "grezzo/class_0063c328.h"
#include "z3Dlayout.h"

extern "C" {

s32 FUN_00143764(Unk63C328* self) {
    return self->player->anim == self->inAnim && self->player->playing;
}
}
