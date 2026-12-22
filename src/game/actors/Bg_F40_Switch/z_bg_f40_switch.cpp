/* armcc 5.04 b82 matched TU. */
/* FUN_0057b004 (0x57B004), mm's BgF40Switch_IdlePressed, and FUN_0058da2c (0x58DA2C), mm's
 * BgF40Switch_IdleUnpressed. From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit
 * c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Bg_F40_Switch/z_bg_f40_switch.c. As mm's but for
 * `this`, which is `self` in C++ as in zeldaret/oot3d. BgF40Switch is MM3D's, with the fields these read; its own
 * header waits for the rest of the actor. */
#include "global.h"

struct BgF40Switch;
typedef void (*BgF40SwitchActionFunc)(struct BgF40Switch*, PlayState*);

typedef struct BgF40Switch {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ char unk_20C[0xA];
    /* 0x216 */ s8 isPressed;
    /* 0x217 */ char unk_217[0x5];
    /* 0x21C */ BgF40SwitchActionFunc actionFunc;
} BgF40Switch;

extern "C" {

void BgF40Switch_Unpress(BgF40Switch* self, PlayState* play); // 0x541C94
void FUN_00382364(BgF40Switch* self, PlayState* play);        // 0x382364, mm's BgF40Switch_WaitToPress

void FUN_0057b004(BgF40Switch* self, PlayState* play) {
    if (!self->isPressed) {
        self->actionFunc = BgF40Switch_Unpress;
    }
}

void FUN_0058da2c(BgF40Switch* self, PlayState* play) {
    if (self->isPressed) {
        self->actionFunc = FUN_00382364;
    }
}
}
