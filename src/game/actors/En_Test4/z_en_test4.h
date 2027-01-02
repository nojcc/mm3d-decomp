// The Three-Day clock events. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Test4/z_en_test4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TEST4_H
#define MM3D_Z_EN_TEST4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define THREEDAY_DAYTIME_NIGHT 0
#define THREEDAY_DAYTIME_DAY 1
#define THREEDAY_WEATHER_CLEAR 0
#define THREEDAY_WEATHER_RAIN 1
#define THREEDAY_GET_SKYBOX_NUM_STARS(thisx) (((thisx)->params >> 10) * 100)
#define SCENESEQ_MORNING 0xFE
#define CLOCK_TIME_MINUTE (CLOCK_TIME(0, 1))

extern u8 DAT_00688650;  // 0x00688650, mm's gSceneSeqState
extern u16 DAT_00688666; // 0x00688666, mm's gSkyboxNumStars

void FUN_0017e958(PlayState* play, s32 textId);                     // 0x17E958
void FUN_00545b98(PlayState* play, s32 day);                        // 0x545B98
void FUN_0014db80(PlayState* play);                                 // 0x14DB80
void FUN_00190560(PlayState* play);                                 // 0x190560
void FUN_0058aff8(struct EnTest4* self, PlayState* play);           // 0x58AFF8
void EnTest4_HandleCutscene(struct EnTest4* self, PlayState* play); // 0x385898

typedef struct EnTest4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s8 daytimeIndex; // See `ThreeDayDaytime`
    /* 0x1F9 */ u8 transitionCsTimer;
    /* 0x1FA */ u16 prevTime;
    /* 0x1FC */ u16 nextBellTime; // Next time the bell will sound
    /* 0x1FE */ u16 prevBellTime;
    /* 0x200 */ u8 weather;
    /* 0x201 */ char unk_201[0x3];
    /* 0x204 */ void (*actionFunc)(struct EnTest4* self, PlayState* play);
    /* 0x208 */ s32 unk_208;
} EnTest4;

#ifdef __cplusplus
}
#endif

#endif
