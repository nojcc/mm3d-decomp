/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Thiefbird/z_en_thiefbird.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d. */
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
}
