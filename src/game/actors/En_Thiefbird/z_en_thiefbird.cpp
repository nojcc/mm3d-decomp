/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d.
 * func_80C124B0 calls Actor_WorldYawTowardPoint, Actor_WorldPitchTowardPoint and Actor_WorldDistXYZToPoint as
 * FUN_004e81c4, FUN_004e81bc and FUN_004f8534 (their candidates); func_80C126A8 is static (MM3D inlines it).
 * func_80C10984 scales each feather's lifetime by 3/2, rounded, for 30 frames a second.
 * func_80C11DF0 waits for the animation to finish and for unk_18E to reach 15, then counts it down and
 * kills the bird at 0. func_800B3030's last argument is 11.
 */
#include "game/actors/En_Thiefbird/z_en_thiefbird.h"

extern "C" {

static s16 D_80C13664[] = {
    ITEM00_ARROWS_10, ITEM00_BOMBS_B, ITEM00_RUPEE_GREEN, ITEM00_RUPEE_BLUE, ITEM00_RUPEE_RED, ITEM00_RUPEE_PURPLE,
};

void func_80C11338(EnThiefbird* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    EnItem00* item = NULL;
    f32 phi_f20 = 5000.0f;
    s32 i;
    f32 temp_f0;

    self->unk_3EC = NULL;

    do {
        item = (EnItem00*)SubS_FindActor(play, &item->actor, ACTORCAT_MISC, ACTOR_EN_ITEM00);
        if (item != NULL) {
            if (item->unk152 > 0) {
                if (Actor_WorldDistXZToActor(&player->actor, &item->actor) > 10.0f) {
                    for (i = 0; i < ARRAY_COUNT(D_80C13664); i++) {
                        if (item->actor.params == D_80C13664[i]) {
                            break;
                        }
                    }

                    if (i != ARRAY_COUNT(D_80C13664)) {
                        temp_f0 = Actor_WorldDistXYZToActor(&self->actor, &item->actor);
                        if (temp_f0 < phi_f20) {
                            self->unk_3EC = item;
                            phi_f20 = temp_f0;
                        }
                    }
                }
            }
            item = (EnItem00*)item->actor.next;
        }
    } while (item != NULL);
}

void func_80C126D8(EnThiefbird* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
    Math_ApproachS(&self->actor.shape.rot.x, 0x3000, 6, 0x1000);
    if (self->actor.playerHeightRel > 100.0f) {
        Actor_Kill(&self->actor);
    }
}
void func_80C127F4(EnThiefbird* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s16 temp_v0;
    f32 temp_f0;

    SkelAnime_Update(&self->skelAnime);
    if ((self->unk_3EC != NULL) && ((self->unk_3EC->actor.update == NULL) || (self->unk_3EC->unk152 == 0) ||
                                    (Actor_WorldDistXZToActor(&player->actor, &self->unk_3EC->actor) <= 10.0f))) {
        self->unk_3EC = NULL;
    }

    if (self->unk_190 == -0x3800) {
        if (Math_ScaledStepToS(&self->unk_194, self->unk_190, 0xE00)) {
            self->unk_190 = 0;
        }
    } else {
        Math_ScaledStepToS(&self->unk_194, 0, 0x200);
    }

    if (self->unk_3EC == NULL) {
        func_80C11338(self, play);
    }

    if (self->unk_3EC != NULL) {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.wallYaw, 3, 0x2000, 0x100);
        } else {
            Math_SmoothStepToS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, &self->unk_3EC->actor),
                               3, 0x2000, 0x100);
        }
        temp_v0 = Math_Vec3f_Pitch(&self->bodyPartsPos[EN_THIEFBIRD_BODYPART_9], &self->unk_3EC->actor.world.pos);
        temp_v0 = CLAMP(temp_v0, -0x3000, 0x3000);
        Math_SmoothStepToS(&self->actor.shape.rot.x, temp_v0, 4, 0x800, 0x80);
        temp_f0 = FUN_004f8534(&self->unk_3EC->actor, &self->bodyPartsPos[EN_THIEFBIRD_BODYPART_9]);
        self->actor.speed = (0.02f * (2.0f / 3) * temp_f0) + 2.0f * 2 / 3;
        self->actor.speed = CLAMP_MAX(self->actor.speed, 4.0f * 2 / 3);
        if ((self->unk_3EC->actor.speed <= 0.0f) && (temp_f0 < 40.0f)) {
            s32 i;

            self->unk_3EC->unk152 = 0;
            for (i = 0; i < ARRAY_COUNT(D_80C13664); i++) {
                if (D_80C13664[i] == self->unk_3EC->actor.params) {
                    self->unk_196[i]++;
                    break;
                }
            }
            self->unk_3EC = NULL;
            self->unk_194 = 0x100;
            self->unk_190 = -0x3800;
        }
    } else {
        self->actor.speed = 4.0f * 2 / 3;
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
            Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.wallYaw, 6, 0x1000, 0x100);
        } else {
            Math_SmoothStepToS(&self->actor.shape.rot.y, (s16)(self->actor.yawTowardsPlayer + 0x8000), 6, 0x1000,
                               0x100);
        }

        Math_SmoothStepToS(&self->actor.shape.rot.x, -0x800, 4, 0x800, 0x80);
        if (self->unk_194 == 0) {
            self->actor.flags &= ~ACTOR_FLAG_UPDATE_CULLING_DISABLED;
            func_80C11538(self);
        }
    }
}

