// The "Dawn of the day" screen, where mm has ovl_daytelop, as far as its setup shows it.
#ifndef MM3D_Z_DAYTELOP_H
#define MM3D_Z_DAYTELOP_H

#include "global.h"
#include "grezzo/class_0063badc.h"
#include "unk_160b9c.h"

// The screen's state, as far as its setup shows it.
typedef struct Unk15D6E4 {
    /* 0x000 */ char unk_000[0x100];
    /* 0x100 */ void* gfxCtx;
    /* 0x104 */ void (*main)(void);
    /* 0x108 */ void (*destroy)(void);
    /* 0x10C */ char unk_10C[0x30];
    /* 0x13C */ u8 unk_13C;
    /* 0x13D */ char unk_13D[0xB];
    /* 0x148 */ Unk63BADC* dayTexture;
    /* 0x14C */ Unk63BADC* hoursTexture;
    /* 0x150 */ char view[0x210];
    /* 0x360 */ Unk160B9CDst unk_360;
    /* 0x374 */ char unk_374[0x10];
    /* 0x384 */ s16 transitionCountdown;
    /* 0x386 */ s16 alpha;
} Unk15D6E4;

extern "C" {
extern const char* const D_00668880[];       // rom:/menu/daytelop/%s/daytelop_{first,scound,last,new}.ctxb
extern const char* const D_00668890[];       // rom:/menu/daytelop/%s/daytelop_{72,48,24}.ctxb
void FUN_001393e0(void* view, void* gfxCtx); // 0x1393E0: mm's View_Init
void FUN_00138a78(void);                     // 0x138A78: the screen's main
void FUN_00138d10(void);                     // 0x138D10: the screen's destroy
}

#endif
