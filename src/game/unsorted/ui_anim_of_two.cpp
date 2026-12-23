/* armcc 5.04 b82 matched TU. */
/* FUN_005f5924 (0x5F5924): plays one of two animations, from its start or its end, unless it is playing.
 * FUN_005f5a1c (0x5F5A1C): plays one of two animations, from its start or its end, unless it is playing.
 * FUN_005f5b88 (0x5F5B88): plays one of two animations, from its start or its end, unless it is playing.
 * FUN_005f5cac (0x5F5CAC): plays one of two animations, from its start or its end, unless it is playing.
 * FUN_005f6180 (0x5F6180): plays one of two animations, from its start or its end, unless it is playing. Written
 * from the game's code. */
#include "global.h"

typedef struct Unk5F5924 {
    /* 0x000 */ char unk_000[0x1BC];
    /* 0x1BC */ UiAnimPlayer* player;
    /* 0x1C0 */ char unk_1C0[0x48];
    /* 0x208 */ UiAnim* anims[2];
} Unk5F5924;

typedef struct Unk5F5A1C {
    /* 0x000 */ char unk_000[0x1AC];
    /* 0x1AC */ UiAnimPlayer* player;
    /* 0x1B0 */ char unk_1B0[0x48];
    /* 0x1F8 */ UiAnim* anims[2];
} Unk5F5A1C;

typedef struct Unk5F5B88 {
    /* 0x000 */ char unk_000[0x1B8];
    /* 0x1B8 */ UiAnimPlayer* player;
    /* 0x1BC */ char unk_1BC[0x54];
    /* 0x210 */ UiAnim* anims[2];
} Unk5F5B88;

typedef struct Unk5F5CAC {
    /* 0x000 */ char unk_000[0x1A8];
    /* 0x1A8 */ UiAnimPlayer* player;
    /* 0x1AC */ char unk_1AC[0x44];
    /* 0x1F0 */ UiAnim* anims[2];
} Unk5F5CAC;

typedef struct Unk5F6180 {
    /* 0x000 */ char unk_000[0x1B0];
    /* 0x1B0 */ UiAnimPlayer* player;
    /* 0x1B4 */ char unk_1B4[0x4C];
    /* 0x200 */ UiAnim* anims[2];
} Unk5F6180;

extern "C" {

void FUN_005f5924(Unk5F5924* self, s32 on, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anims[on ^ 1];
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}

void FUN_005f5a1c(Unk5F5A1C* self, s32 on, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anims[on ^ 1];
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}

void FUN_005f5b88(Unk5F5B88* self, s32 on, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anims[on ^ 1];
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}

void FUN_005f5cac(Unk5F5CAC* self, s32 on, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anims[on ^ 1];
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}

void FUN_005f6180(Unk5F6180* self, s32 on, s32 atEnd) {
    UiAnimPlayer* player = self->player;
    UiAnim* anim = self->anims[on ^ 1];
    f32 frame = 0.0f;

    if (player->anim != anim) {
        if (atEnd) {
            frame = anim->frameCount;
        }
        UiAnimPlayer_Play(player, anim, 0, frame);
    } else if (atEnd && player->frame != anim->frameCount) {
        UiAnimPlayer_SetFrame(player, anim->frameCount);
    }
}
}
