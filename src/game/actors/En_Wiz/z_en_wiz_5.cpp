/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Wiz/z_en_wiz.c. EnWiz_SetupAppear, the out-of-line copy. z_en_wiz_2.cpp keeps a static
 * copy that StartIntroCutscene inlines. `this` is `self`. NA_SE_EN_WIZ_VOICE is already mm's value minus SFX_FLAG. */
#include "game/actors/En_Wiz/z_en_wiz.h"

extern "C" {

void EnWiz_SetupAppear(EnWiz* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 i;
    s16 angle;

    self->action = EN_WIZ_ACTION_APPEAR;

    if (self->timer == 0) {
        EnWiz_SelectPlatform(self, play);

        if (self->introCutsceneState != EN_WIZ_INTRO_CS_NOT_STARTED) {
            angle = Math_Vec3f_Yaw(&self->actor.world.pos, &player->actor.world.pos);
            self->actor.shape.rot.y = angle;
            self->actor.world.rot.y = angle;
            for (i = 0; i < self->platformCount; i++) {
                self->ghostRot[i].y = Math_Vec3f_Yaw(&self->ghostPos[i], &player->actor.world.pos);
            }

            EnWiz_ChangeAnim(self, EN_WIZ_ANIM_IDLE, true);
            self->shouldStartTimer = false;
            self->targetPlatformLightAlpha = 255;
            Math_Vec3f_Copy(&self->platformLightPos, &self->actor.world.pos);

            if (self->fightState == EN_WIZ_FIGHT_STATE_FIRST_PHASE) {
                Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_UNARI);
            } else {
                Actor_PlaySfx(&self->actor, NA_SE_EN_WIZ_VOICE);
            }
        }

        self->actionFunc = EnWiz_Appear;
    }
}
}
