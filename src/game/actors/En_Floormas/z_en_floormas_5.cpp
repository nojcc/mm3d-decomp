/* armcc 5.04 b82. NON_MATCHING: see func_808D0C58. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Floormas/z_en_floormas.c.
 * func_808D0C58, in its own unit so the one-caller statics in the other floormaster units stay inlined.
 * MM3D's: the skeleton update is FUN_004cfab0 and the loops are FUN_0051719c. The small floormaster's
 * walk is index 8, where mm uses the walk anim. The next wait is FUN_001f7488(2, 4). On the small
 * paths the action is stored before the speed. */
#include "game/actors/En_Floormas/z_en_floormas.h"

extern "C" {

#ifdef NON_MATCHING
// 23 off, two short. playSpeed is a predicated store at the actor offset where the game branches and
// recomputes a skeleton base.
void func_808D0C58(EnFloormas* self, PlayState* play) {
    if (FUN_004cfab0(&self->skelAnime)) {
        if (self->actor.scale.x > 0.009f) {
            if (self->actionFunc != func_808D0F80) {
                FUN_0051719c(&self->skelAnime, FLOORMAS_ANIM_WALK, 1.5f);
            } else {
                self->skelAnime.playSpeed = 1.5f;
            }
            self->unk_18E = FUN_001f7488(2, 4);
            self->actor.speed = 1.5f;
            self->actionFunc = func_808D0D70;
        } else if (self->actor.params == ENFLOORMAS_GET_7FFF_20) {
            if (self->actionFunc != func_808D1C1C) {
                FUN_0051719c(&self->skelAnime, FLOORMAS_ANIM_WALK, 4.5f);
            }
            self->actionFunc = func_808D1D6C;
            self->actor.speed = 5.0f;
        } else {
            FUN_0051719c(&self->skelAnime, FLOORMAS_ANIM_8, 4.5f);
            self->actionFunc = func_808D1C1C;
            self->actor.speed = 5.0f;
        }
    }
}
#endif
}
