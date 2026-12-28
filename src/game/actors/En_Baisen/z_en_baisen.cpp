/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baisen/z_en_baisen.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * func_80BE8AAC swaps whose turn it is to speak (odd textIdIndex for mm) when save flag unk_12AC & 0x02 is set, as
 * EnBaisen_IsOwnTurn (MM3D's, static: inlined), and then talks to text 11 (mm's 6); func_80BE8AAC is NON_MATCHING.
 * FUN_003cb38c is mm's EnBaisen_Destroy, by the destroy slot of the actor's profile at 0x670950 (named FUN_: other
 * functions share its code shape). MM3D's also frees the skeleton (FUN_001fd148, 0x3CB3B0). */
#include "game/actors/En_Baisen/z_en_baisen.h"

extern "C" {

#ifdef NON_MATCHING
// 16 words off: after Message_ContinueTextbox the game puts the heishiPointer store straight after the flag-set test
// and branches back to it from the flag-clear test; armcc moves that store to the end.
static s32 EnBaisen_IsOwnTurn(EnBaisen* self) {
    if (gCommonData.save.unk_12AC & 2) {
        if ((self->textIdIndex % 2) == 0) {
            return true;
        }
    } else if ((self->textIdIndex % 2) != 0) {
        return true;
    }
    return false;
}

void func_80BE8AAC(EnBaisen* self, PlayState* play) {
    if (EnBaisen_IsOwnTurn(self)) {
        self->unk29E = self->actor.world.rot.y;
        if (self->animIndex == ENBAISEN_ANIM_0) {
            EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_1);
        }
    } else {
        if (self->targetActor != NULL) {
            self->unk29E = Math_Vec3f_Yaw(&self->actor.world.pos, &self->targetActor->world.pos);
        }
        if (self->animIndex != ENBAISEN_ANIM_0) {
            EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_0);
        }
    }
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        Message_CloseTextbox(play);
        self->textIdIndex++;
        s32 textCount = 6;

        if (gCommonData.save.unk_12AC & 2) {
            textCount = 11;
        }
        if (self->textIdIndex < textCount) {
            Message_ContinueTextbox(play, sEnBaisenTextIds[self->textIdIndex]);
            if (!EnBaisen_IsOwnTurn(self)) {
                self->targetActor = self->heishiPointer;
            } else {
                self->targetActor = &self->actor;
            }
            Actor_ChangeFocus(self->targetActor, play, self->targetActor);
        } else {
            func_80BE87FC(self);
        }
    }
}
#endif

void FUN_003cb38c(Actor* thisx, PlayState* play) {
    EnBaisen* self = (EnBaisen*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_001fd148(&self->skelAnime);
}
}
