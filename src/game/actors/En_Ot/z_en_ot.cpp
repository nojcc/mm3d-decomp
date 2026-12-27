/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Ot/z_en_ot.c.
 * Function bodies as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's:
 * func_80B5CE6C is static: MM3D inlines it into func_80B5CB0C (z_en_ot_2.cpp has the game's out-of-line copy).
 * func_80B5BF60, func_80B5C244, func_80B5C3B8, func_80B5C9A8, func_80B5CAD0, func_80B5CBA0, func_80B5CC88 and
 * func_80B5CCF4 are static (MM3D inlines them), and so are func_80B5C684 (inlined twice into func_80B5BFB8),
 * func_80B5BDA8 and func_80B5BE88 (into func_80B5CEC8). func_80B5CD40 is in z_en_ot_3.cpp, which calls
 * func_80B5CE6C out of line as the game does.
 * func_80B5BED4 moves at 2.3333333f (mm's 3.5f, x2/3 for 30 frames a second) and calls FUN_004b15ec (mm's
 * Actor_MoveWithoutGravityReverse). func_80B5C1CC queues the Bombers' Notebook events 200 (with -1) and 201 (with the
 * getItemId) and calls FUN_001d24e4 after the item is taken (mm has none). func_80B5C25C clears bit 0x80 of both
 * seahorses' unk_32C at the end (mm leaves it). func_80B5D750 reads mm's file-level D_80B5E884 from PlayState (MM3D
 * keeps it there). The file's .data and .bss up to sCylinderInit are from C at their addresses (symbols/data.csv):
 * func_80B5C3D8's D_80B5E408 and D_80B5E40C, the guard of EnOt_PostLimbDraw's D_80B5E410 and D_80B5E410 (built on
 * first use), with func_80B5C3D8 and EnOt_PostLimbDraw NON_MATCHING context for them; sCylinderInit and sInitChain
 * wait for EnOt_Init, and sEnOtAnimationSpeedInfo stays an extern at its address (0x624E58, .constdata). CopyF32 copies
 * a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "game/actors/En_Ot/z_en_ot.h"

extern "C" {

static void func_80B5CE6CInline(EnOt* self, PlayState* play) {
    self->unk_384 = 0;
    self->unk_32C |= 0x20;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5CEC8;
}

void func_80B5CB0C(EnOt* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.scale.x, 1.3f * 0.01f, 0.7f, 0.0001f, 0.01f);
    Actor_SetScale(&self->actor, self->actor.scale.x);
    if (self->actor.scale.x == 1.3f * 0.01f) {
        self->unk_32C |= 0x800;
        func_80B5CE6CInline(self, play);
    }
}

static void func_80B5BF60(EnOt* self, PlayState* play) {
    self->unk_32C |= 0x40;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5BFB8;
}

void func_80B5BE04(EnOt* self, PlayState* play) {
    switch (self->unk_388) {
        case 0:
            if (SubS_StartCutscene(&self->actor, self->csIdList[2], CS_ID_NONE, SUBS_CUTSCENE_WITH_PLAYER)) {
                func_80B5BF60(self, play);
            }
            break;

        case 1:
            if (SubS_StartCutscene(&self->actor, self->csIdList[3], CS_ID_NONE, SUBS_CUTSCENE_WITH_PLAYER)) {
                func_80B5BF60(self, play);
            }
            break;

        default:
            break;
    }
}

void func_80B5BED4(EnOt* self, PlayState* play) {
    func_800BE33C(&self->actor.world.pos, &self->unk_360->actor.world.pos, &self->actor.world.rot, false);
    Math_SmoothStepToS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, &self->unk_360->actor), 3,
                       0xE38, 0x38E);
    self->actor.speed = 2.3333333f;
    CopyF32(&self->actor.world.pos.y, &self->unk_360->actor.world.pos.y);
    FUN_004b15ec(&self->actor);
}

static void func_80B5C244(EnOt* self, PlayState* play) {
    self->actionFunc = func_80B5C25C;
}

// mm's Matrix_MultVecZ, on a matrix of the caller's.
static inline void Matrix_MultVecZ(MtxF* mtx, f32 z, Vec3f* dest) {
    dest->x = mtx->mf[0][3] + mtx->mf[0][2] * z;
    dest->y = mtx->mf[1][3] + mtx->mf[1][2] * z;
    dest->z = mtx->mf[2][3] + mtx->mf[2][2] * z;
}

