/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Snowball/z_obj_snowball.c.
 * func_80B04350, with func_80B02EE4, func_80B03FF8 and func_80B04540 inlined. `this` is `self`. MM3D's: the wait
 * between two hits is 38 or 15 frames (0x581C18), and the cutscene is tested against 0 (0x5819F4). The two
 * unused pads are mm's (lines 434 and 527). */
#include "game/actors/Obj_Snowball/z_obj_snowball.h"

extern "C" {

#ifdef NON_MATCHING
// About 197 words off.
static void func_80B02EE4(ObjSnowball* self, PlayState* play) {
    Vec3f spAC;
    Vec3f spA0;
    Vec3f sp94;
    Vec3s* hitPos = &self->collider.elements[0].base.acDmgInfo.hitPos;
    s32 i;

    for (i = 0; i < 4; i++) {
        sp94.x = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->x;
        sp94.y = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->y;
        sp94.z = ((Rand_ZeroOne() * 14.0f) - 7.0f) + hitPos->z;

        spA0.x = (Rand_ZeroOne() - 0.5f) * 1.6f;
        spA0.y = -0.8f;
        spA0.z = (Rand_ZeroOne() - 0.5f) * 1.6f;

        spAC.x = spA0.x * -0.06f;
        spAC.y = spA0.y * -0.06f;
        spAC.z = spA0.z * -0.06f;

        FUN_004d7334(play, &sp94, &spA0, &spAC, &D_0068BE58, &D_0068BE5C, (s32)(Rand_ZeroOne() * 30.0f) + 15,
                     (s32)(Rand_ZeroOne() * 40.0f) + 30);
    }
}

static void func_80B03FF8(ObjSnowball* self, PlayState* play) {
    s32 pad;
    s16 rotY = self->actor.home.rot.y;
    ObjSnowballStruct2* sp18 = &D_0068BE7C[rotY];

    if (sp18->unk_04 != NULL) {
        sp18->unk_04(self, play);
    }

    Actor_PlaySfx(&self->actor, NA_SE_EV_SNOWBALL_BROKEN);

    if (rotY == 5) {
        Flags_SetSwitch(play, OBJSNOWBALL_GET_SWITCH_FLAG(&self->actor));
    }
}

static void func_80B04540(ObjSnowball* self, PlayState* play) {
    CutsceneManager_Queue(self->actor.csId, 1);
    self->actionFunc = func_80B0457C;
}

void func_80B04350(ObjSnowball* self, PlayState* play) {
    s32 pad;
    s32 flag = (self->collider.base.acFlags & AC_HIT) != 0;

    if (flag) {
        self->collider.base.acFlags &= ~AC_HIT;
    }

    if (flag && (self->unk_211 == 0) &&
        (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags &
         (0x80000000 | 0x4000 | 0x800 | 0x400 | 0x100 | 0x8))) {
        self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
        if (self->actor.home.rot.y == 1) {
            self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        }

        if (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x4000) {
            self->unk_20A = 1;
        } else {
            if (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x800) {
                self->unk_210 = 1;
            }
            self->unk_20A = 0;
        }

        if (self->actor.csId < 0) {
            func_80B03FF8(self, play);
            if (self->unk_20A == 0) {
                FUN_00445010(self, play);
            } else {
                FUN_004454e4(self, play);
            }
        } else {
            func_80B04540(self, play);
        }
        return;
    }

    if (flag &&
        !(self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & (0x10000 | 0x2000 | 0x1000 | 0x800 | 0x20))) {
        if (self->unk_209 <= 0) {
            func_80B02EE4(self, play);
            if (self->collider.elements[0].base.acHitElem->atDmgInfo.dmgFlags & 0x1000000) {
                self->unk_209 = 38;
            } else {
                self->unk_209 = 15;
            }
            Actor_PlaySfx(&self->actor, 0x1000244);
        }
    }

    if (self->unk_209 > 0) {
        self->unk_209--;
    }

    CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
    FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
}
#endif
}
