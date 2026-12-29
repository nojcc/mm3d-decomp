// A cutscene viewpoint. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Viewer/z_en_viewer.h, as far as EnViewer_Init reads it.
#ifndef MM3D_Z_EN_VIEWER_H
#define MM3D_Z_EN_VIEWER_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENVIEWER_GET_3(thisx) ((thisx)->params & 3)
#define ENVIEWER_GET_FE00(thisx) ((thisx)->params >> 9)
#define ENVIEWER_GET_1FC(thisx) (((thisx)->params >> 2) & 0x7F)
#define ENVIEWER_GET_8000(thisx) (((thisx)->params & 0xFFFF) >> 9)
#define LIGHT_BLEND_OVERRIDE_FULL_CONTROL 2

struct EnViewer;

typedef void (*EnViewerActionFunc)(struct EnViewer*, PlayState*);

typedef struct EnViewer {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnViewerActionFunc actionFunc;
    /* 0x1FC */ f32 unk_148; // mm's names, after their offsets there
    /* 0x200 */ f32 unk_14C;
    /* 0x204 */ f32 unk_150;
    /* 0x208 */ u8 unk_154;
} EnViewer;

typedef enum EnViewerParam {
    /* 0x0 */ ENVIEWER_PARAM_0,
    /* 0x1 */ ENVIEWER_PARAM_1,
    /* 0x2 */ ENVIEWER_PARAM_2
} EnViewerParam;

void func_8089F17C(EnViewer* self, PlayState* play); // 0x2598C8
void func_8089F218(EnViewer* self, PlayState* play); // 0x284140
void func_8089F2C4(EnViewer* self, PlayState* play); // 0x287910
void EnViewer_Init(Actor* thisx, PlayState* play);   // 0x3D7780

static void func_8089F014(EnViewer* self, PlayState* play, f32 arg2) {
    if (arg2 > 1.0f) {
        arg2 = 1.0f;
    } else if (arg2 < 0.0f) {
        arg2 = 0.0f;
    }

    play->lightSettingOverride = 0;
    play->lightBlendOverride = LIGHT_BLEND_OVERRIDE_FULL_CONTROL;
    play->lightSetting = self->actor.world.rot.x;
    play->prevLightSetting = self->actor.world.rot.z;
    play->lightBlend = arg2;
}

static void func_8089F0A0(EnViewer* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((++play->D_8089F3E4 == play->D_8089F3E0) && (play->lightSettingOverride != LIGHT_SETTING_OVERRIDE_NONE)) {
        play->lightSettingOverride = LIGHT_SETTING_OVERRIDE_NONE;
        play->lightBlendOverride = LIGHT_BLEND_OVERRIDE_NONE;
        play->lightBlend = 1.0f;
        Environment_ChangeLightSetting(play,
                                       FUN_00220b3c(&play->colCtx, player->actor.floorPoly, player->actor.floorBgId));
        play->lightBlend = 1.0f;
        play->prevLightSetting = play->lightSetting;
    }
}

#ifdef __cplusplus
}
#endif

#endif
