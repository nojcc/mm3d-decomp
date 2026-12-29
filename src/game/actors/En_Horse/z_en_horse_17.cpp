/* armcc 5.04 b82. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * EnHorse_CsJump is NON_MATCHING: see the comment on it. `this` is `self`. */
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

#ifdef NON_MATCHING
// EnHorse_CsMoveToPoint and EnHorse_RotateToPoint are inlined. MM3D's: unk_10F5, unk_10F6 and unk_F28 mark the jump.
// About 191 words off, most of them only moved: the game addresses the turn's rate from sAnimationHeaders (0x245DB4)
// and reads it without its sign (0x245DBC).
static void func_8087C1C0(EnHorse* self) {
    if (self->type == HORSE_TYPE_2) {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
    } else {
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
    }
}

static void EnHorse_RotateToPoint(EnHorse* self, PlayState* play, Vec3f* pos, s16 turnYaw) {
    Horse_RotateToPoint(&self->actor, pos, turnYaw);
}

static void EnHorse_CsMoveToPoint_Inline(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Vec3f endPos;

    endPos.x = cue->endPos.x;
    endPos.y = cue->endPos.y;
    endPos.z = cue->endPos.z;

    if (Math3D_Vec3f_DistXYZ(&endPos, &self->actor.world.pos) > 8.0f) {
        EnHorse_RotateToPoint(self, play, &endPos, sEnHorseCsParams.turnYaw);
        self->actor.speed = 8.0f;
        FUN_004f7144(&self->skelAnime, self->actor.speed * 0.45000002f);
    } else {
        CopyF32(&self->actor.world.pos.x, &endPos.x);
        CopyF32(&self->actor.world.pos.y, &endPos.y);
        CopyF32(&self->actor.world.pos.z, &endPos.z);
        self->actor.speed = 0.0f;
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        func_8087C1C0(self);
        FUN_00516e28(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], self->actor.speed * 0.45000002f);
    }
}

void EnHorse_CsJump(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    f32 curFrame;
    f32 y;

    if (self->cutsceneFlags & 1) {
        EnHorse_CsMoveToPoint_Inline(self, play, cue);
        return;
    }

    self->unk_10F6 = 1;
    self->stateFlags |= ENHORSE_JUMPING;
    self->actor.speed = 13.0f;
    curFrame = FUN_004d19ec(&self->skelAnime);

    if (curFrame > 19.0f) {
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
        y = self->unk_F30 - self->jumpStartY;

        self->actor.world.pos.y = self->jumpStartY + y;
    }

    if (SkelAnime_Update(&self->skelAnime) ||
        ((curFrame > 19.0f) &&
         (((self->actor.floorHeight - self->actor.velocity.y) + 80.0f) > self->actor.world.pos.y))) {
        self->cutsceneFlags |= 1;
        Audio_PlaySfx_AtPos(&self->actor.world.pos, 0x100026F);
        self->unk_10F5 = 1;
        self->stateFlags &= ~ENHORSE_JUMPING;
        self->unk_F28 &= ~7;
        self->actor.gravity = -3.5f;
        self->actor.velocity.y = 0.0f;
        CopyF32(&self->actor.world.pos.y, &self->actor.floorHeight);
        FUN_004d7220(play, 25.0f, &self->actor.world.pos);
        self->animIndex = ENHORSE_ANIM_GALLOP;
        FUN_00516e28(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], sPlaybackSpeeds[7]);

        self->postDrawFunc = NULL;
    }
}
#endif
}
