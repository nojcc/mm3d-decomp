/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Test3/z_en_test3.c.
 * EnTest3_Init, with EnTest3_SetMainAction inlined. `this` is `self`. MM3D's: whether Kafei exists is kept in the
 * PlayState; the player's setup is given a skeleton, and no mask is loaded; two of the trails' initial values hold the
 * PlayState; only Tatl is taken from Link; the limb callback is built in place at +0x120C8; and a new model's
 * material is made last (z_en_test3.cpp(1126)). */
#include <new>
#include "z3Dplayer.h"
#include "z3Dplay.h"
#include "game/actors/En_Test3/z_en_test3.h"
#include "grezzo/class_0063a7d4.h"
#include "source_locations.h"
#include "unk_17f1f4.h"
#include "z3Dsave.h"

extern "C" {

#ifdef NON_MATCHING
// About 114 words off.
static s32 EnTest3_SetMainAction(EnTest3* self, EnTest3ActionFunc actionFunc) {
    if (actionFunc == self->mainActionFunc) {
        return false;
    } else {
        self->mainActionFunc = actionFunc;
        self->bellTimer = 0;
        self->scheduleResult = KAFEI_SCH_NONE;
        return true;
    }
}

void EnTest3_Init(Actor* thisx, PlayState* play) {
    EnTest3* self = (EnTest3*)thisx;
    Camera* subCam;

    D_00685994.play = play;
    self->player.unk_12AA1 = 29;

    if (play->kafeiExists) {
        Actor_Kill(&self->player.actor);
        return;
    }
    play->kafeiExists = true;

    self->player.actor.room = -1;
    self->player.unk_11DCE = CS_ID_NONE;
    self->player.transformation = PLAYER_FORM_HUMAN;
    self->player.unk_12051 = 5;
    self->player.ageProperties = &D_00685854;
    self->player.heldItemAction = PLAYER_IA_NONE;
    self->player.heldItemId = 0;

    Player_SetModelGroup(&self->player, PLAYER_MODELGROUP_DEFAULT);
    FUN_0048e800(&self->player.actor, play);
    self->player.unk_120B0 = (ZARInfo*)FUN_0048e800(&self->player.actor, play);
    self->player.unk_120AC = ZARInfo_GetCMBByIndex(self->player.unk_120B0, 0, 1);
    self->player.unk_120B4 = FUN_001e8010(0x285, play);
    play->playerInit(&self->player, play, self->player.unk_120AC);

    Effect_Add(play, &self->player.meleeWeaponEffectIndex[0], EFFECT_BLURE2, 0, 0, &D_00685994);
    Effect_Add(play, &self->player.meleeWeaponEffectIndex[1], EFFECT_BLURE2, 0, 0, &D_00685994);
    Effect_Add(play, &self->player.meleeWeaponEffectIndex[2], EFFECT_TIRE_MARK, 0, 0, D_00685604);

    play->func_18780(&self->player, play, -6.0f);
    self->link = GET_PLAYER(play);
    self->player.actor.unk_020[0] |= 8;
    self->player.tatlActor = self->link->tatlActor;

    if ((CURRENT_DAY != 3) || CHECK_WEEKEVENTREG(WEEKEVENTREG_RECOVERED_STOLEN_BOMB_BAG) ||
        !CHECK_WEEKEVENTREG(WEEKEVENTREG_KAFEI_ENTRUSTED_LINK)) {
        self->player.currentMask = PLAYER_MASK_KEATON;
    }
    self->player.prevMask = self->player.currentMask;

    if (play->sceneNum == SCENE_SECOM) {
        self->subCamId = Play_CreateSubCamera(play);
        subCam = Play_GetCamera(play, self->subCamId);
        FUN_0015b6d0(subCam, &self->player.actor);
        Camera_SetStateFlag(subCam, 0x41);
        Play_ChangeCameraStatus(play, self->subCamId, CAM_STATUS_WAIT);
    }

    self->player.actor.colChkInfo.cylRadius = 20;
    self->player.actor.colChkInfo.cylHeight = 60;
    self->player.actor.colChkInfo.health = 255;

    if (((self->player.actor.params >> 5) & 0xF) == 0) {
        EnTest3_SetMainAction(self, EnTest3_Action_Unused);
    } else {
        EnTest3_SetMainAction(self, EnTest3_Action_FollowSchedule);
    }

    self->player.unk_120BC.x = 0.0f;
    self->player.unk_120BC.y = 0.0f;
    self->player.unk_120BC.z = 0.0f;
    new (self->player.unk_120C8) Unk63A7B8();
    self->player.unk_12554 = FUN_00203a30(&self->player.actor, play, 1, 0x3F, 1);
    self->player.unk_129DC = new (FUN_001df978(D_0072F7F0, sizeof(Unk1D7194), LOC_z_en_test3_cpp_1126)) Unk1D7194();
    self->player.unk_129DC->unk_000 = FUN_001da234();
    self->player.currentBoots = 1;
}
#endif
}
