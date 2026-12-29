/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Tokeidai/z_obj_tokeidai.c.
 * ObjTokeidai_TowerOpening_FinishOpening is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/Obj_Tokeidai/z_obj_tokeidai.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: 7 a frame down to -320, and unk_C535 of the play state is cleared (0x283FA4). 37 words off: the registers of
// the actor and of the entrance (0x283E74, 0x283F18), and two branches (0x283F60, 0x283FB8).
static void ObjTokeidai_TowerOpening_EndCutscene(ObjTokeidai* self, PlayState* play) {
    if (Cutscene_IsCueInChannel(play, CS_CMD_ACTOR_CUE_132) &&
        (play->csCtx.actorCues[Cutscene_GetCueChannel(play, CS_CMD_ACTOR_CUE_132)]->id == 5)) {
        SET_WEEKEVENTREG(WEEKEVENTREG_CLOCK_TOWER_OPENED);
        if (((play->sceneNum == SCENE_CLOCKTOWER) && (gCommonData.sceneLayer == 2) && (play->csCtx.scriptIndex == 0)) ||
            ((play->sceneNum == SCENE_00KEIKOKU) && (gCommonData.sceneLayer == 2) && (play->csCtx.scriptIndex == 0))) {
            FUN_001b2574(false);
            gCommonData.save.cutsceneIndex = 0;
            gCommonData.nextCutsceneIndex = 0;
            gCommonData.respawnFlag = 2;
            play->transitionTrigger = TRANS_TRIGGER_START;
            play->nextEntrance = gCommonData.respawn[RESPAWN_MODE_RETURN].entrance;
            play->transitionType = TRANS_TYPE_FADE_BLACK;
            play->unk_C535 = 0;
            if (gCommonData.respawn[RESPAWN_MODE_RETURN].playerParams ==
                PLAYER_PARAMS(0xFF, PLAYER_START_MODE_TELESCOPE)) {
                gCommonData.nextTransitionType = TRANS_TYPE_CIRCLE;
            } else {
                gCommonData.nextTransitionType = TRANS_TYPE_FADE_BLACK;
            }
        }
        self->actionFunc = ObjTokeidai_DoNothing;
    }
}

void ObjTokeidai_TowerOpening_FinishOpening(ObjTokeidai* self, PlayState* play) {
    s32 type;

    if (self->clockFaceZTranslation > -320) {
        self->clockFaceZTranslation -= 7;
    } else {
        self->clockFaceZTranslation = -320;
        type = OBJ_TOKEIDAI_TYPE(&self->actor);
        if ((type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_CLOCK_TOWN) ||
            (type == OBJ_TOKEIDAI_TYPE_TOWER_CLOCK_TERMINA_FIELD)) {
            ObjTokeidai_TowerOpening_EndCutscene(self, play);
        } else {
            self->actionFunc = ObjTokeidai_DoNothing;
            if (self->actor.child != NULL) {
                self->actor.child->home.rot.x = 0;
            }
        }
    }
}
#endif
}
