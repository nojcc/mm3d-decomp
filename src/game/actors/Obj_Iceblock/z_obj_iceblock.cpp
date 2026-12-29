/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.c.
 * Function bodies unchanged but for `this`, which is `self` in C++ as in zeldaret/oot3d, and func_80A23F90's
 * threshold, computed once before its loop as ObjSkateblock's copy (func_80A21548) does.
 * ObjIceblock_Draw does not draw the cube's animated material (mm's AnimatedMat_Draw of sCubeSublimatingAirTexMat):
 * it runs extendedDrawFunc, then the inlined func_80A24AA8, which reads the floor entry's height through a pointer to
 * it. ObjIceBlock_AttemptSpawnCutscene's inlined func_80A25824 sets stateTimer 3 (mm: 2, 30 fps), and
 * func_80A2319C's offsets come from FUN_001f7488, the frame-scaled Rand_S16Offset. func_80A25994's
 * func_80A25A8C sets stateTimer 3 (mm: 2), and its unk_2B4 is at 0x384. func_80A2586C sets stateTimer 3 (mm: 2) and
 * its inlined func_80A25978 6 (mm: 4). func_80A24954 and func_80A25C70 are in z_obj_iceblock_2.cpp.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "game/actors/Obj_Iceblock/z_obj_iceblock.h"

