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

// A player and the animations it plays.
typedef struct Unk5F5204Anims {
    /* 0x0 */ UiAnimPlayer* player;
    /* 0x4 */ void* anims[1]; // as many as the layout has
} Unk5F5204Anims;

typedef struct Unk5F5204 {
    /* 0x000 */ char unk_000[0x198];
    /* 0x198 */ Unk5F5204Anims unk_198;
} Unk5F5204;

typedef struct Unk5F7EAC {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ Unk5F5204Anims unk_224;
} Unk5F7EAC;

typedef struct Unk5F325C {
    /* 0x000 */ char unk_000[0x170];
    /* 0x170 */ Unk5F5204Anims unk_170;
} Unk5F325C;

extern "C" {

static inline void PlayAnim(Unk5F5204Anims* self, s32 index) {
    if (self->player->anim != self->anims[index]) {
        UiAnimPlayer_Play(self->player, self->anims[index], 0, 0.0f);
    }
}

void FUN_005f5204(Unk5F5204* self) {
    PlayAnim(&self->unk_198, 6);
}

void FUN_005f5290(Unk5F5204* self) {
    PlayAnim(&self->unk_198, 7);
}

void FUN_005f5620(Unk5F5204* self) {
    PlayAnim(&self->unk_198, 8);
}

void FUN_005f564c(Unk5F5204* self) {
    PlayAnim(&self->unk_198, 9);
}

void FUN_005f7eac(Unk5F7EAC* self) {
    PlayAnim(&self->unk_224, 2);
}

void FUN_005f7f38(Unk5F7EAC* self) {
    PlayAnim(&self->unk_224, 3);
}

void FUN_005f3288(Unk5F325C* self) {
    PlayAnim(&self->unk_170, 1);
}
}
