/* armcc 5.04 b82 matched TU. */
/* FUN_0051ba08 (0x51BA08): while its bit 12 at +0xE14 is set, goes to func_80967148 and sets its byte at +0x1D7 to 3
 * when its actor at +0x570 is an actor 0x144 with the bit 0, or its byte at +0xBD is 2. Written from the game's code.
 */
#include "game/actors/En_Weather_Tag/z_en_weather_tag.h"

typedef struct Unk51BA08 {
    /* 0x000 */ char unk_000[0xBD];
    /* 0x0BD */ u8 unk_0BD;
    /* 0x0BE */ char unk_0BE[0x119];
    /* 0x1D7 */ u8 unk_1D7;
    /* 0x1D8 */ char unk_1D8[0x20];
    /* 0x1F8 */ char unk_1F8[0x30C];
    /* 0x504 */ void* actionFunc;
    /* 0x508 */ char unk_508[0x68];
    /* 0x570 */ Actor* unk_570;
    /* 0x574 */ char unk_574[0x8A0];
    /* 0xE14 */ u16 unk_E14;
} Unk51BA08;

extern "C" {

void FUN_0051ba08(Unk51BA08* self) {
    Actor* other = self->unk_570;

    if (self->unk_E14 & 0x1000) {
        if ((other != NULL && other->id == 0x144 && (other->params & 1)) || self->unk_0BD == 2) {
            self->actionFunc = (void*)func_80967148;
            self->unk_1D7 = 3;
        }
    }
}
}
