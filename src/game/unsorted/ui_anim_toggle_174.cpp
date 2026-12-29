/* FUN_005f31d4 (0x5F31D4): sets the UI animation player at +0x174 of a file-select element (the class has no
 * header; FileSelectScreen holds them from +0xB0) to the animation at +0x178, or to none when the flag is set.
 * Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5F31D4 {
    /* 0x000 */ char unk_000[0x174];
    /* 0x174 */ UiAnimPlayer* animPlayer;
    /* 0x178 */ UiAnim* anim;
} Unk5F31D4;

extern "C" void FUN_005f31d4(Unk5F31D4* self, s32 off) {
    UiAnimPlayer_SetAnim(self->animPlayer, off ? NULL : self->anim);
}
