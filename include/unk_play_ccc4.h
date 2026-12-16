#ifndef UNK_PLAY_CCC4_H
#define UNK_PLAY_CCC4_H

#include "z3Dlayout.h"

/* The object PlayState.unk_CCC4 points to: it shows the minigame countdown and "Perfect" layouts (0x15CFDC frees
 * both). Its type is not known; the name is a placeholder. */
typedef struct UnkPlayCCC4 {
    /* 0x000 */ char unk_000[0x1B0];
    /* 0x1B0 */ UiLayout* countdownLayout;
    /* 0x1B4 */ u16 countdownArchiveId; // 0xFFFF when not loaded
    /* 0x1B6 */ char unk_1B6[0x2];
    /* 0x1B8 */ UiLayout* perfectLayout;
    /* 0x1BC */ u16 perfectArchiveId; // likewise
} UnkPlayCCC4;

/* The names those layouts are made from. */
typedef struct UnkPlayCCC4Names {
    /* 0x00 */ u32 unk_00;
    /* 0x04 */ const char* countdownLayout;  // "Joker.Main.Play.Countdown.countdown"
    /* 0x08 */ const char* countdownArchive; // "Joker.Main.Play.Countdown.gar"
    /* 0x0C */ const char* perfectLayout;    // "Joker.Main.Play.Perfect.Perfect"
    /* 0x10 */ const char* perfectArchive;   // "Joker.Main.Play.Perfect.gar"
} UnkPlayCCC4Names;

extern "C" {
extern UnkPlayCCC4Names D_00656628;

void FUN_001687b4(UnkPlayCCC4* self);
void FUN_00168898(UnkPlayCCC4* self);
void FUN_005f2a68(UnkPlayCCC4* self);
}

#endif
