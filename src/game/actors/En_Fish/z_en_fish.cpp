/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Fish/z_en_fish.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: func_8091D660 is
 * static (MM3D inlines it) and changes animation 21 by index, and the swim timer comes from FUN_001f7488, MM3D's
 * frame-scaled Rand_S16Offset. func_8091D630 and func_8091DEE4 are static (MM3D inlines them); func_8091E5EC is
 * inlined in func_8091E128 and called out of line by func_8091DF68;
 * func_8091DEE4's D_8091FACC is placed at its address (symbols/data.csv), with func_8091E128 NON_MATCHING context for
 * it. func_8091E128 waits for unk_240 < 6 (mm's 4) and clamps playSpeed in one store. func_8091DD48 adds the two
 * sines the other way round (unk_244's first) and moves yOffset 2/3 as far a frame. func_8091EAF0 hides the fish
 * from unk_240 <= 90 (mm: 60) and inlines func_8091DA14 (with func_8091D944), func_8091EF30 and func_8091ECF4:
 * func_8091EF30 sets unk_240 23 and unk_279 15 (mm: 15, 10) and ORs the flags after the home position,
 * func_8091ECF4 sets unk_240 300 (mm: 200) and copies the home position after the yOffset store, and both clear
 * unk_24C straight after the animation change. FUN_00431518 is mm's EnFish_Draw by the draw slot of the actor's
 * profile (0x682AA0, whose id 0x16 is ACTOR_EN_FISH). It has no Gfx_SetupDL25_Opa and sets no primitive colour (mm's
 * D_8091FA94[unk_278]), and calls SkelAnime_DrawOpa with the actor's model matrix where mm calls
 * SkelAnime_DrawFlexOpa.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 * Not ported: EnFish_Init, which builds the skeleton's model through its virtual calls, and with it sJntSphInit,
 * sJntSphElementsInit and sInitChain (0x682A6C, 0x682A30, 0x682A7C); D_8091FADC and D_8091FAE8 (0x682A88, 0x682A94),
 * which follow those in the file's data, are left out with them. */
#include "game/actors/En_Fish/z_en_fish.h"

extern "C" {

static void func_8091D660(EnFish* self) {
    FUN_0046bf8c(&self->skelAnime, ENFISH_ANIM_SWIM, 1.0f, 0.0f, FUN_00240c0c(&self->skelAnime, ENFISH_ANIM_SWIM),
                 ANIMMODE_LOOP_INTERP, 2.0f);
}

static f32 func_8091D630(Vec3f* arg0, Vec3f* arg1) {
    return SQ(arg0->x - arg1->x) + SQ(arg0->z - arg1->z);
}

static void func_8091DEE4(EnFish* self) {
    static s16 D_8091FACC[] = { 85, 60, 45 };

    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_240 = FUN_001f7488(5, D_8091FACC[self->unk_278]);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unk_24C = 0.0f;
    self->unkFunc = func_8091DF68;
}

void func_8091E5EC(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unk_240 = FUN_001f7488(10, 30);
    self->updBgCheckInfoFlags = 0;
    self->unkFunc = func_8091E658;
}

#ifdef NON_MATCHING
// 4 words off: the game holds 5.0f in s4 and 2.0f in s3, armcc the reverse.
void func_8091DD48(EnFish* self) {
    self->actor.shape.yOffset += ((Math_SinS(self->unk_244) * 10.0f) + (Math_SinS(self->unk_246) * 5.0f)) * 2.0f / 3.0f;

    if (self->actor.shape.yOffset < -200.0f) {
        self->actor.shape.yOffset = -200.0f;
    } else if (self->actor.shape.yOffset > 200.0f) {
        self->actor.shape.yOffset = 200.0f;
    }
}
#endif

#ifdef NON_MATCHING
// Context: places D_8091FACC. About 40 words off and 1 long: armcc reloads actor.child after the unk_270 store where
// the game keeps it, stores playSpeed through a skelAnime+0x3C base, and swaps the registers of the z difference.
void func_8091E128(Actor* thisx, PlayState* play) {
    s32 pad;
    EnFish* self = (EnFish*)thisx;

    func_8091DD48(self);
    Math_SmoothStepToF(&thisx->speed, 1.8f, 0.08f, 0.4f, 0.0f);

    if ((func_8091D630(&thisx->world.pos, &thisx->home.pos) > SQ(80.0f)) || (self->unk_240 < 6)) {
        self->unk_270 = self->unk_264;
        self->unk_26A = Math_Vec3f_Yaw(&thisx->world.pos, &thisx->home.pos);
        self->unk_24C = 1.0f;
    } else if ((thisx->child != NULL) && (thisx != thisx->child)) {
        self->unk_270 = self->unk_264;
        self->unk_26A = Math_Vec3f_Yaw(&thisx->world.pos, &thisx->child->world.pos);
        self->unk_24C = 1.2f;
    } else {
        self->unk_270 >>= 2;
        self->unk_24C = 0.0f;
    }

    self->skelAnime.unk_3C.playSpeed = ((thisx->speed * 1.5f) + 0.8f > 4.0f) ? 4.0f : (thisx->speed * 1.5f) + 0.8f;

    if (self->unk_240 <= 0) {
        func_8091DEE4(self);
    } else if (thisx == thisx->child) {
        func_8091E5EC(self);
    } else if ((thisx->xzDistToPlayer < 60.0f) || (self->unk_276 > 0)) {
        func_8091E2E0(self);
    }
}
#endif

void func_8091E070(EnFish* self) {
    static s16 D_8091FAD4[] = { 20, 30, 40 };
    s16 phi_a1;

    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;

    if ((Rand_Next() % 4) == 0) {
        if (((Rand_Next() % 8) == 0) && (self->unk_278 != 0)) {
            phi_a1 = 80;
        } else {
            phi_a1 = 45;
        }
    } else {
        phi_a1 = D_8091FAD4[self->unk_278];
    }
    self->unk_240 = FUN_001f7488(15, phi_a1);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E128;
}

void func_8091E2E0(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->unk_240 = FUN_001f7488(10, 40);
    self->updBgCheckInfoFlags = 0;
    self->unk_26E = 400;
    self->unk_272 = 400;
    self->unk_268 = 0;
    self->unk_26C = 0;
    func_8091D660(self);
    self->unkFunc = func_8091E34C;
}

#ifdef NON_MATCHING
// 72 words off: register allocation (the game keeps play in r9 and the frame count in r6, and the sine sum in s17),
// the frame bits converted with vcvt.f32.s32 where armcc uses .u32, and the negative unk_270 branch laid out
// differently.
static Actor* func_8091D944(EnFish* self, PlayState* play) {
    f32 distSq;
    Actor* retActor = NULL;
    f32 minDistSq = FLT_MAX;
    Actor* actorIter = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;

    while (actorIter != NULL) {
        if ((actorIter->id == ACTOR_EN_FISH) && (actorIter->params == ENFISH_2) &&
            (actorIter->room == self->actor.room)) {
            distSq = Math3D_Vec3fDistSq(&actorIter->world.pos, &self->actor.world.pos);
            if (retActor == NULL) {
                retActor = actorIter;
                minDistSq = distSq;
            } else if (distSq < minDistSq) {
                minDistSq = distSq;
            }
        }
        actorIter = actorIter->next;
    }

    return retActor;
}

static bool func_8091DA14(EnFish* self, PlayState* play) {
    return (play->sceneNum == SCENE_LABO) && func_8091D944(self, play);
}

static void func_8091ECF4(EnFish* self) {
    self->actor.gravity = 0.0f;
    self->actor.terminalVelocity = 0.0f;
    self->actor.shape.yOffset = 0.0f;
    CopyF32(&self->actor.home.pos.x, &self->actor.world.pos.x);
    CopyF32(&self->actor.home.pos.y, &self->actor.world.pos.y);
    CopyF32(&self->actor.home.pos.z, &self->actor.world.pos.z);
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    self->unk_240 = 300;
    func_8091D660(self);
    self->unk_24C = 0.0f;
    self->unkFunc = func_8091ED70;
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4;
}

static void func_8091EF30(EnFish* self) {
    self->actor.gravity = -2.0f;
    self->actor.terminalVelocity = -10.0f;
    self->actor.shape.yOffset = 0.0f;
    if (self->actor.velocity.y < -1.0f) {
        self->actor.velocity.y = -1.0f;
    }
    CopyF32(&self->actor.home.pos.x, &self->actor.world.pos.x);
    self->actor.home.pos.y = self->actor.world.pos.y - 20.0f;
    CopyF32(&self->actor.home.pos.z, &self->actor.world.pos.z);
    self->actor.flags |= ACTOR_FLAG_UPDATE_CULLING_DISABLED;
    func_8091D660(self);
    self->unk_24C = 0.0f;
    self->unk_240 = 23;
    self->unk_279 = 15;
    self->unkFunc = func_8091EFE8;
    self->updBgCheckInfoFlags = UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4;
}

void func_8091EAF0(Actor* thisx, PlayState* play) {
    EnFish* self = (EnFish*)thisx;
    s32 sp40 = play->frames;
    s16 phi_v1;

    Math_SmoothStepToF(&self->actor.speed, Rand_ZeroOne() * 0.2f, 0.1f, 0.1f, 0.0f);
    phi_v1 = TRUNCF_BINANG(((((sp40 >> 5) & 2) | ((sp40 >> 2) & 1)) << 0xB) * 0.3f);
    if (sp40 & 4) {
        phi_v1 *= -1;
    }
    self->unk_268 = phi_v1;
    self->unk_26E = 0xA6B;
    self->unk_26C = 0x4000;
    self->unk_272 = 0x29B;
    self->unk_270 = ((Math_SinS(self->unk_244) * 1333.0f) + (Math_SinS(self->unk_246) * 667.0f)) * Rand_ZeroOne();

    if (self->unk_270 >= 0) {
        self->unk_26A = BINANG_ADD(self->actor.world.rot.y, 0x4000);
    } else {
        self->unk_26A = BINANG_SUB(self->actor.world.rot.y, 0x4000);
        self->unk_270 = -self->unk_270;
    }

    if (self->unk_240 <= 0) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->unk_240 <= 90) {
        if (sp40 & 4) {
            self->actor.draw = FUN_00431518;
        } else {
            self->actor.draw = NULL;
        }
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER) {
        if (func_8091DA14(self, play)) {
            func_8091EF30(self);
        } else {
            func_8091ECF4(self);
        }
    } else if (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
        func_8091E9A4(self);
    }
}
#endif

void FUN_00431518(Actor* thisx, PlayState* play) {
    EnFish* self = (EnFish*)thisx;

    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, thisx, 0);
}
}
