/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Horse/z_en_horse.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, the order of
 * EnHorse_RandomOffset's multiplications' operands, which is MM3D's, and MM3D's func_80884604: it plays the gallop
 * sound every 17 frames where mm's does every 11 (20 fps to 30 fps), and func_8087C1C0, static because MM3D inlines
 * it, plays it at the horse's world.pos where mm's plays it at its projectedPos. MM3D's animations are indices, and
 * Animation_GetLastFrame is FUN_00240c08, which takes the skeleton too. FUN_0032ce50 is one of MM3D's two copies
 * of func_8088424C (the other is 0x2696D4, at 1.5); it plays the animation at 4.0 (mm 1.0).
 * func_8088424C is 0x2696D4: the horse's cutscene function table (mm's D_8088911C, 0x679338) has it in mm's
 * func_8088424C slot, index 6. MM3D's plays its animation at 1.5 where mm's plays it at 1.0.
 * EnHorse_PlayerCanMove reads play->csCtx.state through MM3D's out-of-line accessor FUN_0023d63c, and MM3D's
 * ENHORSE_ACTION_HBA is 20 (mm's 19).
 * func_80884A40 plays the animations it changes to at 1.0 for ENHORSE_ANIM_WHINNY and 2.0 otherwise (mm's 2.0 for
 * both), from a playSpeed it sets before choosing how to change, and tests the trot, gallop or idle it wants against
 * the animation with one conditional expression (mm's temp_v0); MM3D's ENHORSE_ANIM_GALLOP is 7 (mm's 6).
 * sAnimationHeaders and sPlaybackSpeeds are the file's data (MM3D's sPlaybackSpeeds has 16 entries).
 * EnHorse_StartMovingAnimation is NON_MATCHING. EnHorse_UpdateHbaAnim plays the run sound at the horse's world.pos
 * (mm's projectedPos) and has no Rumble_Request. EnHorse_StartMountedIdle also clears MM3D's unk_FB4 and unk_10FA,
 * plays the sand-dust sound at world.pos (mm's projectedPos), and reads the current frame through FUN_004d19ec.
 * func_808843B4 plays the gallop sound every 11 frames as mm's does, through func_8087C1C0 (so at the horse's
 * world.pos).
 * func_80884194 plays its animation at 1.5 (0x36CC5C), mm at 1.0. FUN_004a781c (mm's func_80884564) sets the shape
 * up only while the actor's unk_1D8 is 0 (0x4A782C) and has no morph (0x4A788C), where mm's is -3.0.
 * FUN_0039c118 is mm's EnHorse_Destroy with MM3D's additions; CopyVec3f copies a vector where the game's bytes copy its
 * floats through core registers (CONTRIBUTING section 6). */
#include "game/actors/En_Horse/z_en_horse.h"
#include "copy_vec3f.h"
#include "game/actors/Obj_Um/z_obj_um.h"

extern "C" {

s32* sAnimationHeaders[] = {
    NULL,             // HORSE_TYPE_EPONA
    NULL,             // HORSE_TYPE_HNI
    sEponaAnimations, // HORSE_TYPE_2
    sHniAnimations,   // HORSE_TYPE_BANDIT
    sHniAnimations,   // HORSE_TYPE_DONKEY
};

f32 sPlaybackSpeeds[] = {
    2.0f / 3.0f, 2.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f,
    3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f, 3.0f / 3.0f, 3.0f / 3.0f,
};

void EnHorse_RandomOffset(Vec3f* src, f32 dist, Vec3f* dst) {
    dst->x = (((2.0f * dist) * Rand_ZeroOne()) + src->x) - dist;
    dst->y = (((2.0f * dist) * Rand_ZeroOne()) + src->y) - dist;
    dst->z = (((2.0f * dist) * Rand_ZeroOne()) + src->z) - dist;
}

// MM3D's animIndex is a byte, it also moves on a ninth animation, and it plays these at 1.5 times mm's speed.
// The shared 1.5f is a local so both branches use it; that puts 1.5f in the pool before sAnimationHeaders.
#ifdef NON_MATCHING
// 2 words off. It matches with the 1.5f held in a local, which is steering (CONTRIBUTING section 6).
void EnHorse_StartMovingAnimation(EnHorse* self, u8 animIndex, f32 morphFrames, f32 startFrames) {
    self->action = ENHORSE_ACTION_FOLLOW_PLAYER;
    self->stateFlags &= ~ENHORSE_TURNING_TO_PLAYER;

    if ((animIndex != ENHORSE_ANIM_TROT) && (animIndex != ENHORSE_ANIM_GALLOP) && (animIndex != ENHORSE_ANIM_9) &&
        (animIndex != ENHORSE_ANIM_WALK)) {
        animIndex = ENHORSE_ANIM_WALK;
    }

    if (self->animIndex != animIndex) {
        self->animIndex = animIndex;
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, startFrames,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     morphFrames);
    } else {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, startFrames,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     0.0f);
    }
}
#endif

#ifdef NON_MATCHING
// 19 words off.
void EnHorse_ResolveCollision(EnHorse* self, PlayState* play, CollisionPoly* colPoly) {
    f32 dist;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 offset;

    nx = COLPOLY_GET_NORMAL(colPoly->normal.x);
    ny = COLPOLY_GET_NORMAL(colPoly->normal.y);
    nz = COLPOLY_GET_NORMAL(colPoly->normal.z);

    if (!(Math_CosS(BINANG_ROT180(self->actor.world.rot.y - Math_Atan2S(colPoly->normal.x, colPoly->normal.z))) <
          0.7071f)) { // cos(45 degrees)
        dist = Math3D_DistPlaneToPos(nx, ny, nz, colPoly->dist, &self->actor.world.pos);
        offset = (1.0f / sqrtf(SQ(nx) + SQ(nz)));
        offset = (30.0f - dist) * offset;
        self->actor.world.pos.x += offset * nx;
        self->actor.world.pos.z += offset * nz;
    }
}
#endif

void func_80884604(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0, 1.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0), ANIMMODE_ONCE, 0.0f);
    }

    if (((s32)self->curFrame % 17) == 0) {
        func_8087C1C0(self);
    }
}