static void func_80C126A8(EnThiefbird* self) {
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    self->collider.base.acFlags &= ~AC_ON;
    self->actionFunc = func_80C126D8;
}

void func_80C124B0(EnThiefbird* self, PlayState* play) {
    Actor* temp_v0;
    s16 temp_v1;

    SkelAnime_Update(&self->skelAnime);

    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->unk_192 = self->actor.wallYaw;
    } else {
        self->unk_192 = FUN_004e81c4(&self->actor, &D_80C13920);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->unk_192, 6, 0x1000, 0x100);
    Math_SmoothStepToS(&self->actor.shape.rot.x, FUN_004e81bc(&self->actor, &D_80C13920), 6, 0x1000, 0x100);

    temp_v0 = func_800BC270(play, &self->actor, 80.0f, 0x138B0);
    if (temp_v0 != NULL) {
        temp_v1 = temp_v0->world.rot.x - FUN_004e81bc(temp_v0, &self->actor.focus.pos);
        if (ABS_ALT(temp_v1) < 0x1800) {
            if (temp_v1 > 0) {
                self->unk_3E0 = 25.0f;
            } else {
                self->unk_3E0 = -25.0f;
            }
        }
    }

    if (!Math_StepToF(&self->unk_3E0, 0.0f, 5.0f)) {
        self->actor.world.pos.x +=
            self->unk_3E0 * Math_SinS(self->actor.shape.rot.x) * Math_SinS(self->actor.shape.rot.y);
        self->actor.world.pos.y += self->unk_3E0 * Math_CosS(self->actor.shape.rot.x);
        self->actor.world.pos.x +=
            self->unk_3E0 * Math_SinS(self->actor.shape.rot.x) * Math_CosS(self->actor.shape.rot.y);
    }

    if (FUN_004f8534(&self->actor, &D_80C13920) < 1000.0f) {
        func_80C126A8(self);
    }
}

void func_80C10984(EnThiefbird* self, s32 arg1) {
    s32 i;
    EnThiefbirdUnkStruct* ptr = &self->unk_3F0[0];

    for (i = 0; i < ARRAY_COUNT(self->unk_3F0); i++, ptr++) {
        if (ptr->unk_22 == 0) {
            ptr->unk_22 = ((s32)Rand_ZeroFloat(20.0f) + 40) * 3.0f / 2.0f + 0.5f;
            ptr->unk_00.x = Rand_CenteredFloat(30.0f) + self->actor.focus.pos.x;
            ptr->unk_00.y = Rand_CenteredFloat(30.0f) + self->actor.focus.pos.y;
            ptr->unk_00.z = Rand_CenteredFloat(30.0f) + self->actor.focus.pos.z;
            ptr->unk_0C.x = Rand_CenteredFloat(5.0f);
            ptr->unk_0C.y = Rand_ZeroOne() + 2.0f;
            ptr->unk_0C.z = Rand_CenteredFloat(5.0f);
            ptr->unk_1C = Rand_ZeroFloat(1000.0f);
            ptr->unk_18 = (Rand_ZeroFloat(20.0f) + 40.0f) * 0.0001f;
            ptr->unk_1E = (s32)Rand_Next() >> 0x10;
            arg1--;
            if (arg1 == 0) {
                break;
            }
        }
    }
}

void func_80C12378(EnThiefbird* self, PlayState* play) {
    if (self->unk_18E != 0) {
        self->unk_18E--;
    }

    SkelAnime_Update(&self->skelAnime);
    if (self->actor.bgCheckFlags & BGCHECKFLAG_WALL) {
        self->unk_192 = self->actor.wallYaw;
    } else {
        self->unk_192 = BINANG_ROT180(self->actor.yawTowardsPlayer);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->unk_192, 6, 0x1000, 0x100);
    Math_SmoothStepToS(&self->actor.shape.rot.x, self->unk_190, 5, 0x100, 0x10);

    if (self->unk_18E == 0) {
        func_80C11538(self);
    }
}

#ifdef NON_MATCHING
// 3 words off, the same length. The zero for the effect call is materialized in r6 and the loop index copies it;
// armcc does that the other way around.
void func_80C11DF0(EnThiefbird* self, PlayState* play) {
    s32 i;
    s32 j;

    if (SkelAnime_Update(&self->skelAnime)) {
        if (self->unk_18E == 15) {
            for (i = 0; i < EN_THIEFBIRD_BODYPART_MAX; i++) {
                func_800B3030(play, &self->bodyPartsPos[i], &gZeroVec3f, &gZeroVec3f, 0x8C, 0, 0, 11);
            }
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 11, NA_SE_EN_EXTINCT);
            Item_DropCollectible(play, &self->actor.world.pos, ITEM00_RUPEE_HUGE);
            for (i = 0; i < ARRAY_COUNT(D_80C13664); i++) {
                for (j = 0; j < self->unk_196[i]; j++) {
                    Item_DropCollectible(play, &self->actor.world.pos, D_80C13664[i]);
                }
            }
        }
        self->unk_18E--;
        if (self->unk_18E == 0) {
            Actor_Kill(&self->actor);
        }
    }
}
#endif
}
