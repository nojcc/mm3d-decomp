/* armcc 5.04 b82 matched TU. */
/* Player_ResetLook (0x2116B8): turns the player's look back to where they face. Written from the game's code. */
#include "global.h"
#include "z3Dinput.h"

typedef struct Unk2116B8 {
    /* 0x00000 */ Actor actor;
    /* 0x001F8 */ char unk_001F8[0x123C0];
    /* 0x125B8 */ Vec3s look;
    /* 0x125BE */ char unk_125BE[0x42E];
    /* 0x129EC */ u8 unk_129EC;
} Unk2116B8;

extern "C" {

void Player_ResetLook(Unk2116B8* self, s32 a, s32 axes) {
    Motion_Reset(Motion_Get());
    if (axes != 0) {
        if (axes & 1) {
            self->look.x = self->actor.focus.rot.x;
        }
        if (axes & 2) {
            self->look.y = self->actor.focus.rot.y;
        }
        if (axes & 4) {
            self->look.z = self->actor.focus.rot.z;
        }
    } else {
        self->look = self->actor.focus.rot;
    }
    if (a != 0) {
        self->unk_129EC = 7;
    }
}
}
