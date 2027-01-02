/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Arrow_Fire/z_arrow_fire.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d. FUN_00381e3c is MM3D's: an
 * action that kills the fire unless the player's stateFlags1 has one of ARROW_FIRE_KEEP_STATE1's bits.
 * FireArrow_Fly and FireArrow_Hit (NON_MATCHING) set it as the action and run it where mm's call Actor_Kill;
 * FireArrow_Fly also clears the arrow's child and its own parent when the arrow hits, and tests
 * `self->height <= 1.0f` (mm's `< 1.0f`). NA_SE_IT_EXPLOSION_FRAME is MM3D's 0x1000221.
 * ArrowFire_SetupAction and FireArrow_Lerp are static because MM3D inlines them.
 * FUN_003f0a00 (0x3F0A00) is mm's ArrowFire_Init with MM3D's model added: after the colliders, the model's material
 * animation 2 is set to loop at twice the speed.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Arrow_Fire/z_arrow_fire.h"
#include "game/actors/En_Arrow/z_en_arrow.h"
#include "copy_vec3f.h"

extern "C" {

void FUN_00381e3c(ArrowFire* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 & ARROW_FIRE_KEEP_STATE1)) {
        Actor_Kill(&self->actor);
    }
}

static void ArrowFire_SetupAction(ArrowFire* self, ArrowFireActionFunc actionFunc) {
    self->actionFunc = actionFunc;
}

void FUN_003f0a00(Actor* thisx, PlayState* play) {
    ArrowFire* self = (ArrowFire*)thisx;

    Actor_ProcessInitChain(&self->actor, DAT_0065c274);
    self->radius = 0;
    self->height = 1.0f;
    ArrowFire_SetupAction(self, FUN_0058bcec);
    Actor_SetScale(&self->actor, 0.01f);
    self->alpha = 160;
    self->timer = 0;
    self->screenFillIntensity = 0.0f;
    Collider_InitAndSetQuad(play, &self->collider1, &self->actor, &DAT_0065c298);
    Collider_InitAndSetQuad(play, &self->collider2, &self->actor, &DAT_0065c298);

    ZARInfo* zarInfo = FUN_001f4fec(&self->actor, play, &self->model, 2, 0);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 2));
    self->model->materialAnim->SetLoop(true);
    self->model->materialAnim->SetSpeed(2.0f);
}

#ifdef NON_MATCHING
static void FireArrow_Lerp(Vec3f* firedPos, Vec3f* pos, f32 scale) {
    VEC3F_LERPIMPDST(firedPos, firedPos, pos, scale);
}

// 45 words off: play is kept in r5 and the player is loaded through a pool literal 0x20DC, the scale's 50.0f and
// 950.0f compares and (timer - 8) * 35 are scheduled otherwise.
void FireArrow_Hit(ArrowFire* self, PlayState* play) {
    f32 offset;
    f32 scale;
    u16 timer;

    if (self->actor.projectedW < 50.0f) {
        scale = 10.0f;
    } else if (self->actor.projectedW > 950.0f) {
        scale = 310.0f;
    } else {
        scale = self->actor.projectedW;
        scale = ((scale - 50.0f) * (1.0f / 3.0f)) + 10.0f;
    }

    timer = self->timer;
    if (timer != 0) {
        self->timer--;
        if (self->timer >= 8) {
            offset = (self->timer - 8) * (1.0f / 24.0f);
            offset = SQ(offset);
            self->radius = (((1.0f - offset) * scale) + 10.0f);
            self->height = F32_LERPIMP(self->height, 2.0f, 0.1f);
            if (self->timer < 16) {
                self->alpha = (self->timer * 35) - 280;
            }
        }
    }
    if (self->timer >= 9) {
        if (self->screenFillIntensity < 1.0f) {
            self->screenFillIntensity += 0.25f;
        }
    } else {
        if (self->screenFillIntensity > 0.0f) {
            self->screenFillIntensity -= 0.125f;
        }
    }
    if (self->timer < 8) {
        self->alpha = 0;
    }
    if (self->timer == 0) {
        self->timer = 255;
        ArrowFire_SetupAction(self, FUN_00381e3c);
        FUN_00381e3c(self, play);
        return;
    }
    if (self->timer >= 13) {
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider1.base);
        CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider2.base);
    }
}

// 4 words off: the word of shape.rot goes through r0 where the game uses r1 (0x25DBF0).
void FireArrow_Fly(ArrowFire* self, PlayState* play) {
    EnArrow* arrow = (EnArrow*)self->actor.parent;
    s32 pad;
    s32 pad2;

    if ((arrow == NULL) || (arrow->actor.update == NULL)) {
        ArrowFire_SetupAction(self, FUN_00381e3c);
        FUN_00381e3c(self, play);
        return;
    }

    CopyVec3f(&self->actor.world.pos, &arrow->actor.world.pos);
    self->actor.shape.rot = arrow->actor.shape.rot;

    self->height = Math_Vec3f_DistXYZ(&self->firedPos, &self->actor.world.pos) * (1.0f / 24.0f);

    if (self->height <= 1.0f) {
        self->height = 1.0f;
    }

    FireArrow_Lerp(&self->firedPos, &self->actor.world.pos, 0.05f);
    if (arrow->unk_261 & 1) {
        Actor_PlaySfx(&self->actor, NA_SE_IT_EXPLOSION_FRAME);
        ArrowFire_SetupAction(self, FireArrow_Hit);
        self->timer = 32;
        self->alpha = 255;
        arrow->actor.child = NULL;
        self->actor.parent = NULL;
        return;
    }
    if (arrow->unk_260 < 34) {
        if (self->alpha < 35) {
            ArrowFire_SetupAction(self, FUN_00381e3c);
            FUN_00381e3c(self, play);
            return;
        }
        self->alpha -= 25;
    }
}
#endif
}