static void func_80B5C684(EnOt* self, PlayState* play) {
    self->actor.speed = 0.0f;
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5C6DC;
}

#ifdef NON_MATCHING
// Context: places D_80B5E408 and D_80B5E40C. 106 words off: armcc keeps the rotated offsets in other registers, copies
// unk_394.y into both seahorses' unk_348.y through VFP registers where the game copies it through a core register
// (with CopyF32 at those two sites, 113 off), and keeps the bubble count 10 as an immediate where the game holds it in
// a register. MM3D turns unk_3A0 by 0x1E5 a frame (mm's 0x2D8, x2/3), rotates a matrix of its own (FUN_00226120,
// FUN_00224540) where mm uses the matrix stack, tests frame 12 through FUN_0022dc60, and func_80B5DF58's bubbles rise
// at 0.93333333f, fade by -0.033333333f, drift by 0.2f and live 60 frames (mm's 1.4f, -0.05f, 0.3f and 40).
static EnOtUnkStruct* func_80B5DF58(EnOtUnkStruct* arg0, u8 arg1, Vec3f* arg2, Vec3s* arg3, s32 arg4) {
    s32 i = 0;

    while ((i < arg4) && arg0->unk_00) {
        i++;
        arg0++;
    }

    if ((i < arg4) && ((arg1 == 1) || (arg1 == 2))) {
        arg0->unk_00 = arg1;
        Math_Vec3f_Copy(&arg0->unk_0C, arg2);
        Math_Vec3f_Copy(&arg0->unk_50, arg2);
        arg0->unk_04 = 0.009f;
        arg0->unk_30 = 0.0f;
        arg0->unk_34 = 0.0f;
        arg0->unk_38 = 0.2f;
        arg0->unk_3C = 0.93333333f;
        arg0->unk_40 = -0.033333333f;
        arg0->unk_4C = 60;

        if (arg0->unk_00 == 2) {
            arg0->unk_30 = -arg0->unk_30;
            arg0->unk_38 = -arg0->unk_38;
        }
    }

    return arg0;
}

void func_80B5C3D8(EnOt* self, PlayState* play) {
    static Color_RGB8 D_80B5E408 = { 255, 200, 80 };
    static Color_RGB8 D_80B5E40C = { 255, 60, 200 };
    s16 temp;
    MtxF mtx;
    Vec3f sp5C;
    Vec3f sp50;
    Vec3f sp44;
    Vec3f sp38;

    self->unk_3A0 += 0x1E5;
    FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->unk_3A0));
    Matrix_MultVecZ(&mtx, 26.259998f, &sp5C);
    Matrix_MultVecZ(&mtx, -26.259998f, &sp50);
    self->unk_348.x = self->unk_394.x + sp5C.x;
    self->unk_348.y = self->unk_394.y;
    self->unk_348.z = self->unk_394.z + sp5C.z;

    self->unk_360->unk_348.x = self->unk_394.x + sp50.x;
    self->unk_360->unk_348.y = self->unk_394.y;
    self->unk_360->unk_348.z = self->unk_394.z + sp50.z;

    Math_Vec3f_Copy(&self->actor.world.pos, &self->unk_348);
    Math_Vec3f_Copy(&self->unk_360->actor.world.pos, &self->unk_360->unk_348);
    temp = Actor_WorldYawTowardActor(&self->actor, &self->unk_360->actor);
    self->actor.shape.rot.y = temp;
    self->unk_360->actor.shape.rot.y = BINANG_ROT180(temp);

    if (self->unk_740 < 1.0f) {
        Color_RGB8_Lerp(&D_80B5E408, &D_80B5E40C, self->unk_740, &self->unk_744);
        Color_RGB8_Lerp(&D_80B5E408, &D_80B5E40C, self->unk_740, &self->unk_360->unk_744);
        Math_StepToF(&self->unk_740, 1.0f, 0.05f);
    }

    if (FUN_0022dc60(&self->skelAnime, 12.0f, 2.0f / 3)) {
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(Camera_GetCamDirYaw(GET_ACTIVE_CAM(play))));
        sp38.x = 1.0f;
        sp38.y = 8.1f;
        sp38.z = 0.0f;
        FUN_00224540(&sp44, &mtx, &sp38);
        FUN_001ee1dc(&self->unk_74C, &sp44, &sp44);
        func_80B5DF58(self->unk_3A4, 1, &sp44, &self->actor.shape.rot, 10);
        sp38.x = -1.0f;
        sp38.y = 8.1f;
        sp38.z = 0.0f;
        FUN_00224540(&sp44, &mtx, &sp38);
        FUN_001ee1dc(&self->unk_74C, &sp44, &sp44);
        func_80B5DF58(self->unk_3A4, 2, &sp44, &self->actor.shape.rot, 10);
    }
}
#endif

