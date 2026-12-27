/* armcc 5.04 b82 matched TU. */
/* FUN_005f5204 (0x5F5204): plays the animation at +0x1B4 on the player at +0x198, unless it is that one already.
 * FUN_005f5290 (0x5F5290): plays the animation at +0x1B8 on the player at +0x198, unless it is that one already.
 * FUN_005f5620 (0x5F5620): plays the animation at +0x1BC on the player at +0x198, unless it is that one already.
 * FUN_005f564c (0x5F564C): plays the animation at +0x1C0 on the player at +0x198, unless it is that one already.
 * FUN_005f7eac (0x5F7EAC): plays the animation at +0x230 on the player at +0x224, unless it is that one already.
 * FUN_005f7f38 (0x5F7F38): plays the animation at +0x234 on the player at +0x224, unless it is that one already.
 * FUN_005f3288 (0x5F3288): plays the animation at +0x178 on the player at +0x170, unless it is that one already.
 * Written from the game's code. */
#include "global.h"
#include "unk_5f325c.h"

typedef struct Unk5F5204 {
    /* 0x000 */ char unk_000[0x198];
    /* 0x198 */ Unk5F5204Anims unk_198;
} Unk5F5204;

typedef struct Unk5F7EAC {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ Unk5F5204Anims unk_224;
} Unk5F7EAC;

extern "C" {

void FUN_005f5204(Unk5F5204* self) {
    if (self->unk_198.player->anim != self->unk_198.anims[6]) {
        UiAnimPlayer_Play(self->unk_198.player, self->unk_198.anims[6], 0, 0.0f);
    }
}

void FUN_005f5290(Unk5F5204* self) {
    if (self->unk_198.player->anim != self->unk_198.anims[7]) {
        UiAnimPlayer_Play(self->unk_198.player, self->unk_198.anims[7], 0, 0.0f);
    }
}

void FUN_005f5620(Unk5F5204* self) {
    if (self->unk_198.player->anim != self->unk_198.anims[8]) {
        UiAnimPlayer_Play(self->unk_198.player, self->unk_198.anims[8], 0, 0.0f);
    }
}

void FUN_005f564c(Unk5F5204* self) {
    if (self->unk_198.player->anim != self->unk_198.anims[9]) {
        UiAnimPlayer_Play(self->unk_198.player, self->unk_198.anims[9], 0, 0.0f);
    }
}

void FUN_005f7eac(Unk5F7EAC* self) {
    if (self->unk_224.player->anim != self->unk_224.anims[2]) {
        UiAnimPlayer_Play(self->unk_224.player, self->unk_224.anims[2], 0, 0.0f);
    }
}

void FUN_005f7f38(Unk5F7EAC* self) {
    if (self->unk_224.player->anim != self->unk_224.anims[3]) {
        UiAnimPlayer_Play(self->unk_224.player, self->unk_224.anims[3], 0, 0.0f);
    }
}

void FUN_005f3288(Unk5F325C* self) {
    if (self->unk_170.player->anim != self->unk_170.anims[1]) {
        UiAnimPlayer_Play(self->unk_170.player, self->unk_170.anims[1], 0, 0.0f);
    }
}
}
