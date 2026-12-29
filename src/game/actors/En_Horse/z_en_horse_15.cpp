/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * func_80881398 is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// MM3D's: unk_FB4 and unk_F28 mark the jump, and the gallop is started by FUN_0050f550. Both arms of the sound are
// equal in mm too. 8 words off: when the current frame is moved out of its register (0x4E2600), and the registers of
// the floor's test (0x4E268C).
static void func_8088159C(EnHorse* self, PlayState* play) {
    self->action = 5;
    self->animIndex = ENHORSE_ANIM_GALLOP;
    FUN_0050f550(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]);
    self->postDrawFunc = NULL;
}

void func_80881398(EnHorse* self, PlayState* play) {
    s32 isAnimFinished;
    f32 curFrame;

    self->unk_FB4 = 0;
    self->stateFlags |= ENHORSE_JUMPING;
    self->unk_F28 |= 2;
    self->actor.speed = (self->actor.speed > 14.0f) ? self->actor.speed : 14.0f;

    isAnimFinished = SkelAnime_Update(&self->skelAnime);
    curFrame = FUN_004d19ec(&self->skelAnime);

    if (curFrame > 23.0f) {
        self->actor.gravity = -3.5f;
        if (self->actor.velocity.y == 0.0f) {
            self->actor.velocity.y = -10.5f;
        }
        if ((self->actor.floorHeight + 90.0f) > self->actor.world.pos.y) {
            FUN_004f7144(&self->skelAnime, 1.5f);
        } else {
            FUN_004f7144(&self->skelAnime, 0.0f);
        }
    } else {
        self->unk_FB4 = 1;
    }

    if (isAnimFinished || ((curFrame > 17.0f) &&
                           (((self->actor.floorHeight - self->actor.velocity.y) + 80.0f) > self->actor.world.pos.y))) {
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100026F);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100026F);
        }
        self->unk_F28 &= ~2;
        self->stateFlags &= ~ENHORSE_JUMPING;
        self->stateFlags &= ~(1 << 30);
        self->actor.gravity = -3.5f;
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        FUN_004d7220(play, 25.0f, &self->actor.world.pos);
        func_8088159C(self, play);
    }
}
#endif
}