void FUN_0032ce50(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 4.0f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     0.0f);
        func_8087C1C0(self);
    }
}

void func_8088424C(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    if (SkelAnime_Update(&self->skelAnime)) {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     0.0f);
        func_8087C1C0(self);
    }
}

s32 EnHorse_PlayerCanMove(EnHorse* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags1 & PLAYER_STATE1_1) || (func_800B7128(GET_PLAYER(play)) == true) ||
        (player->stateFlags1 & PLAYER_STATE1_FIRST_PERSON) ||
        (((self->stateFlags & ENHORSE_FLAG_19) || (self->stateFlags & ENHORSE_FLAG_29)) && !self->inRace) ||
        (self->action == ENHORSE_ACTION_HBA) || (player->actor.flags & ACTOR_FLAG_TALK) ||
        (FUN_0023d63c(play) != CS_STATE_IDLE) || (CutsceneManager_GetCurrentCsId() != CS_ID_NONE) ||
        (player->stateFlags1 & PLAYER_STATE1_20) || (player->csAction != PLAYER_CSACTION_NONE)) {
        return false;
    }
    return true;
}

void func_80884A40(EnHorse* self, PlayState* play) {
    s32 sp44[] = { ENHORSE_ANIM_TROT, ENHORSE_ANIM_GALLOP, ENHORSE_ANIM_IDLE };
    s32 sp40;
    f32 playSpeed;

    sp40 = sp44[self->unk_538] != ((self->animIndex == ENHORSE_ANIM_WHINNY) ? ENHORSE_ANIM_IDLE : self->animIndex);

    if (SkelAnime_Update(&self->skelAnime) || sp40) {
        self->animIndex = sp44[self->unk_538];
        if ((self->animIndex == ENHORSE_ANIM_IDLE) && (Rand_ZeroOne() < 0.5f)) {
            self->animIndex = ENHORSE_ANIM_WHINNY;
        }

        playSpeed = 2.0f;
        if (self->animIndex == ENHORSE_ANIM_WHINNY) {
            playSpeed = 1.0f;
        }
        if (sp40) {
            if (self->animIndex == ENHORSE_ANIM_IDLE) {
                FUN_00515538(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], -3.0f);
            } else {
                FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], playSpeed, 0.0f,
                             FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]),
                             ANIMMODE_ONCE, -3.0f);
            }
        } else if (self->animIndex == ENHORSE_ANIM_IDLE) {
            FUN_0050f550(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]);
        } else {
            FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], playSpeed, 0.0f,
                         FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                         0.0f);
        }

        if ((self->unk_538 == OBJ_UM_ANIM_TROT) || (self->unk_538 == OBJ_UM_ANIM_GALLOP)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_HORSE_RUN);
        } else if (self->unk_538 == OBJ_UM_ANIM_IDLE) {
            if (self->animIndex == ENHORSE_ANIM_IDLE) {
                EnHorse_IdleAnimSounds(self, play);
            } else if (self->animIndex == ENHORSE_ANIM_WHINNY) {
                Actor_PlaySfx(&self->actor, NA_SE_EV_HORSE_GROAN);
            }
        }
    }
}

