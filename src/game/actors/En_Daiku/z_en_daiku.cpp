/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku/z_en_daiku.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d (func_80943820 has no other
 * change), and MM3D's in func_809438F8: mm's
 * curFrame == endFrame is FUN_0022dc60(skel, animEndFrame, 2/3) (so mm's curFrame local is gone), the distance test
 * compares squares (mm's sqrtf(...) < 4.0f), and the talk offer needs the player to face the carpenter, within a range
 * and angle from sTalkRanges and sTalkAngles by type (100.0f and 10384.0f otherwise), where mm offers talk at 100.
 * func_809437C8 and func_80943BC0 are static (MM3D inlines them). sTalkRanges and sTalkAngles are placed at their
 * addresses (symbols/data.csv). */
#include "game/actors/En_Daiku/z_en_daiku.h"

extern "C" {

static const f32 sTalkRanges[] = { 100.0f, 70.0f, 70.0f, 100.0f };
static const f32 sTalkAngles[] = { 10384.0f, 16384.0f, 16384.0f, 10384.0f };

static void func_809437C8(EnDaiku* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL)) {
        if (!SubS_CopyPointFromPath(self->path, self->unk_25C, &self->unk_26C)) {
            Actor_Kill(&self->actor);
        }
    }
}

static void func_80943BC0(EnDaiku* self) {
    self->unk_28A = 1;
    self->actionFunc = func_80943BDC;
}

void func_809438F8(EnDaiku* self, PlayState* play) {
    s32 pad;
    s32 day = gCommonData.save.day - 1;
    s32 pad2;

    if (Player_GetMask(play) == PLAYER_MASK_KAFEIS_MASK) {
        if (self->unk_278 == ENDAIKU_PARAM_FF_1) {
            self->actor.textId = 0x2365;
        } else {
            self->actor.textId = 0x2366;
        }
    } else {
        self->unk_28C = (day * 4) + self->unk_278;
        self->actor.textId = sEnDaikuTextIds[self->unk_28C];
    }

    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        func_80943BC0(self);
        return;
    }

    if ((self->unk_278 == ENDAIKU_PARAM_FF_2) && FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        if (Rand_ZeroOne() < 0.5f) {
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_7);
        } else {
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_8);
        }
    }

    if (self->unk_278 == ENDAIKU_PARAM_FF_3) {
        f32 xzDist;
        f32 yawDiff;

        Math_ApproachF(&self->actor.world.pos.x, self->unk_26C.x, 0.5f,
                       fabsf(2.0f * Math_SinS(self->actor.world.rot.y)));
        Math_ApproachF(&self->actor.world.pos.z, self->unk_26C.z, 0.5f,
                       fabsf(2.0f * Math_CosS(self->actor.world.rot.y)));
        Math_SmoothStepToS(&self->actor.world.rot.y, self->unk_282, 1, 0x7D0, 0xA);

        xzDist = SQ(self->actor.world.pos.x - self->unk_26C.x) + SQ(self->actor.world.pos.z - self->unk_26C.z);
        yawDiff = fabsf(self->actor.world.rot.y - self->unk_282);
        if ((xzDist < SQ(4.0f)) && (self->path != NULL) && (yawDiff < 10.0f)) {
            self->unk_25C++;
            if (self->unk_25C >= self->path->count) {
                self->unk_25C = 0;
            }

            func_809437C8(self);
            self->unk_282 = Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_26C);
        }
    }

    if (self->unk_278 != ENDAIKU_PARAM_FF_0) {
        Player* player = GET_PLAYER(play);
        s16 angle = ABS_ALT((s16)(self->actor.yawTowardsPlayer - player->actor.shape.rot.y - 0x8000));
        f32 talkRange = 100.0f;
        f32 talkAngle = 10384.0f;

        self->unk_280 = self->actor.yawTowardsPlayer;
        if (self->unk_278 < sizeof(sTalkRanges) / sizeof(sTalkRanges[0])) {
            talkRange = sTalkRanges[self->unk_278];
            talkAngle = sTalkAngles[self->unk_278];
        }
        if (angle > talkAngle) {
            return;
        }
        Actor_OfferTalk(&self->actor, play, talkRange);
    }
}

void func_80943820(EnDaiku* self) {
    s32 day = gCommonData.save.day - 1;

    switch (self->unk_278) {
        case 0:
        case 1:
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_0);
            break;

        case 2:
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_7);
            break;

        case 3:
            EnDaiku_ChangeAnim(self, ENDAIKU_ANIM_6);
            break;

        default:
            break;
    }

    self->unk_28C = (day * 4) + self->unk_278;
    self->actor.textId = sEnDaikuTextIds[self->unk_28C];
    self->unk_280 = self->actor.shape.rot.y;
    self->unk_28A = 0;
    self->actionFunc = func_809438F8;
}
}
