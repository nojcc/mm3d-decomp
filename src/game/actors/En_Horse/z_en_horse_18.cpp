/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_CsWarpRearingInit, entry 5 of the cutscene actions' init table (0x6792C0). `this` is `self`. MM3D copies the
 * position of the neigh first, through core registers (0x4DB8A8 to 0x4DB8C4). */
#include "game/actors/En_Horse/z_en_horse.h"
#include "copy_vec3f.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off: the game copies prevPos.x from a float register and y and z through core registers (0x4DB848), and the
// copies of unk_21C use r2 where armcc uses r1.
void EnHorse_CsWarpRearingInit(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    self->actor.world.pos.x = cue->startPos.x;
    self->actor.world.pos.y = cue->startPos.y;
    self->actor.world.pos.z = cue->startPos.z;
    CopyVec3f(&self->actor.prevPos, &self->actor.world.pos);

    self->actor.world.rot.y = cue->rot.y;
    self->actor.shape.rot = self->actor.world.rot;

    self->animIndex = ENHORSE_ANIM_REARING;
    self->cutsceneAction = 5;
    self->cutsceneFlags &= ~4;
    self->stateFlags &= ~ENHORSE_LAND2_SOUND;

    if (self->stateFlags & ENHORSE_DRAW) {
        CopyVec3f(&self->unk_21C, &self->unk_228);
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->unk_21C, NA_SE_EV_KID_HORSE_NEIGH);
        } else {
            Audio_PlaySfx_AtPos(&self->unk_21C, NA_SE_EV_HORSE_NEIGH);
        }
    }
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
}
#endif
}