#ifdef NON_MATCHING
// 38 words off and 2 long: armcc swaps s2 and s3 between the x and z of the rotated offset, and copies the second
// seahorse's unk_394.y and .z through VFP registers where the game copies them through core registers (with CopyF32,
// 50 off: armcc then addresses the source off this+0x900, the game off this+0x800). MM3D rotates a matrix of its own
// (FUN_00226120) where mm uses the matrix stack; FUN_004b15ec is mm's Actor_MoveWithoutGravityReverse.
void func_80B5BFB8(EnOt* self, PlayState* play) {
    f32 temp_f0 = self->actor.floorHeight + 50.0f;

    if (temp_f0 <= self->actor.world.pos.y) {
        Math_StepToF(&self->actor.world.pos.y, temp_f0, 2.0f);
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, Actor_WorldYawTowardActor(&self->actor, &self->unk_360->actor), 3,
                       0xE38, 0x38E);

    if (Actor_WorldDistXYZToActor(&self->actor, &self->unk_360->actor) <= 52.519997f) {
        MtxF mtx;
        Vec3f sp34;

        self->unk_73C = 50;
        FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.world.rot.y));
        Matrix_MultVecZ(&mtx, 52.519997f, &sp34);
        self->unk_360->actor.world.pos.x = self->actor.world.pos.x + sp34.x;
        self->unk_360->actor.world.pos.y = self->actor.world.pos.y + sp34.y;
        self->unk_360->actor.world.pos.z = self->actor.world.pos.z + sp34.z;

        self->unk_394.x = (self->unk_360->actor.world.pos.x + self->actor.world.pos.x) * 0.5f;
        self->unk_394.y = (self->unk_360->actor.world.pos.y + self->actor.world.pos.y) * 0.5f;
        self->unk_394.z = (self->unk_360->actor.world.pos.z + self->actor.world.pos.z) * 0.5f;

        self->unk_360->unk_394.x = self->unk_394.x;
        self->unk_360->unk_394.y = self->unk_394.y;
        self->unk_360->unk_394.z = self->unk_394.z;

        func_80B5C684(self->unk_360, play);
        func_80B5C684(self, play);
    } else {
        FUN_004b15ec(&self->actor);
    }
}
#endif

void func_80B5C1CC(EnOt* self, PlayState* play) {
    if (Actor_HasParent(&self->actor, play)) {
        self->actor.parent = NULL;
        func_80B5C244(self, play);
        func_80B5C244(self->unk_360, play);
        Message_BombersNotebookQueueEvent(play, 200, -1);
        Message_BombersNotebookQueueEvent(play, 201, self->getItemId);
        FUN_001d24e4(play);
    } else {
        Actor_OfferGetItem(&self->actor, play, self->getItemId, self->actor.xzDistToPlayer,
                           self->actor.playerHeightRel);
    }
}

static void func_80B5C9A8(EnOt* self, PlayState* play) {
    self->actionFunc = func_80B5C9C0;
}

static void func_80B5C3B8(EnOt* self, PlayState* play) {
    self->unk_740 = 0.0f;
    self->actionFunc = func_80B5C3D8;
}

#ifdef NON_MATCHING
// 7 words off: the game stores unk_390 before it moves the yaw into r1 and holds its offset in r1 (armcc: r2, the store
// after the move); the rest is the same.
void func_80B5C25C(EnOt* self, PlayState* play) {
    self->unk_390 = Actor_WorldYawTowardActor(&self->actor, &self->unk_360->actor);
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->unk_390, 3, 0xE38, 0x38E);
    if (BINANG_SUB(BINANG_ROT180(self->unk_360->actor.shape.rot.y), self->actor.shape.rot.y) < 0x38E) {
        self->unk_32C |= 0x80;
    }

    if ((self->type == SEAHORSE_TYPE_2) && (self->unk_32C & 0x80) && (self->unk_360->unk_32C & 0x80)) {
        self->unk_32C |= 0x100;
        self->unk_360->unk_32C |= 0x100;
        SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_2, &self->animIndex);
        SubS_ChangeAnimationBySpeedInfo(&self->unk_360->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_2,
                                        &self->unk_360->animIndex);
        self->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        self->unk_360->actor.flags |= ACTOR_FLAG_LOCK_ON_DISABLED;
        self->unk_360->actor.flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        func_80B5C9A8(self->unk_360, play);
        func_80B5C3B8(self, play);
        self->unk_32C &= ~0x80;
        self->unk_360->unk_32C &= ~0x80;
    }
}
#endif

