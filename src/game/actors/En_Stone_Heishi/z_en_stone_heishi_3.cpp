/* armcc 5.04 b82 matched TU. */
/* FUN_0030c418 (0x30C418): goes back to its first action, with the animation and text for what the player has done.
 * Written from the game's code. */
#include "global.h"
#include "game/actors/En_Stone_Heishi/z_en_stone_heishi.h"

extern "C" {

void FUN_0030c418(EnStoneheishi* self) {
    self->textIdIndex = 0;
    if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(41, 0x40))) {
        EnStoneheishi_ChangeAnim(self, 7);
        self->textIdIndex = 11;
        self->actor.flags &= ~0x80;
    } else {
        EnStoneheishi_ChangeAnim(self, 3);
        if (CHECK_WEEKEVENTREG(PACK_WEEKEVENTREG_FLAG(41, 0x80))) {
            self->textIdIndex = 2;
        }
        self->actor.flags |= 0x80;
    }
    self->actor.textId = D_00683D94[self->textIdIndex];
    self->action = 0;
    self->actionFunc = FUN_0057200c;
    self->unk_9A6 = 0;
}
}
