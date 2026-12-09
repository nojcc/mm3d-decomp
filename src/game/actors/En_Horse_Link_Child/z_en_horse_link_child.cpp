/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse_Link_Child/z_en_horse_link_child.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's: the skeleton is a SkelAnime at 0x20C (mm's skin.skelAnime),
 * action and animIndex are bytes, and the animations are indices; sAnimations and sAnimPlaySpeeds are reached by
 * their addresses (sEnHorseLinkChildAnimations and sEnHorseLinkChildAnimPlaySpeeds, symbols/data.csv), as the game
 * loads each from its own literal. Animation_Change is FUN_0046bf8c and Animation_GetLastFrame FUN_00240c08 (an int,
 * converted). EnHorseLinkChild_ActionFunc5 neighs at world.pos (mm: projectedPos) and turns toward the player by 200
 * (mm 0x12C, times 2/3). EnHorseLinkChild_SetupActionFunc4 and EnHorseLinkChild_SetupActionFunc5 are inlined
 * (static); MM3D's SetupActionFunc4 sets speed before isReturningHome, and SetupActionFunc5 picks animIndex with one
 * conditional expression (mm: an if/else).
 */
#include "game/actors/En_Horse_Link_Child/z_en_horse_link_child.h"
#include "game/actors/En_Horse/z_en_horse.h"

extern "C" {

static void EnHorseLinkChild_SetupActionFunc5(EnHorseLinkChild* self) {
    self->action = OOT_CHILD_EPONA_ACTION_5;

    self->animIndex = (Rand_ZeroOne() > 0.5f) ? OOT_CHILD_EPONA_ANIM_IDLE : OOT_CHILD_EPONA_ANIM_WHINNY;

    gHorsePlayedEponasSong = false;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 0.0f);
}

static void EnHorseLinkChild_SetupActionFunc4(EnHorseLinkChild* self) {
    self->timer = 0;
    self->action = OOT_CHILD_EPONA_ACTION_4;
    self->animIndex = OOT_CHILD_EPONA_ANIM_WALK;
    self->actor.speed = 2.0f;
    self->isReturningHome = false;
    FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex], EnHorseLinkChild_GetAnimSpeed(self),
                 0.0f, FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex]), ANIMMODE_ONCE,
                 -5.0f);
}

void EnHorseLinkChild_ActionFunc5(EnHorseLinkChild* self, PlayState* play) {
    s16 yawTowardsPlayer;

    if (gHorsePlayedEponasSong) {
        gHorsePlayedEponasSong = false;
        Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_NEIGH);
        EnHorseLinkChild_SetupActionFunc4(self);
        return;
    }

    self->actor.speed = 0.0f;
    yawTowardsPlayer = Actor_WorldYawTowardActor(&self->actor, &GET_PLAYER(play)->actor) - self->actor.world.rot.y;

    if ((Math_CosS(yawTowardsPlayer) < 0.7071f) && (self->animIndex == OOT_CHILD_EPONA_ANIM_WALK)) {
        Horse_RotateToPoint(&self->actor, &GET_PLAYER(play)->actor.world.pos, 200);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        if (Math_CosS(yawTowardsPlayer) < 0.0f) {
            self->animIndex = OOT_CHILD_EPONA_ANIM_WALK;
            FUN_0046bf8c(&self->skelAnime, sEnHorseLinkChildAnimations[self->animIndex],
                         sEnHorseLinkChildAnimPlaySpeeds[self->animIndex], 0.0f,
                         FUN_00240c08(&self->skelAnime, sEnHorseLinkChildAnimations[OOT_CHILD_EPONA_ANIM_WALK]),
                         ANIMMODE_ONCE, -5.0f);
        } else {
            EnHorseLinkChild_SetupActionFunc5(self);
        }
    }
}
}