void EnHorse_UpdateHbaAnim(EnHorse* self) {
    s32 animChanged = false;
    f32 animSpeed;

    self->action = ENHORSE_ACTION_HBA;
    if (self->actor.speed == 0.0f) {
        if (self->animIndex != ENHORSE_ANIM_IDLE) {
            animChanged = true;
        }
        self->animIndex = ENHORSE_ANIM_IDLE;
    } else if (self->actor.speed <= 3.0f) {
        if (self->animIndex != ENHORSE_ANIM_WALK) {
            animChanged = true;
        }
        self->animIndex = ENHORSE_ANIM_WALK;
    } else if (self->actor.speed <= 6.0f) {
        if (self->animIndex != ENHORSE_ANIM_TROT) {
            animChanged = true;
        }
        self->animIndex = ENHORSE_ANIM_TROT;
    } else {
        if (self->animIndex != ENHORSE_ANIM_GALLOP) {
            animChanged = true;
        }
        self->animIndex = ENHORSE_ANIM_GALLOP;
    }

    if (self->animIndex == ENHORSE_ANIM_WALK) {
        animSpeed = self->actor.speed * 0.5f;
    } else if (self->animIndex == ENHORSE_ANIM_TROT) {
        animSpeed = self->actor.speed * 0.25f;
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
        }
    } else if (self->animIndex == ENHORSE_ANIM_GALLOP) {
        animSpeed = self->actor.speed * 0.2f;
        if (self->type == HORSE_TYPE_2) {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_RUN);
        } else {
            Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_HORSE_RUN);
        }
    } else {
        animSpeed = 1.0f;
    }

    if (animChanged == true) {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex],
                     sPlaybackSpeeds[self->animIndex] * animSpeed * 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     -3.0f);
    } else {
        FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex],
                     sPlaybackSpeeds[self->animIndex] * animSpeed * 1.5f, 0.0f,
                     FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE,
                     0.0f);
    }
}

void func_808843B4(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    SkelAnime_Update(&self->skelAnime);
    if (self->curFrame > 42.0f) {
        if (((s32)self->curFrame % 11) == 0) {
            func_8087C1C0(self);
        }
        Cutscene_ActorTranslateAndYaw(&self->actor, play, self->cueChannel);
    }
}

void EnHorse_StartMountedIdle(EnHorse* self) {
    f32 curFrame;

    self->action = ENHORSE_ACTION_MOUNTED_IDLE;
    self->animIndex = ENHORSE_ANIM_IDLE;
    self->unk_FB4 = 0;
    self->unk_10FA = 0;

    if (((self->curFrame > 35.0f) && (self->type == HORSE_TYPE_EPONA)) ||
        ((self->curFrame > 28.0f) && (self->type == HORSE_TYPE_HNI))) {
        if (!(self->stateFlags & ENHORSE_SANDDUST_SOUND)) {
            self->stateFlags |= ENHORSE_SANDDUST_SOUND;
            if (self->type == HORSE_TYPE_2) {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_SANDDUST);
            } else {
                Audio_PlaySfx_AtPos(&self->actor.world.pos, NA_SE_EV_KID_HORSE_SANDDUST);
            }
        }
    }

    curFrame = FUN_004d19ec(&self->skelAnime);
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.0f, curFrame,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
}

void func_80884194(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    FUN_0032d0f0(self, cue);
    self->cueId = 6;
    self->animIndex = ENHORSE_ANIM_GALLOP;
    FUN_0046bf8c(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex], 1.5f, 0.0f,
                 FUN_00240c08(&self->skelAnime, sAnimationHeaders[self->type][self->animIndex]), ANIMMODE_ONCE, -3.0f);
    func_8087C1C0(self);
}

void FUN_004a781c(EnHorse* self, PlayState* play, CsCmdActorCue* cue) {
    if (self->actor.unk_1D8 == 0) {
        ActorShape_Init(&self->actor.shape, 0.0f, NULL, 20.0f);
    }
    FUN_0032d0f0(self, cue);
    self->cutsceneAction = 8;
    FUN_0046bf8c(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0, 1.0f, 0.0f,
                 FUN_00240c08(&self->skelAnime, ENHORSE_ANIM_LINK_CHILD_00BDE0), ANIMMODE_ONCE, 0.0f);
    func_8087C1C0(self);
}

// FUN_0039c118 (0x39C118), mm's EnHorse_Destroy. MM3D first puts the horse's place in the save when the action is 2, 3
// or 7 to 16 (0x39C120 to 0x39C1AC). While ENHORSE_DRAW is set it copies unk_228 to unk_21C before it stops the sounds
// there (0x39C1BC to 0x39C1D8), with CopyVec3f: the game copies the floats through core registers. It frees the
// skeleton with FUN_001fd148 (0x39C1E4) and, for a horse of type 2, the face animations (0x39C1F8).
void FUN_0039c118(Actor* thisx, PlayState* play) {
    EnHorse* self = (EnHorse*)thisx;

    switch (self->action) {
        case 2:
        case ENHORSE_ACTION_FOLLOW_PLAYER:
        case ENHORSE_ACTION_MOUNTED_IDLE:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
        case 16:
            gCommonData.save.horsePos.x = self->actor.world.pos.x;
            gCommonData.save.horsePos.y = self->actor.world.pos.y;
            gCommonData.save.horsePos.z = self->actor.world.pos.z;
            gCommonData.save.horseYaw = self->actor.shape.rot.y;
            break;
    }

    if (self->stateFlags & ENHORSE_DRAW) {
        CopyVec3f(&self->unk_21C, &self->unk_228);
        AudioSfx_StopByPos(&self->unk_21C);
    }

    FUN_001fd148(&self->skelAnime);
    if (self->type == HORSE_TYPE_2) {
        FUN_001fdb54(&self->faceAnims);
    }

    Collider_DestroyCylinder(play, &self->collider1);
    Collider_DestroyCylinder(play, &self->collider2);
    Collider_DestroyJntSph(play, &self->colliderJntSph);
}
}