extern "C" {

s32 FUN_0048e104(ObjIceblock* self) {
    s16 phi_v0;

    if (fabsf(self->dyna.pushForce) > 0.1f) {
        if (self->dyna.pushForce > 0.0f) {
            phi_v0 = self->dyna.yRotation + 0x2000;
        } else {
            phi_v0 = self->dyna.yRotation - 0x6000;
        }
        if (phi_v0 < -0x4000) {
            return 3;
        }
        if (phi_v0 < 0) {
            return 1;
        }
        if (phi_v0 < 0x4000) {
            return 2;
        }
        return 0;
    }
    return -1;
}

#ifdef NON_MATCHING
// 5 words off: the game stores the height and the velocity before it sets the flag; this interleaves them.
s32 func_80A23F90(ObjIceblock* self, PlayState* play) {
    self->unk_1B0 &= ~4;

    if (func_80A23D08(self, play)) {
        f32 phi_f2 = BGCHECK_Y_MIN;
        s32 ret = false;
        f32 temp_f12 = self->dyna.actor.world.pos.y - 10.0f;
        s32 i;
        ObjIceBlockUnkStruct2* ptr;

        for (i = 0; i < ARRAY_COUNT(self->unk_1F4); i++) {
            ptr = &self->unk_1F4[i];
            if ((temp_f12 < ptr->unk_04) && (phi_f2 < ptr->unk_04)) {
                phi_f2 = ptr->unk_04;
                ret = true;
            }
        }

        if (ret) {
            self->dyna.actor.world.pos.y = phi_f2;
            self->unk_1B0 |= 4;
            self->dyna.actor.velocity.y = 0.0f;
        }
        return ret;
    }
    return false;
}
#endif

static void func_80A24AA8(ObjIceblock* self, PlayState* play) {
    s32 i;
    f32 x;
    ObjIceblock* temp_v0;

    if (self->unk_1B0 & 4) {
        for (i = 0; i < ARRAY_COUNT(self->unk_1F4); i++) {
            ObjIceBlockUnkStruct2* ptr = &self->unk_1F4[i];

            temp_v0 = (ObjIceblock*)DynaPoly_GetActor(&play->colCtx, ((void)0, self->unk_1F4[i]).unk_08);
            if ((temp_v0 != NULL) && (temp_v0->dyna.actor.id == ACTOR_OBJ_ICEBLOCK)) {
                x = self->dyna.actor.world.pos.y - ptr->unk_04;

                if (fabsf(x) < 0.1f) {
                    temp_v0->unk_1B0 |= 2;
                }
            }
        }
    }
}

#ifdef NON_MATCHING
static void func_80A2319C(ObjIceblock* self, f32 arg1) {
    s32 i;
    s16 temp_s1 = Rand_Next() >> 0x10;
    s16 temp_s2 = Rand_Next() >> 0x10;
    ObjIceBlockUnkStruct* ptr;

    for (i = 0; i < ARRAY_COUNT(self->unk_1B4); i++) {
        ptr = &self->unk_1B4[i];
        temp_s1 += FUN_001f7488(2700, 10000);
        temp_s2 += FUN_001f7488(2700, 10000);
        ptr->unk_00 = temp_s1;
        ptr->unk_02 = temp_s2;
        ptr->unk_04 = ((Rand_ZeroOne() * 0.2f) + 0.9f) * arg1;
        ptr->unk_08 = ((Rand_ZeroOne() * 0.2f) + 0.9f) * arg1;
        ptr->unk_0C = ((Rand_ZeroOne() * 0.2f) + 0.9f) * arg1;
    }
}

static void func_80A25824(ObjIceblock* self) {
    self->actionFunc = func_80A2586C;
    self->stateTimer = 3;
    Actor_SetScale(&self->dyna.actor, 0.01f);
    func_80A2319C(self, self->dyna.actor.scale.x);
}

// 23 words off: the game copies self into r5 for the inlined func_80A25824 and func_80A2319C and keeps r4 for the
// entry pointer; armcc keeps self in r5 throughout (one instruction shorter).
void ObjIceBlock_AttemptSpawnCutscene(ObjIceblock* self, PlayState* play) {
    if (CutsceneManager_IsNext(self->dyna.actor.csId, 0)) {
        CutsceneManager_StartWithPlayerCs(self->dyna.actor.csId, &self->dyna.actor);
        self->extendedDrawFunc = func_80A26BF8;
        self->spawnCutsceneTimer = 80;
        func_80A25824(self);
    } else {
        CutsceneManager_Queue(self->dyna.actor.csId, 1);
    }
}

static s32 func_80A236D4(ObjIceblock* self, Vec3f* arg1) {
    f32 sp2C;
    f32 sp28;
    s16 sp26;
    s32 sp20;

    sp26 = Math_Vec3f_Yaw(&self->dyna.actor.world.pos, arg1);
    sp2C = Math_SinS(sp26) * self->dyna.actor.speed;
    sp2C = fabsf(sp2C) + 0.01f;

    sp28 = Math_CosS(sp26) * self->dyna.actor.speed;
    sp28 = fabsf(sp28) + 0.01f;

    sp20 = Math_StepToF(&self->dyna.actor.world.pos.x, arg1->x, sp2C);
    sp20 &= 1;
    sp20 &= Math_StepToF(&self->dyna.actor.world.pos.z, arg1->z, sp28);
    return sp20;
}

static void func_80A25A8C(ObjIceblock* self) {
    self->actionFunc = func_80A25AA8;
    self->stateTimer = 3;
}

// 3 words off: the iceberg's second position subtracts 30.0f kept in s0 from the height in s1; armcc swaps them.
void func_80A25994(ObjIceblock* self, PlayState* play) {
    s32 pad;
    Vec3f sp30;

    func_80A236D4(self, &self->dyna.actor.home.pos);
    if (self->stateTimer > 0) {
        self->stateTimer--;
        return;
    }

    if (self->dyna.actor.flags & ACTOR_FLAG_INSIDE_CULLING_VOLUME) {
        func_80A2339C(play, &self->dyna.actor.world.pos, self->dyna.actor.scale.x, 1.2f, 15);
        if (ICEBLOCK_GET_ICEBERG(&self->dyna.actor)) {
            CopyF32(&sp30.x, &self->dyna.actor.world.pos.x);
            sp30.y = self->dyna.actor.world.pos.y - 30.0f;
            CopyF32(&sp30.z, &self->dyna.actor.world.pos.z);
            func_80A2339C(play, &sp30, self->dyna.actor.scale.x, 1.2f, 10);
        }
    }

    if (ICEBLOCK_GET_ICEBERG(&self->dyna.actor)) {
        self->unk_2B4 = 0.1f;
    }

    func_80A25A8C(self);
    self->extendedDrawFunc = func_80A26B74;
}

static void func_80A25978(ObjIceblock* self) {
    self->actionFunc = func_80A25994;
    self->stateTimer = 6;
}

// 93 words off: the game spills self and play to the stack in the prologue and copies self into r6 for the inlined
// func_80A2319C; armcc keeps both in registers, which renumbers the rest.
void func_80A2586C(ObjIceblock* self, PlayState* play) {
    func_80A236D4(self, &self->dyna.actor.home.pos);

    if (self->stateTimer > 0) {
        self->stateTimer--;
        return;
    }

    if (Math_StepToF(&self->dyna.actor.scale.x, 0.1f, 0.02f)) {
        Actor_SetScale(&self->dyna.actor, 0.1f);
        if (ICEBLOCK_GET_ICEBERG(&self->dyna.actor)) {
            self->unk_2B4 = 0.05f;
        }
        func_80A25978(self);
    } else {
        Actor_SetScale(&self->dyna.actor, self->dyna.actor.scale.x);
        self->stateTimer = 3;
    }

    func_80A2319C(self, self->dyna.actor.scale.x);

    if (self->dyna.actor.flags & ACTOR_FLAG_INSIDE_CULLING_VOLUME) {
        func_80A2339C(play, &self->dyna.actor.world.pos, (self->dyna.actor.scale.x + 0.05f) * 0.6666666f, 1.0f, 3);
    }
}

static void func_80A2541C(ObjIceblock* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags2 &= ~PLAYER_STATE2_10;
    self->dyna.pushForce = 0.0f;
}

static void func_80A23690(ObjIceblock* self) {
    self->dyna.actor.velocity.y += self->dyna.actor.gravity;
    if (self->dyna.actor.velocity.y < self->dyna.actor.terminalVelocity) {
        self->dyna.actor.velocity.y = self->dyna.actor.terminalVelocity;
    }
    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y;
}

static void func_80A2491C(ObjIceblock* self) {
    Math_Vec3f_Copy(&self->dyna.actor.home.pos, &self->dyna.actor.world.pos);
    self->unk_278 = 0;
    self->unk_276 = self->unk_278;
}

// 28 words off: armcc inlines FUN_0048e104, which the game calls (in a file without it the function is 13 words off:
// the game copies self into r5 for the inlined func_80A2491C and sets func_80A23F90's arguments in the other order).
void func_80A25BBC(ObjIceblock* self, PlayState* play) {
    if (FUN_0048e104(self) != -1) {
        func_80A2541C(self, play);
    }
    func_80A23690(self);
    if (func_80A23F90(self, play)) {
        Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_BLOCK_BOUND);
    }
    if (func_80A24954(self, play)) {
        func_80A2491C(self);
        if (self->unk_2B0 == 3) {
            Actor_PlaySfx(&self->dyna.actor, NA_SE_EV_DIVE_INTO_WATER_L);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 7 words off: play and the inlined loop's counter are in each other's registers (r5 and r6).
void ObjIceblock_Draw(Actor* thisx, PlayState* play) {
    ObjIceblock* self = (ObjIceblock*)thisx;

    self->extendedDrawFunc(self, play);
    func_80A24AA8(self, play);
}
#endif

#ifdef NON_MATCHING
static void func_80A25BA0(ObjIceblock* self) {
    self->actionFunc = func_80A25BBC;
    self->dyna.actor.velocity.y = 0.0f;
}

static void func_80A25C5C(ObjIceblock* self) {
    self->actionFunc = func_80A25C70;
}

// 13 words off: the registers of func_80A23D08's arguments, and the game stores the position, yOffset and unk_248 in
// mm's order (0x2CF4DC), which armcc changes here.
void func_80A25AA8(ObjIceblock* self, PlayState* play) {
    f32 sp24;
    s32 temp = func_80A236D4(self, &self->dyna.actor.home.pos);

    if (self->stateTimer > 0) {
        self->stateTimer--;
        return;
    }

    if (temp) {
        sp24 = self->dyna.actor.scale.y * 300.0f;
        func_80A23D08(self, play);
        if (sp24 < (self->dyna.actor.world.pos.y - self->dyna.actor.floorHeight)) {
            func_80A25BA0(self);
        } else {
            func_80A25C5C(self);
        }

        self->dyna.actor.world.pos.y -= sp24;
        self->dyna.actor.shape.yOffset = 300.0f;
        self->unk_248.y += sp24;

        if (ICEBLOCK_GET_ICEBERG(&self->dyna.actor)) {
            self->collider.dim.yShift = -69;
        } else {
            self->collider.dim.yShift = 0;
        }
        self->unk_1B0 |= 0x100;
    }
}
#endif
}
