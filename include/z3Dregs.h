// The register editor: debug values the N64 game's code reads through REG macros, which MM3D keeps.
// From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, include/regs.h. EffectSsSibuki_Update reads KREG
// with MM3D's bytes through these.
#ifndef MM3D_Z3DREGS_H
#define MM3D_Z3DREGS_H

#include "types.h"

#define REG_GROUPS 29 // REG, SREG, OREG, ...
#define REG_PAGES 6
#define REG_PER_PAGE 16
#define REG_PER_GROUP REG_PAGES* REG_PER_PAGE

typedef struct RegEditor {
    /* 0x00 */ u8 regPage;
    /* 0x01 */ u8 regGroup;
    /* 0x02 */ u8 regCur;
    /* 0x03 */ u8 dPadInputPrev;
    /* 0x04 */ u32 inputRepeatTimer;
    /* 0x08 */ char unk_08[0xC];
    /* 0x14 */ s16 data[REG_GROUPS * REG_PER_GROUP];
} RegEditor; // size = 0x15D4

extern RegEditor* gRegEditor; // 0x0066889C

#define BASE_REG(n, r) (gRegEditor->data[n * REG_PER_GROUP + r])
#define REG(r) BASE_REG(0, r)
#define SREG(r) BASE_REG(1, r)
#define MREG(r) BASE_REG(5, r)
#define IREG(r) BASE_REG(9, r)
#define KREG(r) BASE_REG(13, r)
#define sREG(r) BASE_REG(16, r)
#define AREG(r) BASE_REG(19, r)
#define BREG(r) BASE_REG(25, r)

#define XREG(r) BASE_REG(14, r)
#define R_PLAYER_FLOOR_REVERSE_INDEX XREG(94) // mm's
#define R_TIME_SPEED REG(15)
#define R_DECELERATE_RATE REG(43)
#define R_RUN_SPEED_LIMIT REG(45)
#define R_MOTION_BLUR_ALPHA SREG(90)
#define R_MOTION_BLUR_ENABLED SREG(91)
#define R_MOTION_BLUR_PRIORITY_ENABLED SREG(93) // mm's; FUN_001ef428 clears it
#define R_PLAY_FILL_SCREEN_ON MREG(64)
#define R_PLAY_FILL_SCREEN_R MREG(65)
#define R_PLAY_FILL_SCREEN_G MREG(66)
#define R_PLAY_FILL_SCREEN_B MREG(67)
#define R_PLAY_FILL_SCREEN_ALPHA MREG(68)

#endif
