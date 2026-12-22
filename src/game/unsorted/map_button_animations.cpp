/* armcc 5.04 b82 matched TU. */
/* FUN_005b05f4 (0x5B05F4): plays the map button's leaving animation once. FUN_005b0a18 (0x5B0A18): plays the map
 * button's arriving animation once. Written from the game's code. */
#include "global.h"
#include "z3Dlayout.h"

struct Unk5B05F4 {
    /* 0x000 */ char unk_000[0x260];
    /* 0x260 */ UiLayout* layout;
    /* 0x264 */ char unk_264[0xF8];
    /* 0x35C */ UiAnimPlayer* player;
    /* 0x360 */ char unk_360;
    /* 0x361 */ u8 unk_361;
}; // size = 0x364

extern "C" {

void FUN_005b05f4(Unk5B05F4* self) {
    if (self->unk_361) {
        UiAnimPlayer_Play(self->player, UiLayout_FindAnim(self->layout, "out_btn_map_anim"), 0, 0.0f);
        self->unk_361 = false;
    }
}

void FUN_005b0a18(Unk5B05F4* self) {
    if (!self->unk_361) {
        UiAnimPlayer_Play(self->player, UiLayout_FindAnim(self->layout, "in_btn_map_anim"), 0, 0.0f);
        self->unk_361 = true;
    }
}
}
