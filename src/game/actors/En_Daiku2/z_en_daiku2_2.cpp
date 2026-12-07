/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Daiku2/z_en_daiku2.c: func_80BE6EF0,
 * which MM3D builds calling func_80BE64C0 (z_en_daiku2.cpp) out of line. Body as mm's but for `this`, which is `self`
 * in C++ as in zeldaret/oot3d. MM3D's end-of-animation check is FUN_0022dc60(skel, animEndFrame, 2/3), the distance
 * test compares squares (mm's sqrtf(...) < 4.0f), and sp40 and var are declared in the else-if block that uses them;
 * func_80BE61D0 and func_80BE71A0 are static (MM3D inlines them). */
#include "game/actors/En_Daiku2/z_en_daiku2.h"

extern "C" {

static void func_80BE61D0(EnDaiku2* self) {
    if ((self->pathIndex != PATH_INDEX_NONE) && (self->path != NULL)) {
        if (!SubS_CopyPointFromPath(self->path, self->unk_25C, &self->unk_268)) {
            Actor_Kill(&self->actor);
        }
    }
}

static void func_80BE71A0(EnDaiku2* self) {
    EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_9);
    self->actionFunc = func_80BE71D8;
}

void func_80BE6EF0(EnDaiku2* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actionFunc = func_80BE6BC0;
        return;
    }

    Math_SmoothStepToS(&self->actor.world.rot.y, self->actor.home.rot.y, 1, 0xBB8, 0);
    if (FUN_0022dc60(&self->skelAnime, self->animEndFrame, 2.0f / 3)) {
        self->unk_274 = 1;
    }

    if (self->unk_274 != 0) {
        Math_SmoothStepToS(&self->actor.world.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->unk_268), 1, 0x7D0,
                           0xA);
        Math_ApproachF(&self->actor.world.pos.x, self->unk_268.x, 0.5f,
                       fabsf(Math_SinS(self->actor.world.rot.y) * 4.0f));
        Math_ApproachF(&self->actor.world.pos.z, self->unk_268.z, 0.5f,
                       fabsf(Math_CosS(self->actor.world.rot.y) * 4.0f));
        if ((SQ(self->actor.world.pos.x - self->unk_268.x) + SQ(self->actor.world.pos.z - self->unk_268.z) <
             SQ(4.0f)) &&
            (self->path != NULL)) {
            if (!func_80BE64C0(self, play)) {
                if (self->animIndex != ENDAIKU2_ANIM_3) {
                    EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_3);
                }

                if ((self->switchFlag > SWITCH_FLAG_NONE) && Flags_GetSwitch(play, self->switchFlag)) {
                    self->unk_28A = 5;
                    if (self->animIndex != ENDAIKU2_ANIM_10) {
                        EnDaiku2_ChangeAnim(self, ENDAIKU2_ANIM_10);
                    }
                    func_80BE65B4(self, play);
                    return;
                }

                self->unk_25C--;
                if (self->unk_25C < 0) {
                    self->unk_25C = 0;
                    func_80BE71A0(self);
                    return;
                }
                func_80BE61D0(self);
            }
        } else if (func_80BE64C0(self, play)) {
            Vec3f sp40;
            s16 var;

            Math_Vec3f_Copy(&sp40, &self->unk_268);
            var = self->unk_25C;
            self->unk_25C++;
            if (self->unk_25C < self->path->count) {
                func_80BE61D0(self);
                func_80BE6CFC(self);
                return;
            }
            self->unk_25C = var;
            Math_Vec3f_Copy(&self->unk_268, &sp40);
        }
    }
    Actor_OfferTalk(&self->actor, play, 80.0f);
}
}
