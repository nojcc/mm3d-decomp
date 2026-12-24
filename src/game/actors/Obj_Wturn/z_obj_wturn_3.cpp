/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_Obj_Wturn/z_obj_wturn.c.
 * ObjWturn_FallingCs in its own unit: z_obj_wturn_2.cpp takes its address. sSubCamUp is built on first use
 * (a Vec3fCtor; mm's is constant data). The fall step is written (4 * 2 / 3) so it is one constant;
 * ungrouped, the frame stays in the product and it is three multiplies. Setting the transition also
 * clears unk_C535. */
#include "game/actors/Obj_Wturn/z_obj_wturn.h"

extern "C" {

void ObjWturn_FallingCs(ObjWturn* self, PlayState* play) {
    static Vec3fCtor sSubCamUp(0.0f, -1.0f, 0.0f);
    Camera* subCam = Play_GetCamera(play, self->subCamId);
    Player* player = GET_PLAYER(play);

    self->fallingFrame++;
    player->actor.world.pos.y = self->actor.world.pos.y + self->fallingFrame * (4.0f * 2.0f / 3.0f);
    Play_SetCameraAtEyeUp(play, self->subCamId, &player->actor.focus.pos, &subCam->eye, &sSubCamUp);
    if (self->fallingFrame == 1) {
        play->transitionType = TRANS_TYPE_64;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
        gCommonData.nextCutsceneIndex = 0;
        if (play->sceneNum == SCENE_F40) {
            play->nextEntrance = ENTRANCE(STONE_TOWER_INVERTED, 0);
        } else {
            play->nextEntrance = ENTRANCE(STONE_TOWER, 1);
        }
        play->transitionTrigger = TRANS_TRIGGER_START;
    }
}

// 0x3DC0D4, mm's ObjWturn_Init by the init slot of the actor's profile (0x68D080); mm's ObjWturn_SetupIdle is
// inlined.
void FUN_003dc0d4(Actor* thisx, PlayState* play) {
    ObjWturn* self = (ObjWturn*)thisx;

    self->actionFunc = ObjWturn_Idle;
}
}
