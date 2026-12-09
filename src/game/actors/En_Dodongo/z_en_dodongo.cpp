/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/overlays/actors/ovl_En_Dodongo/z_en_dodongo.c. Function bodies as mm's but for `this`, which is `self` in C++
 * as in zeldaret/oot3d, and MM3D's animations, which are indices (FUN_00515538 is Animation_MorphToPlayOnce and
 * FUN_00516e28 Animation_PlayOnceSetSpeed by index). Differences from mm:
 * func_80878724 sets speed before it clears ACTOR_FLAG_ATTENTION_ENABLED (mm the other way round) and calls
 * Actor_SetColorFilter with 160 and 21 (mm 255 and 8).
 * func_80877494 takes its timer from FUN_001f7488, the frame-scaled Rand_S16Offset.
 * func_80878354 divides by 23 (mm 15).
 * func_808787B0 reads the frame through FUN_004d19ec, Animation_OnFrame is FUN_0022dc60(&skelAnime, 52.0f, 2.0f / 3),
 * Actor_Spawn takes MM3D's extra argument (1), the timer after the spawn is 1 (mm 8) and the dying color filter is
 * 120 for 6 frames (mm 4).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Dodongo/z_en_dodongo.h"
#include "game/actors/En_Bom/z_en_bom.h"

extern "C" {

static void func_80876D28(EnDodongo* self, PlayState* play) {
    if (self->drawDmgEffType == ACTOR_DRAW_DMGEFF_FROZEN_NO_SFX) {
        self->timer = 0;
        self->actor.colorFilterTimer = 0;
        self->drawDmgEffType = ACTOR_DRAW_DMGEFF_FIRE;
        self->collider1.base.colMaterial = COL_MATERIAL_HIT0;
        self->drawDmgEffAlpha = 0.0f;
        Actor_SpawnIceEffects(play, &self->actor, self->bodyPartsPos, DODONGO_BODYPART_MAX, 2, self->unk_334 * 0.3f,
                              self->unk_334 * 0.2f);
        self->actor.flags |= ACTOR_FLAG_HOOKSHOT_PULLS_PLAYER;
    }
}

static void func_80877494(EnDodongo* self) {
    Animation_MorphToLoop(&self->skelAnime, object_dodongo_Anim_008B1C, -4.0f);
    self->actor.speed = self->unk_334 * 1.5f;
    self->timer = FUN_001f7488(50, 70);
    self->actionFunc = func_80877500;
}

static void func_80878724(EnDodongo* self) {
    FUN_00515538(&self->skelAnime, object_dodongo_Anim_0013C4, -8.0f);
    self->timer = 0;
    self->unk_304 = 0;
    Actor_PlaySfx(&self->actor, NA_SE_EN_DODO_J_DEAD);
    self->actor.speed = 0.0f;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 160, COLORFILTER_BUFFLAG_OPA, 21);
    self->actionFunc = func_808787B0;
}

#ifdef NON_MATCHING
// 55 words off: the game unrolls func_808777A8's loop over the three spheres; with CopyF32 armcc keeps the loop
// (with plain assignment it unrolls it, and only the nine core-register float copies differ).
static void func_808777A8(EnDodongo* self) {
    s32 i;
    Spheref* sph;

    FUN_00515538(&self->skelAnime, object_dodongo_Anim_0028F0, -4.0f);
    self->actor.speed = 0.0f;

    for (i = 0; i < ARRAY_COUNT(self->collider3Elements); i++) {
        sph = &self->collider3.elements[i].dim.worldSphere;

        CopyF32(&sph->center.x, &self->bodyPartsPos[DODONGO_BODYPART_0].x);
        CopyF32(&sph->center.y, &self->bodyPartsPos[DODONGO_BODYPART_0].y);
        CopyF32(&sph->center.z, &self->bodyPartsPos[DODONGO_BODYPART_0].z);
        sph->radius = 0;
    }

    self->actionFunc = func_8087784C;
}

static void func_80878354(EnDodongo* self) {
    s32 pad;
    AnimationHeader* anim;
    s16 yDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

    self->unk_306 = (0xFFFF - ABS_ALT(yDiff)) / 23;

    if (yDiff >= 0) {
        anim = object_dodongo_Anim_0042C4;
        self->unk_306 = -self->unk_306;
    } else {
        anim = object_dodongo_Anim_003B14;
    }

    Actor_PlaySfx(&self->actor, NA_SE_EN_DODO_J_TAIL);
    FUN_00516e28(&self->skelAnime, anim, 2.0f);
    self->timer = 0;
    self->collider1.base.atFlags |= AT_ON;
    self->unk_304 = -1;
    self->actionFunc = func_80878424;
}

void func_80876B08(EnDodongo* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 yDiff = self->actor.yawTowardsPlayer - self->actor.shape.rot.y;

    if (ABS_ALT(yDiff) < 0x4000) {
        if (!(player->stateFlags1 & PLAYER_STATE1_800000) && (Player_GetMask(play) != PLAYER_MASK_STONE)) {
            func_808777A8(self);
        } else {
            func_80877494(self);
        }
    } else if (Player_GetMask(play) != PLAYER_MASK_STONE) {
        func_80878354(self);
    } else {
        func_80877494(self);
    }
}
#endif

void func_808785B0(EnDodongo* self, PlayState* play) {
    if (self->timer != 0) {
        self->timer--;
    }

    if (self->timer == 0) {
        func_80876D28(self, play);
        if (self->actor.colChkInfo.health == 0) {
            func_80878724(self);
        } else if (self->actor.xzDistToPlayer > (100.0f * self->unk_334)) {
            func_80877494(self);
        } else {
            func_80876B08(self, play);
        }
    }
}

#ifdef NON_MATCHING
// 13 words off: play and the zero for the spawn's arguments in swapped registers (r6/r7).
void func_808787B0(EnDodongo* self, PlayState* play) {
    s32 pad;

    if (FUN_004d19ec(&self->skelAnime) < 35.0f) {
        if (self->unk_304 != 0) {
            func_80876DC4(self, play);
        }
    } else if (self->actor.colorFilterTimer == 0) {
        Actor_SetColorFilter(&self->actor, COLORFILTER_COLORFLAG_RED, 120, COLORFILTER_BUFFLAG_OPA, 6);
    }

    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->timer == 0) {
            EnBom* bomb = (EnBom*)Actor_Spawn(&play->actorCtx, play, ACTOR_EN_BOM, self->actor.world.pos.x,
                                              self->actor.world.pos.y, self->actor.world.pos.z,
                                              BOMB_EXPLOSIVE_TYPE_BOMB, 0, 0, BOMB_TYPE_BODY, 1);
            if (bomb != NULL) {
                bomb->timer = 0;
            }
            self->timer = 1;
        }
    } else if (FUN_0022dc60(&self->skelAnime, 52.0f, 2.0f / 3)) {
        Actor_PlaySfx(&self->actor, NA_SE_EN_GERUDOFT_DOWN);
    }

    if (self->timer != 0) {
        self->timer--;
        if (self->timer == 0) {
            if (self->actor.params == 0) {
                Item_DropCollectibleRandom(play, &self->actor, &self->actor.world.pos, 0x90);
            } else {
                Item_DropCollectible(play, &self->actor.world.pos, ITEM00_RUPEE_PURPLE);
            }
            Actor_Kill(&self->actor);
        }
    }
}
#endif
}
