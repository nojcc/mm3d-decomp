/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Baisen/z_en_baisen.c.
 * func_80BE89D8. `this` is `self`. MM3D's: the text id is Message_GetCurrentTextId, called for each test (0x568284 to
 * 0x5682D0), and for the three texts it plays animation 3, then 4, and turns the head and unk29E to 0 (0x5682D8 to
 * 0x568304), where mm stops the animation and turns to the player. */
#include "game/actors/En_Baisen/z_en_baisen.h"

extern "C" {

void func_80BE89D8(EnBaisen* self, PlayState* play) {
    if (&self->actor == self->targetActor) {
        self->unk29E = self->actor.world.rot.y;
        if (self->animIndex == ENBAISEN_ANIM_0) {
            EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_1);
        }
    } else {
        self->unk29E = Math_Vec3f_Yaw(&self->actor.world.pos, &self->targetActor->world.pos);
        if (self->animIndex != ENBAISEN_ANIM_0) {
            EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_0);
        }
    }

    if ((Message_GetCurrentTextId() == 0x2AC6) || (Message_GetCurrentTextId() == 0x2AC7) ||
        (Message_GetCurrentTextId() == 0x2AC8)) {
        switch (self->animIndex) {
            case ENBAISEN_ANIM_3:
                if (FUN_004cfac0(&self->skelAnime, self->animEndFrame, 2.0f / 3.0f)) {
                    EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_4);
                }
                break;

            case ENBAISEN_ANIM_4:
                break;

            default:
                EnBaisen_ChangeAnim(self, ENBAISEN_ANIM_3);
                break;
        }
        self->unk29E = 0;
        self->headRotX = 0;
        self->headRotXTarget = 0;
    }

    if (self->cutsceneState == 2) {
        func_80BE87FC(self);
    }
}
}
