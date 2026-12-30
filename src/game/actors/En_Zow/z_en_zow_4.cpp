/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Zow/z_en_zow.c.
 * func_80BDD570 and EnZow_Init. `this` is `self`. mm's play->msgCtx.currentTextId is Message_GetCurrentTextId()
 * (0x3C0D78, 0x3C0E00).
 * EnZow_Init is the init of the profile at 0x687B28; the calls that take the whole actor take thisx. MM3D's: the
 * skeleton comes from the object's archive, with animation 3 (0x32CAF4 to 0x32CB70), where mm calls
 * SkelAnime_InitFlex; FUN_0050f550 plays animation 1 where mm calls Animation_PlayOnce (0x32CB7C); the face animations
 * are set up (0x32CB9C) and bit 3 of actor.unk_020[0] is set (0x32CBAC). shape.rot.z is cleared after the mass and
 * copied to world.rot.z before the text ID is cleared (0x32CBE0 to 0x32CBF0); mm clears it before unk_2CA and copies it
 * after the text ID. */
#include "game/actors/En_Zow/z_en_zow.h"

extern "C" {

void func_80BDD570(EnZow* self, PlayState* play) {
    func_80BDD490(self, play);

    switch (Message_GetState(&play->msgCtx)) {
        case TEXT_STATE_EVENT:
            if (Message_ShouldAdvance(play)) {
                switch (Message_GetCurrentTextId()) {
                    case 0x12E8:
                    case 0x12E9:
                    case 0x12EC:
                    case 0x12ED:
                    case 0x12EF:
                    case 0x12F1:
                    case 0x12F3:
                    case 0x12F4:
                    case 0x12F5:
                    case 0x12F6:
                    case 0x12F8:
                    case 0x12FA:
                    case 0x12FB:
                    case 0x12FD:
                    case 0x12FF:
                        Message_ContinueTextbox(play, Message_GetCurrentTextId() + 1);
                        break;

                    default:
                        Message_CloseTextbox(play);
                        break;
                }
            }
            break;

        case TEXT_STATE_CLOSING:
            self->actionFunc = func_80BDD634;
            break;
    }
}

void EnZow_Init(Actor* thisx, PlayState* play) {
    EnZow* self = (EnZow*)thisx;

    ActorShape_Init(&self->actor.shape, 0.0f, ActorShadow_DrawCircle, 20.0f);
    Actor_SetScale(thisx, 0.01f);
    self->actionFunc = func_80BDD79C;
    self->zarInfo = Actor_GetObjectZARInfo(thisx, play);
    FUN_004c3b88(self->zarInfo, play, &self->skelAnime, ZARInfo_GetCMBByIndex(self->zarInfo, 0, 1), self->actor.unk_17C,
                 3, self->jointTable, self->morphTable, ZORA_LIMB_MAX);
    FUN_0050f550(&self->skelAnime, 1);
    SkelAnime_SetFaceAnimations(&self->faceAnims, &self->skelAnime, 0, -1, -1);
    self->actor.unk_020[0] |= 8;
    self->animIndex = 1;
    Collider_InitAndSetCylinder(play, &self->collider, thisx, &sEnZowCylinderInit);
    self->unk_2CA = 0;
    self->unk_2CC = 0;
    self->unk_2CE = 0;
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->actor.shape.rot.z = 0;
    self->actor.world.rot.z = self->actor.shape.rot.z;
    self->actor.textId = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
}
}
