/* FUN_005f8074 (0x5F8074): whether a layout's UI animation player (+0x224) is playing its animation at +0x234; the
 * Ocarina screen asks it of its listLayout, whose class has no header. UiAnimPlayer_IsPlaying is the inlined helper
 * of src/game/grezzo/ui_time_layout.cpp. Written from the game's code: no zeldaret counterpart. */
#include "global.h"

typedef struct Unk5F8074 {
    /* 0x000 */ char unk_000[0x224];
    /* 0x224 */ UiAnimPlayer* animPlayer;
    /* 0x228 */ char unk_228[0xC];
    /* 0x234 */ void* anim;
} Unk5F8074;

static inline bool UiAnimPlayer_IsPlaying(UiAnimPlayer* player, void* anim) {
    return player->anim == anim && player->playing;
}

extern "C" bool FUN_005f8074(Unk5F8074* self) {
    return UiAnimPlayer_IsPlaying(self->animPlayer, self->anim);
}
