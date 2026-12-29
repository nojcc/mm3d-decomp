/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Rz/z_en_rz.c.
 * EnRz_CanTalk. `this` is `self`. MM3D's: with unk_12CC's 0x20 set and the Circus Leader's Mask on, the player must
 * also stand within 30 degrees of where she faces. */
#include "game/actors/En_Rz/z_en_rz.h"

extern "C" {

#ifdef NON_MATCHING
// About 45 words off.
s32 EnRz_CanTalk(EnRz* self, PlayState* play) {
    if ((self->actor.xzDistToPlayer < 80.0f) && (fabsf(self->actor.playerHeightRel) < 20.0f) &&
        Player_IsFacingActor(&self->actor, 0x3000, play)) {
        if ((gCommonData.save.unk_12CC & 0x20) && (Player_GetMask(play) == PLAYER_MASK_CIRCUS_LEADER)) {
            Player* player = GET_PLAYER(play);
            Vec3f forward;
            Vec3f dir;
            MtxF mtx;
            f32 invLength;

            Vec3f_Set(&forward, 0.0f, 0.0f, 1.0f);

            dir.x = player->actor.world.pos.x - self->actor.world.pos.x;
            dir.y = player->actor.world.pos.y - self->actor.world.pos.y;
            dir.z = player->actor.world.pos.z - self->actor.world.pos.z;
            invLength = 1.0f / sqrtf(SQ(dir.x) + SQ(dir.y) + SQ(dir.z));
            dir.x *= invLength;
            dir.z *= invLength;

            Mtx_RotateYSInline(&mtx, self->actor.shape.rot.y, MTXMODE_NEW);
            FUN_00224540(&forward, &mtx, &forward);

            if ((dir.x * forward.x + dir.z * forward.z) < cosf(DEG_TO_RAD(30.0f))) {
                return false;
            }
        }
        return true;
    }
    return false;
}
#endif
}
