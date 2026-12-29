/* armcc 5.04 b82 matched TU. */
/* FUN_0048ea2c (0x48EA2C): plays Gorman's animation 14, then 15 and the next action once that reaches its end.
 * FUN_004ad1cc (0x4AD1CC): plays Gorman's animation 20 with a sound, then 21 and the next action once that reaches
 * its end. Written from the game's code. */
#include "game/actors/En_Gm/z_en_gm.h"

extern "C" {

s32 FUN_0048ea2c(EnGm* self, PlayState* play) {
    s32 ret = false;
    switch (self->unk_3E0) {
        case 0:
            EnGm_ChangeAnim(self, play, 14);
            self->unk_3C8 = 0;
            self->unk_3CA = 0;
            self->unk_3CC = 12;
            self->unk_3CE = 0;
            self->unk_3E0++;
            self->actor.shape.shadowDraw = NULL;
            self->colliderSphere.dim.modelSphere.radius = 20.0f;
            break;
        case 1:
            if (FUN_004cfac0(&self->skelAnime, 29.7f, 1.0f / 1.5f)) {
                EnGm_ChangeAnim(self, play, 15);
                self->unk_3E0 = 0;
                self->msgScriptCallback = (MsgScriptCallback)FUN_0041294c;
                self->unk_3A4 = (self->unk_3A4 & ~0x200) | 0x40A0;
                ret = true;
            }
            break;
    }
    return ret;
}

s32 FUN_004ad1cc(Actor* thisx, PlayState* play) {
    EnGm* self = (EnGm*)thisx;
    s32 ret = false;
    switch (self->unk_3E0) {
        case 0:
            EnGm_ChangeAnim(self, play, 20);
            Actor_PlaySfx(thisx, 0x100084D);
            self->unk_3C8 = 0;
            self->unk_3CA = 0;
            self->unk_3CC = 12;
            self->unk_3CE = 0;
            self->unk_3E0++;
            break;
        case 1:
            if (FUN_004cfac0(&self->skelAnime, 25.7f, 1.0f / 1.5f)) {
                EnGm_ChangeAnim(self, play, 21);
                self->unk_3E0 = 0;
                self->msgScriptCallback = (MsgScriptCallback)FUN_004ad154;
                ret = true;
            }
            break;
    }
    return ret;
}
}
