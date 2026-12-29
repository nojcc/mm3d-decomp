/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Warpstone/z_obj_warpstone.c.
 * FUN_004bfbfc, mm's ObjWarpstone_Update. `this` is `self`. MM3D's: unk_267 is a state (0x4BFC10): the statue saves for
 * the entrance that bits 4 to 8 of params choose, waits for the write and says so (0x4BFCB8 to 0x4BFD94, 0x4BFE30), and
 * wakes up after the text is closed when it was not awake, if bit 9 is clear. FUN_002130a4 stands where mm calls
 * CollisionCheck_SetOC (0x4BFEE8).
 * Bit 0x10 of unk_12CB is set with the entrance (0x4BFD34), and FUN_0030e7b8 becomes the action (0x4BFDC0). */
#include "game/actors/Obj_Warpstone/z_obj_warpstone.h"

extern "C" {

#ifdef NON_MATCHING
// About 28 words off: two registers, and the order in which the table is copied and its index worked out (0x4BFD3C).
void FUN_004bfbfc(Actor* thisx, PlayState* play) {
    ObjWarpstone* self = (ObjWarpstone*)thisx;

    switch (self->unk_267) {
        case 0:
            if (self->isTalking) {
                if (Actor_TextboxIsClosing(&self->dyna.actor, play)) {
                    self->isTalking = false;
                } else if ((Message_GetState(&play->msgCtx) == TEXT_STATE_CHOICE) && Message_ShouldAdvance(play)) {
                    if (Message_GetChoiceIndex() == 0) {
                        Audio_PlaySfx_MessageDecide();
                        gCommonData.save.unk_12CB |= 0x10;
                        u16 entrances[] = {
                            0xD8B0, 0x84B0, 0x84C0, 0x0CB0, 0x0CC0, 0x8650, 0x3030, 0x50B0, 0x9450, 0x8A50,
                            0xB240, 0x3C10, 0x3E70, 0x68E0, 0x6AA0, 0x7070, 0x22F0, 0x8C20, 0xA030, 0x8060,
                            0x2100, 0x9020, 0x3470, 0xAA40, 0x2A20, 0x2610, 0xC810, 0x9A90, 0xAE90, 0x68F0,
                        };

                        Play_SaveAtStatue(play, entrances[OBJ_WARPSTONE_GET_1F0(&self->dyna.actor)]);
                        SaveFile_StartWrite(&play->saveWriter);
                        Message_ContinueTextbox(play, 0xE9A);
                        self->isTalking = false;
                        self->unk_267 = 1;
                    } else if (!OBJ_WARPSTONE_GET_200(&self->dyna.actor) &&
                               !GET_OWL_STATUE_ACTIVATED(OBJ_WARPSTONE_GET_OWL_WARP_ID(&self->dyna.actor))) {
                        Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, 7);
                        Message_StartTextbox(play, 0xC00, &self->dyna.actor);
                        self->isTalking = false;
                        self->unk_267 = 3;
                    } else {
                        Message_CloseTextbox(play);
                    }
                }
            } else if (Actor_TalkOfferAccepted(&self->dyna.actor, &play->state)) {
                if (!OBJ_WARPSTONE_GET_200(&self->dyna.actor) &&
                    !GET_OWL_STATUE_ACTIVATED(OBJ_WARPSTONE_GET_OWL_WARP_ID(&self->dyna.actor))) {
                    self->actionFunc = FUN_0030e7b8;
                } else {
                    self->isTalking = true;
                }
            } else if (!self->actionFunc(self, play)) {
                Actor_OfferTalkNearColChkInfoCylinder(&self->dyna.actor, play);
            }
            break;

        case 1:
            if (SaveFile_UpdateWrite(&play->saveWriter)) {
                Message_ContinueTextbox(play, 0xE9B);
                self->unk_267 = 2;
            }
            break;

        case 2:
            if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
                if (!OBJ_WARPSTONE_GET_200(&self->dyna.actor) &&
                    !GET_OWL_STATUE_ACTIVATED(OBJ_WARPSTONE_GET_OWL_WARP_ID(&self->dyna.actor))) {
                    Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, 7);
                    Message_StartTextbox(play, 0xC00, &self->dyna.actor);
                    self->unk_267 = 3;
                } else {
                    self->unk_267 = 0;
                }
            }
            break;

        case 3:
            if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
                Player_SetCsActionWithHaltedActors(play, &self->dyna.actor, 6);
                self->unk_267 = 0;
            }
            break;
    }

    FUN_0020f690(play, &self->collider.base);
    Collider_UpdateCylinder(&self->dyna.actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
}
#endif
}
