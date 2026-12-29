/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Sb/z_en_sb.c.
 * EnSb_Draw is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Sb/z_en_sb.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: SkelAnime_DrawOpa draws the skeleton, and unk_504 fades a material. 15 words off: the registers of the
// count of flames (0x367780).
void EnSb_Draw(Actor* thisx, PlayState* play) {
    EnSb* self = (EnSb*)thisx;
    Vec3f flamePos;
    Vec3f* offset;
    s16 fireDecr;

    if (self->unk_504 != -1) {
        FUN_001e4d54(FUN_001f26c8(self->skelAnime.model), 4);
        FUN_005e7cdc(FUN_001f26c8(self->skelAnime.model), 4, 0.0f, 0.0f, 0.0f, self->unk_504 / 30.0f);
    }
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, FUN_002e7d84, &self->actor, 0);
    if (self->fireCount != 0) {
        fireDecr = self->fireCount - 1;
        self->actor.colorFilterTimer++;
        if (!(fireDecr & 1)) {
            offset = &D_00682B38[fireDecr & 3];
            flamePos.x = Rand_CenteredFloat(5.0f) + (self->actor.world.pos.x + offset->x);
            flamePos.y = Rand_CenteredFloat(5.0f) + (self->actor.world.pos.y + offset->y);
            flamePos.z = Rand_CenteredFloat(5.0f) + (self->actor.world.pos.z + offset->z);
            EffectSsEnFire_SpawnVec3f(play, &self->actor, &flamePos, 100, 0, 0, -1);
        }
    }
}
#endif
}