void func_80B5C9C0(EnOt* self, PlayState* play) {
}

static void func_80B5CAD0(EnOt* self, PlayState* play) {
    SubS_FillCutscenesList(&self->actor, self->csIdList, ARRAY_COUNT(self->csIdList) / 2);
    self->actionFunc = func_80B5CB0C;
}

void func_80B5C950(EnOt* self, PlayState* play) {
    if (self->unk_32C & 8) {
        Actor_PlaySfx(&self->actor, NA_SE_EV_SEAHORSE_OUT_BOTTLE);
        SET_WEEKEVENTREG(WEEKEVENTREG_25_04);
        func_80B5CAD0(self, play);
    }
}

void func_80B5CA30(EnOt* self, PlayState* play) {
    Math_SmoothStepToF(&self->actor.scale.x, 1.3f * 0.01f, 0.7f, 0.0001f, 0.01f);
    Actor_SetScale(&self->actor, self->actor.scale.x);
    if (self->actor.scale.x == 1.3f * 0.01f) {
        self->unk_360->unk_32C |= 0x1000;
        self->unk_360->unk_360 = self;
        func_80B5C9A8(self, play);
    }
}

static void func_80B5CBA0(EnOt* self, PlayState* play) {
    self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
    Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                            PLAYER_IA_NONE);
    self->actionFunc = func_80B5CBEC;
}

static void func_80B5CC88(EnOt* self, PlayState* play) {
    self->actionFunc = func_80B5CCA0;
}

void func_80B5CBEC(EnOt* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        func_80B5CC88(self, play);
    } else {
        Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0xE38, 0x38E);
        self->actor.world.rot.y = self->actor.shape.rot.y;
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_NONE);
    }
}

static void func_80B5CCF4(EnOt* self, PlayState* play) {
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5CD40;
}

void func_80B5CCA0(EnOt* self, PlayState* play) {
    if (SubS_StartCutscene(&self->actor, self->csIdList[0], CS_ID_GLOBAL_TALK, SUBS_CUTSCENE_NORMAL)) {
        Player* player = GET_PLAYER(play);

        player->stateFlags2 |= PLAYER_STATE2_20000000;
        func_80B5CCF4(self, play);
    }
}

void FUN_003e9dc4(EnOt* self, PlayState* play) {
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_0, &self->animIndex);
    self->actionFunc = func_80B5D160;
}

static void func_80B5BDA8(EnOt* self, PlayState* play) {
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_1, &self->animIndex);
    SubS_FillCutscenesList(&self->actor, self->csIdList, ARRAY_COUNT(self->csIdList));
    self->actionFunc = func_80B5BE04;
}

static void func_80B5BE88(EnOt* self, PlayState* play) {
    SubS_ChangeAnimationBySpeedInfo(&self->skelAnime, sEnOtAnimationSpeedInfo, SEAHORSE_ANIM_1, &self->animIndex);
    self->actionFunc = func_80B5BED4;
}

