/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pm/z_en_pm.c.
 * func_80AF8478, which the actor's update stores for schedule result 24 as mm's does (0x364058). `this` is `self`. The
 * end is tested by FUN_0022dc60 at 2/3 speed (0x388F84).
 * FUN_003ba35c and FUN_003e3148 are MM3D's, with no mm version, written from the game's code: the first waits a call,
 * plays animation 18 and leaves the second as the callback (0x3BA408); the second plays animation 19, moving the actor
 * with it (0x3E31FC), then animation 0.
 * FUN_003ba35c plays animation 13 at the end (0x3BA3DC). */
#include "game/actors/En_Pm/z_en_pm.h"

extern "C" {

s32 func_80AF8478(Actor* thisx, PlayState* play) {
    EnPm* self = (EnPm*)thisx;
    s32 ret = false;

    switch (self->unk_378) {
        case 0:
            FUN_0029a940(self, ENPM_ANIM_2);
            self->unk_356 &= ~0x20;
            self->unk_356 |= 0x200;
            self->unk_378++;
            break;

        case 1:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                FUN_0029a940(self, ENPM_ANIM_4);
                self->unk_356 &= ~0x200;
                self->unk_356 |= 0x20;
                self->unk_378++;
                ret = true;
            }
            break;
    }
    return ret;
}

s32 FUN_003ba35c(Actor* thisx, PlayState* play) {
    EnPm* self = (EnPm*)thisx;
    s32 ret = false;

    switch (self->unk_378) {
        case 0:
            self->unk_378++;
            break;

        case 1:
            FUN_0029a940(self, ENPM_ANIM_18);
            self->unk_356 &= ~0x20;
            self->unk_356 |= 0x200;
            self->unk_378++;
            break;

        case 2:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                FUN_0029a940(self, ENPM_ANIM_13);
                self->unk_356 &= ~0x200;
                self->unk_356 |= 0x20;
                self->unk_378 = 0;
                self->msgScriptCallback = FUN_003e3148;
                ret = true;
            }
            break;
    }
    return ret;
}

s32 FUN_003e3148(Actor* thisx, PlayState* play) {
    EnPm* self = (EnPm*)thisx;
    s32 ret = false;

    switch (self->unk_378) {
        case 0:
            FUN_0029a940(self, ENPM_ANIM_19);
            self->unk_356 &= ~0x20;
            self->unk_356 |= 0x200;
            self->unk_378++;
            break;

        case 1:
            if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
                FUN_0029a940(self, ENPM_ANIM_0);
                self->unk_356 &= ~0x200;
                self->unk_356 |= 0x20;
                self->unk_378++;
                ret = true;
            } else {
                FUN_00223534(play, &self->actor, &self->skelAnime, 1.0f);
            }
            break;
    }
    return ret;
}
}
