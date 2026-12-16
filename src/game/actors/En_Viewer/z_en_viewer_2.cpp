/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Viewer/z_en_viewer.c.
 * Its own unit: func_8089F014 and func_8089F0A0 are inlined here, and z_en_viewer.cpp already inlines
 * them into func_8089F17C. `this` is `self`. The light, room and viewer-count fields are on PlayState.
 * The count increment is written in the condition; mm's separate increment is 17 off. */
#include "game/actors/En_Viewer/z_en_viewer.h"

extern "C" {

#define LIGHT_SETTING_OVERRIDE_NONE 0xFF
#define LIGHT_BLEND_OVERRIDE_NONE 0
#define LIGHT_BLEND_OVERRIDE_FULL_CONTROL 2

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

#ifdef NON_MATCHING
// 4 off, the same length. fabsf(unk_148) is in s2 and sp20.x in s1; the game has those the other way, so the
// branch is bcs where the game has ble. Reversing the comparison compiles to the same four words.
void func_8089F2C4(EnViewer* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f sp20;
    f32 temp;

    Actor_WorldToActorCoords(&self->actor, &sp20, &player->actor.world.pos);

    if (self->unk_14C == 0.0f) {
        self->unk_14C = 0.1f;
    }

    if ((play->roomNum == self->actor.room) && (sp20.x < fabsf(self->unk_148))) {
        temp = sp20.z / self->unk_14C;
        func_8089F014(self, play, temp);
    } else {
        func_8089F0A0(self, play);
    }
}
#endif
}