#ifdef NON_MATCHING
// 19 words off, the stack only: the game's frame is 76 bytes with 12 bytes free below sp2C, armcc's 68. MM3D rotates
// a matrix of its own (FUN_00226120) where mm uses the matrix stack, and keeps D_80B5E888 in PlayState.
void func_80B5CEC8(EnOt* self, PlayState* play) {
    Player* player = GET_PLAYER(play);
    s32 pad;

    self->actor.textId = 0;
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        FUN_003e9dc4(self, play);
        return;
    }

    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 3, 0xE38, 0x38E);

    if (self->unk_32C & 0x800) {
        self->actor.flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        Actor_OfferTalkExchange(&self->actor, play, self->actor.xzDistToPlayer, self->actor.playerHeightRel,
                                PLAYER_IA_NONE);
    } else {
        self->actor.flags &= ~ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
        if ((player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) && !func_801242B4(player) &&
            (self->actor.xzDistToPlayer < 130.0f)) {
            Actor_OfferTalk(&self->actor, play, 130.0f);
        }
    }

    if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_84_10) && (SEAHORSE_GET_TYPE(&self->actor) == SEAHORSE_TYPE_1)) {
        if ((fabsf(self->actor.xzDistToPlayer) <= 130.0f) && (fabsf(self->actor.playerHeightRel) <= 130.0f)) {
            player->unk_B2B = 29;
        }

        if ((play->D_80B5E888 != NULL) && (play->D_80B5E888->unk_32C & 1)) {
            MtxF mtx;
            Vec3f sp2C;

            self->unk_360 = play->D_80B5E888;
            self->unk_360->unk_360 = self;
            FUN_00226120(&mtx, MTXMODE_NEW, BINANG_TO_RAD(self->actor.home.rot.y));
            Matrix_MultVecZ(&mtx, 800.0f, &sp2C);
            FUN_001ee1dc(&self->actor.world.pos, &sp2C, &self->unk_360->actor.world.pos);
            Math_Vec3f_Copy(&self->unk_360->actor.prevPos, &self->unk_360->actor.world.pos);
            self->unk_32C &= ~0x800;
            self->unk_360->unk_32C &= ~0x800;
            func_80B5BDA8(self, play);
            func_80B5BE88(self->unk_360, play);
            return;
        }
    }

    if (self->unk_32C & 0x1000) {
        self->unk_388 = 1;
        func_80B5BDA8(self, play);
        func_80B5BE88(self->unk_360, play);
    }
}
#endif

void func_80B5D750(EnOt* self, PlayState* play) {
    if (!(self->unk_32C & 1) && !(self->unk_32C & 2)) {
        SubS_ActorPathing_Update(play, &self->actorPath, SubS_ActorPathing_ComputePointInfo,
                                 EnOt_ActorPathing_UpdateActorInfo, EnOt_ActorPathing_Move,
                                 SubS_ActorPathing_SetNextPoint);
    }

    Math_Vec3f_Copy(&self->actor.world.pos, &self->unk_330);

    if (self->actorPath.flags & ACTOR_PATHING_REACHED_POINT_TEMPORARY) {
        self->unk_32C |= 2;
    }

    if (self->actorPath.flags & ACTOR_PATHING_REACHED_END_TEMPORARY) {
        self->unk_32C |= 1;
    }

    if ((self->unk_32C & 2) && (self->actor.xyzDistToPlayerSq <= SQ(120.0f))) {
        self->unk_32C &= ~2;
    }

    if ((self->unk_32C & 1) && (self->actor.xzDistToPlayer <= 180.0f)) {
        self->actor.flags &= ~ACTOR_FLAG_LOCK_ON_DISABLED;
        self->actor.flags |= (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_FRIENDLY);
        if (play->D_80B5E884 != NULL) {
            func_80B5C9A8(self, play);
        } else {
            func_80B5CBA0(self, play);
        }
    }
}

#ifdef NON_MATCHING
// Context: places the guard of D_80B5E410 and D_80B5E410. 12 words off (10 once linked: the guard calls): the game
// copies the matrix's translation into unk_378 through a core register (CopyF32 at those three sites moves the
// registers: 19 off) and moves limbIndex before the actor into its register. MM3D's D_80B5E410 is built on first use,
// and it multiplies it by the limb's matrix (FUN_00224540) and reads the translation from it where mm uses the matrix
// stack (Matrix_MultVec3f, Matrix_MultZero); its draw has no display list here.
void EnOt_PostLimbDraw(PlayState* play, s32 limbIndex, MtxF* mtx, Actor* thisx) {
    static Vec3fCtor D_80B5E410(400.0f, 600.0f, 0.0f);
    EnOt* self = (EnOt*)thisx;

    if (limbIndex == OBJECT_OT_LIMB_04) {
        FUN_00224540(&self->unk_74C, mtx, &D_80B5E410);
    } else if (limbIndex == OBJECT_OT_LIMB_01) {
        self->unk_378.x = mtx->mf[0][3];
        self->unk_378.y = mtx->mf[1][3];
        self->unk_378.z = mtx->mf[2][3];
        self->unk_32C |= 0x400;
    }
}
#endif
}
