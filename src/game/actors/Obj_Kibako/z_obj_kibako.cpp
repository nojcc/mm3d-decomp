/*
 * From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_Obj_Kibako/z_obj_kibako.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's edits:
 * - The data block is mm's: sObjectIds, sKakeraDisplayLists and sDisplayLists (model indices in MM3D: the fragments'
 *   and the crate's), sCylinderInit (MM3D's AC damage flags are 0xF7CFFFFF, mm's 0x058BC79C) and sInitChain.
 *   mm's spin statics D_80927380..D_8092738C are the play state's (kibakoRotXTarget..kibakoRotY, 0xCDA8), reached
 *   through the play state the crate keeps.
 * - ObjKibako_Init clears the model, keeps the play state, kills the crate when objectSlot < 0 (mm: objectSlot <=
 *   OBJECT_SLOT_NONE) and also unless csId's bit 0, WEEKEVENTREG_73_10 or WEEKEVENTREG_85_02 is set, and sets bit 3
 *   of the actor's unk_020[0].
 * - ObjKibako_Destroy frees the skeleton (bank 1) or the model (bank 0).
 * - func_80926B54 builds the skeleton (bank 1, FUN_0050f448, then starts animation 2 and keeps its last frame) or the
 *   model (bank 0, FUN_001f4fec) once the object is loaded.
 * - ObjKibako_Idle sets gravity -1.5 when picked up and plays sfx 0x1000079; a hit whose dmgFlags are mm's
 *   0x058BC79C breaks the crate, any other is passed to FUN_00512adc and cleared; a crate a Bomber can hide in stops
 *   when it rests on the ground, and offers itself to pick up only at the end of animation 2 (bank 1); bank 1 then
 *   plays animations 0 and 1 while isOccupied, 2 otherwise.
 * - ObjKibako_Held's thrown setup sets gravity -1.5 and a 120-frame timer (mm: 80); ObjKibako_Thrown steps the spin
 *   at 30 frames a second (STEP_30FPS) and sets OC through FUN_002130a4.
 * - ObjKibako_Update sets the shadow FUN_003f0940 (mm: ActorShadow_DrawSquare); ObjKibako_Draw draws the model, or
 *   the skeleton with SkelAnime_DrawOpa, with the actor's matrix modelMtx.
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/Obj_Kibako/z_obj_kibako.h"

// MM3D steps the spin at 30 frames a second: 2/3 of mm's step, rounded.
#define STEP_30FPS(x) (((x) > 0) ? (s32)((x) * 2.0f / 3.0f + 0.5f) : (s32)((x) * 2.0f / 3.0f - 0.5f))

extern "C" {

static s16 sObjectIds[] = { GAMEPLAY_DANGEON_KEEP, OBJECT_KIBAKO };

static s32 sKakeraDisplayLists[] = { 4, 0 };

static s32 sDisplayLists[] = { 5, 1 };

static ColliderCylinderInit sCylinderInit = {
    {
        COL_MATERIAL_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_ALL,
        OC2_TYPE_2,
        COLSHAPE_CYLINDER,
    },
    {
        ELEM_MATERIAL_UNK0,
        { 0x00400000, 0x00, 0x02 },
        { 0xF7CFFFFF, 0x00, 0x00 },
        ATELEM_ON | ATELEM_SFX_NONE,
        ACELEM_ON,
        OCELEM_ON,
    },
    { 15, 30, 0, { 0, 0, 0 } },
};

static InitChainEntry sInitChain[] = {
    ICHAIN_F32_DIV1000(gravity, -1500, ICHAIN_CONTINUE),
    ICHAIN_F32_DIV1000(terminalVelocity, -18000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 60, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 60, ICHAIN_STOP),
};

#ifdef NON_MATCHING
// 7 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjKibako_Init(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjKibako* self = (ObjKibako*)thisx;
    s32 objectIndex;

    objectIndex = KIBAKO_BANK_INDEX(thisx);
    Actor_ProcessInitChain(thisx, sInitChain);
    Actor_SetScale(thisx, 0.15f);
    if (objectIndex == 0) {
        self->actor.cullingVolumeDistance = 4000.0f;
    } else {
        self->actor.cullingVolumeDistance = 800.0f;
    }
    self->model = NULL;
    self->play = play;
    Collider_InitCylinder(play, &self->collider);
    Collider_SetCylinder(play, &self->collider, thisx, &sCylinderInit);
    Collider_UpdateCylinder(thisx, &self->collider);
    self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    self->objectSlot = Object_GetSlot(&play->objectCtx, sObjectIds[objectIndex]);
    if ((self->objectSlot < 0) || (!(self->actor.csId & 1) && !CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) &&
                                   !CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02))) {
        Actor_Kill(thisx);
        return;
    }
    self->unk199 = self->actor.room;
    self->actionFunc = func_80926B54;
    self->actor.unk_020[0] |= 8;
}
#endif

#ifdef NON_MATCHING
// 3 words off: the game inlines Collider_DestroyCylinder to its return value (mov r0, #1); here it is a call, and the
// two frees' arguments load in the other order.
void ObjKibako_Destroy(Actor* thisx, PlayState* play2) {
    PlayState* play = play2;
    ObjKibako* self = (ObjKibako*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    if (!KIBAKO_BANK_INDEX(&self->actor)) {
        FUN_004d196c(self, &self->model, NULL);
    } else {
        FUN_001fd148(&self->skelAnime);
    }
}

// 39 words off: register allocation (the loop's angle, i and the bank index), and the game keeps the twelve fragments'
// constants in s16..s24.
void ObjKibako_AirBreak(ObjKibako* self, PlayState* play) {
    s16 angle;
    s32 i;
    Vec3f* worldPos = &self->actor.world.pos;
    Vec3f pos;
    Vec3f velocity;

    for (i = 0, angle = 0; i < 12; i++, angle += 0x4E20) {
        f32 sn = Math_SinS(angle);
        f32 cs = Math_CosS(angle);
        f32 temp_rand;
        s16 phi_s0;

        pos.x = sn * 16.0f;
        pos.y = (Rand_ZeroOne() * 5.0f) + 2.0f;
        pos.z = cs * 16.0f;
        velocity.x = pos.x * 0.2f;
        velocity.y = (Rand_ZeroOne() * 6.0f) + 2.0f;
        velocity.z = pos.z * 0.2f;
        pos.x += worldPos->x;
        pos.y += worldPos->y;
        pos.z += worldPos->z;
        temp_rand = Rand_ZeroOne();
        if (temp_rand < 0.1f) {
            phi_s0 = 0x60;
        } else if (temp_rand < 0.7f) {
            phi_s0 = 0x40;
        } else {
            phi_s0 = 0x20;
        }

        EffectSsKakera_Spawn(play, &pos, &velocity, worldPos, -200, phi_s0, 20, 0, 0, (Rand_ZeroOne() * 38.0f) + 10.0f,
                             0, 0, 60, -1, sObjectIds[KIBAKO_BANK_INDEX(&self->actor)],
                             sKakeraDisplayLists[KIBAKO_BANK_INDEX(&self->actor)]);
    }

    func_800BBFB0(play, worldPos, 40.0f, 3, 0x32, 0x8C, 1);
    func_800BBFB0(play, worldPos, 40.0f, 2, 0x14, 0x50, 1);
}

// 37 words off: register allocation in both loops; the ripple's x and z are core-register copies (CopyF32).
void ObjKibako_WaterBreak(ObjKibako* self, PlayState* play) {
    s16 angle;
    s32 i;
    Vec3f* worldPos = &self->actor.world.pos;
    Vec3f pos;
    Vec3f velocity;

    pos.y = worldPos->y + self->actor.depthInWater;
    for (angle = 0, i = 0; i < 5; i++, angle += 0x3333) {
        pos.x = worldPos->x + (Math_SinS(((s32)(Rand_ZeroOne() * 6000.0f)) + angle) * 15.0f);
        pos.z = worldPos->z + (Math_CosS(((s32)(Rand_ZeroOne() * 6000.0f)) + angle) * 15.0f);
        EffectSsGSplash_Spawn(play, &pos, NULL, NULL, 0, 350);
    }
    CopyF32(&pos.x, &worldPos->x);
    CopyF32(&pos.z, &worldPos->z);
    EffectSsGRipple_Spawn(play, &pos, 200, 600, 0);

    for (i = 0, angle = 0; i < 12; i++, angle += 0x4E20) {
        f32 sn = Math_SinS(angle);
        f32 cs = Math_CosS(angle);
        f32 temp_rand;
        s16 phi_s0;

        pos.x = sn * 16.0f;
        pos.y = (Rand_ZeroOne() * 5.0f) + 2.0f;
        pos.z = cs * 16.0f;
        velocity.x = pos.x * 0.18f;
        velocity.y = (Rand_ZeroOne() * 4.0f) + 2.0f;
        velocity.z = pos.z * 0.18f;
        pos.x += worldPos->x;
        pos.y += worldPos->y;
        pos.z += worldPos->z;
        temp_rand = Rand_ZeroOne();
        phi_s0 = (temp_rand < 0.2f) ? 0x40 : 0x20;

        EffectSsKakera_Spawn(play, &pos, &velocity, worldPos, -180, phi_s0, 50, 5, 0, (Rand_ZeroOne() * 35.0f) + 10.0f,
                             0, 0, 70, -1, sObjectIds[KIBAKO_BANK_INDEX(&self->actor)],
                             sKakeraDisplayLists[KIBAKO_BANK_INDEX(&self->actor)]);
    }
}
#endif

void FUN_002ae894(ObjKibako* self) {
    self->actionFunc = ObjKibako_Idle;
}

#ifdef NON_MATCHING
// 37 words off: the game reads the bank index once with ldrh/lsrs for both the test and the index, and keeps one
// register fewer.
void func_80926B54(ObjKibako* self, PlayState* play) {
    Actor_MoveWithGravity(&self->actor);
    Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
    if (Object_IsLoaded(&play->objectCtx, self->objectSlot)) {
        self->actor.draw = ObjKibako_Draw;
        self->actor.objectSlot = self->objectSlot;
        FUN_002ae894(self);
        if (KIBAKO_BANK_INDEX(&self->actor)) {
            FUN_0050f448(&self->actor, play, &self->skelAnime, sDisplayLists[KIBAKO_BANK_INDEX(&self->actor)], 0,
                         self->jointTable, self->morphTable, 1, self->actor.objectSlot, self->actor.objectSlot);
            self->endFrame = FUN_00240c08(&self->skelAnime, KIBAKO_ANIM_2);
            FUN_0046bf8c(&self->skelAnime, KIBAKO_ANIM_2, 1.0f, self->endFrame, self->endFrame, ANIMMODE_ONCE, 0.0f);
        } else {
            FUN_001f4fec(&self->actor, play, &self->model, sDisplayLists[KIBAKO_BANK_INDEX(&self->actor)], 0);
        }
    }
}

static void ObjKibako_SpawnCollectible(ObjKibako* self, PlayState* play) {
    s32 dropItem00Id;

    if (self->isDropCollected == 0) {
        dropItem00Id = func_800A8150(KIBAKO_COLLECTIBLE_ID(&self->actor));
        if (dropItem00Id >= 0) {
            Item_DropCollectible(play, &self->actor.world.pos,
                                 dropItem00Id | KIBAKO_COLLECTIBLE_FLAG(&self->actor) << 8);
            self->isDropCollected = 1;
        }
    }
}

static void func_80926394(ObjKibako* self, PlayState* play) {
    if ((self->isDropCollected == 0) && (play->roomNum != self->unk199)) {
        self->isDropCollected = 1;
    }
}

static void func_809262BC(ObjKibako* self) {
    s16 angle = self->actor.world.rot.y;

    if ((angle & 0x3FFF) != 0) {
        angle = Math_ScaledStepToS(&self->actor.world.rot.y, (s16)(angle + 0x2000) & 0xC000, 0x640);
        self->actor.shape.rot.y = self->actor.world.rot.y;
    }
}

static void func_80926318(ObjKibako* self, PlayState* play) {
    s16 angle;
    s32 pad;

    if (self->actor.xzDistToPlayer < 100.0f) {
        angle = self->actor.yawTowardsPlayer - GET_PLAYER(play)->actor.world.rot.y;
        if (ABS_ALT(angle) > 0x5555) {
            if (!KIBAKO_BANK_INDEX(&self->actor) || ((self->skelAnime.unk_3C.animation == KIBAKO_ANIM_2) &&
                                                     FUN_0022dc60(&self->skelAnime, self->endFrame, 2.0f / 3))) {
                Actor_OfferGetItem(&self->actor, play, GI_NONE, 36.0f, 30.0f);
            }
        }
    }
}

static void ObjKibako_SetupHeld(ObjKibako* self) {
    self->actionFunc = ObjKibako_Held;
}

// 146 words off (384 words, the game's 392): the inlined ObjKibako_SpawnCollectible copies self and play into r5 and r6
// in the game, and the two func_80926318 copies are laid out differently.
void ObjKibako_Idle(ObjKibako* self, PlayState* play) {
    s32 pad;
    s32 pad1;

    if (Actor_HasParent(&self->actor, play)) {
        self->actor.gravity = -1.5f;
        ObjKibako_SetupHeld(self);
        self->actor.room = -1;
        self->actor.colChkInfo.mass = 120;
        if (func_800A817C(KIBAKO_COLLECTIBLE_ID(&self->actor))) {
            ObjKibako_SpawnCollectible(self, play);
        }
        Player_PlaySfx((Player*)&self->actor, NA_SE_PL_PULL_UP_WOODBOX);
        return;
    }
    if ((self->actor.bgCheckFlags & BGCHECKFLAG_WATER) && (self->actor.depthInWater > 19.0f)) {
        ObjKibako_WaterBreak(self, play);
        ObjKibako_SpawnCollectible(self, play);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_WOODBOX_BREAK);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
        Actor_Kill(&self->actor);
        return;
    }
    if (self->collider.base.acFlags & AC_HIT) {
        if (self->collider.elem.acHitElem->atDmgInfo.dmgFlags & 0x058BC79C) {
            FUN_00512adc(play, &self->collider.elem, 0);
            ObjKibako_AirBreak(self, play);
            ObjKibako_SpawnCollectible(self, play);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_WOODBOX_BREAK);
            Actor_Kill(&self->actor);
        } else {
            FUN_00512adc(play, &self->collider.elem, 1);
            self->collider.base.acFlags &= ~AC_HIT;
        }
        return;
    }

    Actor_MoveWithGravity(&self->actor);
    func_809262BC(self);
    if (KIBAKO_BOMBER_CAN_HIDE_IN_BOX(&self->actor) && (self->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
        (self->actor.speed == 0.0f)) {
        if (self->actor.gravity != 0.0f) {
            Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                                    UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
        }
        self->actor.gravity = 0.0f;
        self->actor.velocity.y = 0.0f;
    } else {
        Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
    }

    if (!(self->collider.base.ocFlags1 & OC1_TYPE_PLAYER) && (self->actor.xzDistToPlayer > 28.0f)) {
        self->collider.base.ocFlags1 |= OC1_TYPE_PLAYER;
    }

    if ((self->actor.colChkInfo.mass != MASS_IMMOVABLE) &&
        (Math3D_Vec3fDistSq(&self->actor.world.pos, &self->actor.prevPos) < 0.01f)) {
        self->actor.colChkInfo.mass = MASS_IMMOVABLE;
    }

    self->collider.base.acFlags &= ~AC_HIT;

    if (KIBAKO_BOMBER_CAN_HIDE_IN_BOX(&self->actor)) {
        Collider_UpdateCylinder(&self->actor, &self->collider);
        FUN_002130a4(play, &play->colChkCtx, &self->collider.base);

        if (self->actor.xzDistToPlayer < 800.0f) {
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);
            func_80926318(self, play);
        }
    } else {
        if (self->actor.xzDistToPlayer < 800.0f) {
            Collider_UpdateCylinder(&self->actor, &self->collider);
            CollisionCheck_SetAC(play, &play->colChkCtx, &self->collider.base);

            if (self->actor.xzDistToPlayer < 180.0f) {
                FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
                func_80926318(self, play);
            }
        }
    }

    if (KIBAKO_BANK_INDEX(&self->actor)) {
        FUN_004cfab0(&self->skelAnime);
        if (self->isOccupied) {
            if ((self->skelAnime.unk_3C.animation == KIBAKO_ANIM_0) ||
                (self->skelAnime.unk_3C.animation == KIBAKO_ANIM_1)) {
                if (FUN_0022dc60(&self->skelAnime, self->endFrame, 2.0f / 3)) {
                    self->endFrame = FUN_00240c08(&self->skelAnime, KIBAKO_ANIM_1);
                    FUN_0046bf8c(&self->skelAnime, KIBAKO_ANIM_1, 1.0f, 0.0f, self->endFrame, ANIMMODE_LOOP, 0.0f);
                }
            } else {
                self->endFrame = FUN_00240c08(&self->skelAnime, KIBAKO_ANIM_0);
                FUN_0046bf8c(&self->skelAnime, KIBAKO_ANIM_0, 1.0f, 0.0f, self->endFrame, ANIMMODE_ONCE, 0.0f);
            }
        } else if (self->skelAnime.unk_3C.animation != KIBAKO_ANIM_2) {
            self->endFrame = FUN_00240c08(&self->skelAnime, KIBAKO_ANIM_2);
            FUN_0046bf8c(&self->skelAnime, KIBAKO_ANIM_2, 1.0f, 0.0f, self->endFrame, ANIMMODE_ONCE, -4.0f);
        }
    }
}

static void ObjKibako_SetupThrown(ObjKibako* self) {
    f32 temp;

    self->play->kibakoRotXTarget = 0;
    temp = (Rand_ZeroOne() - 0.5f) * 1000.0f;
    self->play->kibakoRotYTarget = temp;
    self->play->kibakoRotX = (Rand_ZeroOne() - 2.0f) * 1500.0f;
    self->play->kibakoRotY = temp * 3.0f;
    self->actor.gravity = -1.5f;
    self->timer = 120;
    self->actionFunc = ObjKibako_Thrown;
}

// 36 words off: the game calls FUN_002ae894 instead of inlining it and tail-calls Actor_UpdateBgCheckInfo;
// register allocation.
void ObjKibako_Held(ObjKibako* self, PlayState* play) {
    s32 pad;
    Vec3f pos;
    s32 bgId;

    func_80926394(self, play);
    if (Actor_HasNoParent(&self->actor, play)) {
        self->actor.room = play->roomNum;
        if (fabsf(self->actor.speed) < 0.1f) {
            FUN_002ae894(self);
            self->collider.base.ocFlags1 &= ~OC1_TYPE_PLAYER;
            Actor_PlaySfx(&self->actor, NA_SE_EV_PUT_DOWN_WOODBOX);
        } else {
            Actor_MoveWithGravity(&self->actor);
            ObjKibako_SetupThrown(self);
            self->actor.flags &= ~ACTOR_FLAG_CAN_PRESS_SWITCHES;
        }
        Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
    } else {
        CopyF32(&pos.x, &self->actor.world.pos.x);
        pos.y = self->actor.world.pos.y + 20.0f;
        CopyF32(&pos.z, &self->actor.world.pos.z);
        self->actor.floorHeight =
            BgCheck_EntityRaycastFloor5(&play->colCtx, &self->actor.floorPoly, &bgId, &self->actor, &pos);
    }
}

// 105 words off: the inlined ObjKibako_SpawnCollectible copies self into r6 in the game (one more instruction per
// break), and the game reloads self->play before each spin step.
void ObjKibako_Thrown(ObjKibako* self, PlayState* play) {
    void* pad;
    void* pad2;
    s32 atHit;

    atHit = (self->collider.base.atFlags & AT_HIT) != 0;
    if (atHit) {
        self->collider.base.atFlags &= ~AT_HIT;
    }
    func_80926394(self, play);
    if (self->timer > 0) {
        self->timer--;
    }
    if ((self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH | BGCHECKFLAG_WALL)) || atHit ||
        (self->timer <= 0)) {
        ObjKibako_AirBreak(self, play);
        ObjKibako_SpawnCollectible(self, play);
        SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_WOODBOX_BREAK);
        Actor_Kill(&self->actor);
    } else {
        if (self->actor.bgCheckFlags & BGCHECKFLAG_WATER_TOUCH) {
            ObjKibako_WaterBreak(self, play);
            ObjKibako_SpawnCollectible(self, play);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 20, NA_SE_EV_WOODBOX_BREAK);
            SoundSource_PlaySfxAtFixedWorldPos(play, &self->actor.world.pos, 40, NA_SE_EV_DIVE_INTO_WATER_L);
            Actor_Kill(&self->actor);
        } else {
            if (self->actor.velocity.y < -0.05f) {
                self->actor.gravity = -2.3f;
            }
            Actor_MoveWithGravity(&self->actor);
            Math_StepToS(&self->play->kibakoRotX, self->play->kibakoRotXTarget, 0xA0);
            Math_StepToS(&self->play->kibakoRotY, self->play->kibakoRotYTarget, 0xA0);
            self->actor.shape.rot.x = (s16)(self->actor.shape.rot.x + STEP_30FPS(self->play->kibakoRotX));
            self->actor.shape.rot.y = (s16)(self->actor.shape.rot.y + STEP_30FPS(self->play->kibakoRotY));
            Actor_UpdateBgCheckInfo(play, &self->actor, 18.0f, 15.0f, 0.0f,
                                    UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4 | UPDBGCHECKINFO_FLAG_40);
            Collider_UpdateCylinder(&self->actor, &self->collider);
            FUN_002130a4(play, &play->colChkCtx, &self->collider.base);
            CollisionCheck_SetAT(play, &play->colChkCtx, &self->collider.base);
        }
    }
}
#endif

#ifdef NON_MATCHING
// 2 words off. It matches with thisx and self mixed, which is steering (CONTRIBUTING section 6).
void ObjKibako_Draw(Actor* thisx, PlayState* play) {
    ObjKibako* self = (ObjKibako*)thisx;

    if (self->model != NULL) {
        FUN_001fe898(self->model, &self->actor.modelMtx);
        FUN_0020a898(self->model, 0);
    } else if (self->actor.objectSlot == self->objectSlot) {
        SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, thisx, 0);
    }
}
#endif

#ifdef NON_MATCHING
// 2 words off: the game loads the 370.0f constant before projectedPos.z.
void ObjKibako_Update(Actor* thisx, PlayState* play) {
    ObjKibako* self = (ObjKibako*)thisx;

    self->actionFunc(self, play);
    if ((self->actor.projectedPos.z < 370.0f) && (self->actor.projectedPos.z > -10.0f)) {
        self->actor.shape.shadowDraw = FUN_003f0940;
        self->actor.shape.shadowScale = 1.4f;
        self->actor.shape.shadowAlpha =
            (self->actor.projectedPos.z < 200.0f) ? 100 : (400 - ((s32)self->actor.projectedPos.z)) >> 1;
    } else {
        self->actor.shape.shadowDraw = NULL;
    }
}
#endif
}
