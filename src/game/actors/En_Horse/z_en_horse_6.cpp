/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_CsRearingInit, the fourth entry of the table at 0x6792AC, which has mm's sCutsceneInitFuncs in mm's order.
 * `this` is `self`. MM3D's: unk_228 is copied to unk_21C before the neigh (0x32D050 to 0x32D06C), which plays at
 * unk_21C (0x32D054; mm's unk_218) with its id picked for one call (0x32D078), and the animation calls are
 * FUN_0046bf8c and FUN_00240c08. CopyF32 copies a float through a core register, as the game does
 * there. */
#include "z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// 12 words off: the game forms unk_21C's address before it stores the copy (0x32D054), armcc after. It matches with a
// pointer local to unk_21C, which neither mm nor the game shows.
void EnHorse_CsRearingInit(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    self->animIndex = ENHORSE_ANIM_REARING;
    self->cutsceneAction = 3;
    self->cutsceneFlags &= ~4;
    self->stateFlags &= ~ENHORSE_LAND2_SOUND;
    if (self->stateFlags & ENHORSE_DRAW) {
        CopyF32(&self->unk_21C.x, &self->unk_228.x);
        CopyF32(&self->unk_21C.y, &self->unk_228.y);
        CopyF32(&self->unk_21C.z, &self->unk_228.z);
        Audio_PlaySfx_AtPos(&self->unk_21C,
                            (self->type == HORSE_TYPE_2) ? NA_SE_EV_KID_HORSE_NEIGH : NA_SE_EV_HORSE_NEIGH);
    }
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
}
#endif
}
