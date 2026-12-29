/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Viewer/z_en_viewer.c.
 * EnViewer_Init and func_8089F17C. `this` is `self`. D_8089F3E0 and D_8089F3E4 live in PlayState,
 * and the light and room fields are PlayState's rather than envCtx and roomCtx. */
#include "game/actors/En_Viewer/z_en_viewer.h"

extern "C" {

#ifdef NON_MATCHING
// 4 words off, the same length. Param 0's two field extracts shift the signed params where the game shifts the
// reloaded halfword.
static void EnViewer_SetupAction(EnViewer* self, EnViewerActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void EnViewer_Init(Actor* thisx, PlayState* play) {
    EnViewer* self = (EnViewer*)thisx;

    self->unk_154 = play->D_8089F3E0;
    play->D_8089F3E0++;
    switch (ENVIEWER_GET_3(&self->actor)) {
        case ENVIEWER_PARAM_0:
            self->unk_148 = ENVIEWER_GET_8000(&self->actor) * 40.0f;
            self->unk_150 = (u8)ENVIEWER_GET_1FC(&self->actor) * 40.0f;
            EnViewer_SetupAction(self, func_8089F17C);
            break;

        case ENVIEWER_PARAM_1:
            self->unk_148 = (u16)ENVIEWER_GET_FE00(&self->actor) * 40.0f;
            self->unk_150 = (u8)ENVIEWER_GET_1FC(&self->actor) * 40.0f;
            self->unk_14C = (u16)(self->actor.world.rot.y) * 40.0f;
            EnViewer_SetupAction(self, func_8089F218);
            break;

        case ENVIEWER_PARAM_2:
            self->unk_148 = (u16)ENVIEWER_GET_FE00(&self->actor) * 40.0f;
            self->unk_14C = (u8)ENVIEWER_GET_1FC(&self->actor) * 40.0f;
            EnViewer_SetupAction(self, func_8089F2C4);
            break;

        default:
            break;
    }
}
#endif

#ifdef NON_MATCHING
// func_8089F014 and func_8089F0A0 (z_en_viewer.h) are inlined. 10 off, the same length: playerHeightRel / unk_150
// divides with the dividend in s1, and the game has it in s0, so the compare and the vdiv are swapped. The y test is
// reversed (player.y >= actor.y); mm's direction is further off.
void func_8089F17C(EnViewer* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    f32 xzDist = fabsf(self->actor.xzDistToPlayer);

    if ((((play->roomNum == self->actor.room) && (xzDist <= self->unk_148)) &&
         (self->actor.playerHeightRel <= self->unk_150)) &&
        (player->actor.world.pos.y >= self->actor.world.pos.y)) {
        xzDist = self->actor.playerHeightRel / self->unk_150;
        func_8089F014(self, play, xzDist);
    } else {
        func_8089F0A0(self, play);
    }
}
#endif
}
