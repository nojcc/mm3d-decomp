/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Holl/z_en_holl.c.
 * EnHoll_RoomTransitionIdle. `this` is `self`. EnHoll_SetupAction is inlined. roomCtx.status is
 * PlayState.roomCtxStatus and bgCoverAlpha is PlayState.bgCoverAlpha.
 * EnHoll_VerticalBgCoverIdle requests the room with Room_RequestNewRoom(play, &roomNum, room, 1). */
#include "game/actors/En_Holl/z_en_holl.h"

extern "C" {

void Room_FinishRoomChange(PlayState* play, void* roomCtx);                // 0x227B54
s32 Room_RequestNewRoom(PlayState* play, s8* roomNum, s32 room, s32 arg3); // 0x1F5120

extern EnHollActionFunc sEnHollActionFuncs[]; // 0x00678FF4, mm's sActionFuncs

static void EnHoll_SetupAction(EnHoll* self) {
    self->type = EN_HOLL_GET_TYPE(&self->actor);
    self->actionFunc = sEnHollActionFuncs[self->type];
    if ((self->type == EN_HOLL_TYPE_DEFAULT) || (self->type == EN_HOLL_TYPE_SCENE_CHANGER)) {
        self->alpha = 255;
    } else {
        self->actor.draw = NULL;
    }
}

void EnHoll_RoomTransitionIdle(EnHoll* self, PlayState* play) {
    if (play->roomCtxStatus == 0) {
        Room_FinishRoomChange(play, &play->roomNum);
        if (play->bgCoverAlpha == 0) {
            self->bgCoverAlphaActive = false;
        }
        EnHoll_SetupAction(self);
    }
}

#ifdef NON_MATCHING
// 22 off, one word short (73 vs 74). &play->roomNum is one add of the pooled offset 0xC260; the game adds
// 0xC000 and then 0x260. The id shifts match.
void EnHoll_VerticalBgCoverIdle(EnHoll* self, PlayState* play) {
    f32 playerDistFromCentralPlane;

    if ((self->actor.xzDistToPlayer < EN_HOLL_RADIUS) &&
        (playerDistFromCentralPlane = fabsf(self->actor.playerHeightRel),
         playerDistFromCentralPlane < EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL)) {
        if (playerDistFromCentralPlane < EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL) {
            play->bgCoverAlpha = 255;
        } else {
            play->bgCoverAlpha = EN_HOLL_SCALE_BG_COVER_ALPHA(playerDistFromCentralPlane);
        }
        if (playerDistFromCentralPlane > EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL) {
            s32 enHollId = EN_HOLL_GET_ID(&self->actor);
            s32 playerSide = (self->actor.playerHeightRel > 0.0f) ? EN_HOLL_ABOVE : EN_HOLL_BELOW;

            self->actor.room = play->transitionActorList[enHollId].sides[playerSide].room;

            if ((self->actor.room != play->roomNum) && Room_RequestNewRoom(play, &play->roomNum, self->actor.room, 1)) {
                self->actionFunc = EnHoll_RoomTransitionIdle;
                self->bgCoverAlphaActive = true;
            }
        }
    } else if (self->bgCoverAlphaActive) {
        self->bgCoverAlphaActive = false;
        play->bgCoverAlpha = 0;
    }
}
#endif
}
