/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Dns/z_en_dns.c.
 * func_8092D330. mm's `this` is `self`; the unused `pad` is mm's (its line 478). MM3D's: the Deku
 * Palace's entrance is 16 (0x52CC9C; mm's 1) and unk_C535 is cleared (0x52CCC4).
 * CopyF32 copies a float where the game loads and stores it through a core register (0x52CB70 to 0x52CB88). */
#include "game/actors/En_Dns/z_en_dns.h"

extern "C" {

void func_8092D330(EnDns* self, PlayState* play) {
    s32 pad;
    Vec3f sp30;
    s16 temp;

    CopyF32(&sp30.x, &gZeroVec3f.x);
    CopyF32(&sp30.y, &gZeroVec3f.y);
    CopyF32(&sp30.z, &gZeroVec3f.z);
    temp = self->unk_2D6 - self->unk_2D4;

    if (ABS_ALT(temp) < 0xC16) {
        Math_ApproachS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0x2AA8);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else {
        self->actor.world.pos.x = Math_SinS(self->unk_2D4) * self->unk_2EC;
        self->actor.world.pos.z = Math_CosS(self->unk_2D4) * self->unk_2EC;
        self->unk_2D4 += self->unk_2D8;
        sp30.x = Math_SinS(self->unk_2D4) * self->unk_2EC;
        sp30.z = Math_CosS(self->unk_2D4) * self->unk_2EC;
        Math_ApproachS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &sp30), 3, 0x2AA8);
        Actor_MoveWithGravity(&self->actor);
    }
    if ((self->unk_2C6 & 0x100) && (DECR(self->unk_2D0) == 0)) {
        self->unk_2C6 &= ~0x100;
        play->nextEntrance = ENTRANCE(DEKU_PALACE, 16);
        gCommonData.nextCutsceneIndex = 0;
        play->transitionTrigger = TRANS_TRIGGER_START;
        play->transitionType = TRANS_TYPE_FADE_WHITE;
        play->unk_C535 = 0;
        gCommonData.nextTransitionType = TRANS_TYPE_FADE_WHITE;
    }
}
}
