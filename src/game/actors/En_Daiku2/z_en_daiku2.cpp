/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and the distance func_80BE64C0
 * looks for a bomb within, 360 in MM3D (mm's 240, 1.5 times as far). func_80BE6D40 compares the squared distance with
 * 4.0f squared where mm compares its sqrtf with 4.0f; MM3D inlines func_80BE61D0 and func_80BE6EB0 (static here). */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

s32 func_80BE64C0(EnDaiku2* self, PlayState* play) {
    EnBom* bomb;
    Vec3f sp30;

    Math_Vec3f_Copy(&sp30, &self->actor.world.pos);
    Math_Vec3f_Copy(&self->actor.world.pos, &self->actor.home.pos);
    bomb = (EnBom*)Actor_FindNearby(play, &self->actor, -1, ACTORCAT_EXPLOSIVES, BREG(7) + 360.0f);
    Math_Vec3f_Copy(&self->actor.world.pos, &sp30);
    if ((self->switchFlag > SWITCH_FLAG_NONE) && !Flags_GetSwitch(play, self->switchFlag) && (bomb != NULL) &&
        (bomb->actor.id == ACTOR_EN_BOM)) {
        if (!bomb->isPowderKeg) {
            self->actor.textId = 0x32D3;
        } else {
            self->actor.textId = 0x32D4;
        }

        return true;
    }

    return false;
}

void func_80BE6BC0(EnDaiku2* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.yawTowardsPlayer, 1, 0xBB8, 0);
    if ((Message_GetState(&play->msgCtx) == TEXT_STATE_EVENT) && Message_ShouldAdvance(play)) {
        s32 day = gCommonData.save.day - 1;

        Message_CloseTextbox(play);

        if (self->unk_288 == 2) {
            self->actionFunc = func_80BE6D40;
        } else if (self->unk_288 == 3) {
            self->actionFunc = func_80BE6EF0;
        } else if ((self->unk_28A == 0) || (self->unk_28A == 2)) {
            self->unk_28A++;
            Message_ContinueTextbox(play, sEnDaiku2TextIds[self->unk_28A]);
        } else {
            switch (day) {
                case 0:
                    SET_WEEKEVENTREG(WEEKEVENTREG_64_02);
                    break;

                case 1:
                    SET_WEEKEVENTREG(WEEKEVENTREG_64_04);
                    break;

                default:
                    break;
            }
            func_80BE65B4(self, play);
        }
    }
}

static void func_80BE61D0(EnDaiku2* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL)) {
        if (!SubS_CopyPointFromPath(self->path, self->unk_25C, &self->unk_268)) {
            Actor_Kill(&self->actor);
        }
    }
}

static void func_80BE6EB0(EnDaiku2* self) {
    EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_2);
    self->unk_274 = 0;
    self->unk_288 = 3;
    self->actionFunc = func_80BE6EF0;
}

void func_80BE6D40(EnDaiku2* self, PlayState* play) {
    s32 pad[3];
    s16 sp3A = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_268);

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BE6BC0;
        return;
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, sp3A, 1, 0x7D0, 0xA);
    Math_ApproachF(&self->actor.world.pos.x, self->unk_268.x, 0.5f, fabsf(Math_SinS(self->actor.world.rot.y) * 6.0f));
    Math_ApproachF(&self->actor.world.pos.z, self->unk_268.z, 0.5f, fabsf(Math_CosS(self->actor.world.rot.y) * 6.0f));

    if ((SQ(self->actor.world.pos.x - self->unk_268.x) + SQ(self->actor.world.pos.z - self->unk_268.z) < SQ(4.0f)) &&
        (self->path != NULL)) {
        self->unk_25C++;
        if (self->unk_25C >= self->path->count) {
            func_80BE6EB0(self);
            return;
        }
        func_80BE61D0(self);
    }
    Actor_OfferTalk(&self->actor, play, 80.0f);
}

#ifdef NON_MATCHING
// 34 words off: armcc gives the effect loop's eleven field pointers the same registers in a different order (best
// statement order found, 15 off). MM3D steps unk_28 by 171 and 203 (mm's 0x100 and 0x130, times 2/3) and drops
// mm's Actor_SetFocus call.
static void func_80BE7600(EnDaiku2* self, PlayState* play) {
    s32 i;
    EnDaiku2Effect* effect = self->effects;

    for (i = 0; i < ARRAY_COUNT(self->effects); i++, effect++) {
        if (effect->isEnabled) {
            effect->unk_04.x += effect->unk_10.x;
            effect->unk_28.x += 171;
            effect->unk_28.z += 203;
            effect->unk_04.y += effect->unk_10.y;
            effect->unk_04.z += effect->unk_10.z;
            effect->unk_10.y += effect->unk_1C.y;
            if (effect->unk_34 != 0) {
                effect->unk_34 -= 1;
            } else {
                effect->isEnabled = false;
            }
        }
    }
}

void EnDaiku2_Update(Actor* thisx, PlayState* play) {
    EnDaiku2* self = (EnDaiku2*)thisx;
    s32 pad;

    FUN_004cfab0(&self->skelAnime);
    self->actionFunc(self, play);
    self->actor.shape.rot.y = self->actor.world.rot.y;
    Actor_MoveWithGravity(&self->actor);
    Math_ApproachF(&self->unk_260, self->unk_264, 0.3f, 2.0f);
    Actor_UpdateBgCheckInfo(play, &self->actor, 20.0f, 20.0f, 50.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_8 |
                                UPDBGCHECKINFO_FLAG_10);
    Collider_UpdateCylinder(&self->actor, &self->collider);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
    func_80BE7600(self, play);
}
#endif
}
