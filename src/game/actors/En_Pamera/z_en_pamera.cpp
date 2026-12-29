/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Pamera/z_en_pamera.c.
 * Function body as mm's but for `this`, which is `self` in C++ as in zeldaret/oot3d, and MM3D's: mm's
 * Actor_ChangeAnimationByInfo call goes through EnPamera_ChangeAnim, a helper MM3D adds (the name is ours), which
 * also records the animation in animIndex and calls Actor_ChangeAnimationByInfo2, and func_80BD8B50 sets the
 * gravity before the action function (mm: after). func_80BD8B50 is static: MM3D inlines it. MM3D inlines
 * EnPamera_ChangeAnim too, but func_80BD8964 matches only with it external, and armlink removed it
 * (symbols/removed.csv). func_80BD8DB0 stops 30 units short of waypoint 0, its last (mm: 10 at every waypoint), falls
 * by two thirds of its gravity a frame, and sets the door's openTimer to -74 (mm -50); func_80BD84F0, func_80BD8A38
 * and func_80BD9338 are static: MM3D inlines them into it. EnPamera_HandleDialogue is in z_en_pamera_2.cpp: it calls
 * func_80BD9938 out of line. func_80BD93CC and func_80BD9A9C are static: MM3D inlines them into func_80BD994C.
 * func_80BD8700 and func_80BD92D0 are static: MM3D inlines them into func_80BD8A7C, and tests the path index against 0
 * (0x3A3024; mm: PATH_INDEX_NONE).
 * func_80BD8D80 is static: MM3D inlines it into func_80BD8D1C, which waits 300 frames (0x4A23D0; mm: 200). The
 * functions that wait for the last frame ask FUN_0022dc60 about endFrame at two thirds. func_80BDA1C8 steps at frames
 * 0, 4, 8, 12 and 16, asked of FUN_004cfac0 at two thirds (0x4A22C4 on; mm: 2, 6, 10 and 14). */
#include "game/actors/En_Pamera/z_en_pamera.h"
#include "game/actors/En_Door/z_en_door.h"

extern "C" {

static void func_80BD8B50(EnPamera* self) {
    self->actor.gravity = -2.0f;
    self->actionFunc = func_80BD8B70;
}

void EnPamera_ChangeAnim(EnPamera* self, s32 animIndex) {
    self->animIndex = animIndex;
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnPameraAnimationInfo, animIndex);
}

#ifdef NON_MATCHING
// func_80BD8A7C, with func_80BD8700 and func_80BD92D0 inlined: 3 words off. The game loads setupPathList before the
// index (0x3A301C), armcc after it.
static void func_80BD8700(EnPamera* self) {
    self->hideInisdeTimer = 0;
    self->actor.flags &= ~ACTOR_FLAG_ATTENTION_ENABLED;
    EnPamera_ChangeAnim(self, PAMELA_ANIM_0);
    self->actionFunc = func_80BD8758;
}

static void func_80BD92D0(EnPamera* self, PlayState* play) {
    Path* path;
    s32 pathIndex = self->additionalPathIndex;

    path = &play->setupPathList[pathIndex];
    if (pathIndex >= 0) {
        self->pathPoints = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        self->waypointIndex = 0;
        self->pathCount = path->count;
        self->additionalPathIndex = path->additionalPathIndex;
    }
}

void func_80BD8A7C(EnPamera* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, Math_Vec3f_Yaw(&self->actor.world.pos, &self->actor.home.pos), 0xA,
                       0x3000, 0x100);
    self->actor.world.rot.y = self->actor.shape.rot.y;
    if (Math_Vec3f_StepTo(&self->actor.world.pos, &self->actor.home.pos, 1.5f) < 10.0f) {
        CLEAR_WEEKEVENTREG(WEEKEVENTREG_59_01);
        if (!CHECK_WEEKEVENTREG(WEEKEVENTREG_61_04)) {
            func_80BD92D0(self, play);
            SET_WEEKEVENTREG(WEEKEVENTREG_61_04);
        }
        func_80BD8700(self);
    }
}
#endif

static void func_80BD8D80(EnPamera* self) {
    if (self->waypointIndex > 0) {
        self->waypointIndex--;
    }
    self->actor.gravity = -2.0f;
    self->actionFunc = func_80BD8DB0;
}

void func_80BD8D1C(EnPamera* self, PlayState* play) {
    if (self->hideInisdeTimer++ > 300) {
        self->actor.speed = 1.5f;
        EnPamera_ChangeAnim(self, PAMELA_ANIM_1);
        func_80BD8D80(self);
    }
}

void func_80BD8964(EnPamera* self, PlayState* play) {
    Vec3f vec;

    vec.x = self->pathPoints->x;
    vec.y = self->pathPoints->y;
    vec.z = self->pathPoints->z;

    if (Math_Vec3f_StepTo(&self->actor.world.pos, &vec, 1.0f) < 5.0f) {
        self->actor.speed = 1.5f;
        EnPamera_ChangeAnim(self, PAMELA_ANIM_1);
        SET_WEEKEVENTREG(WEEKEVENTREG_59_01);
        func_80BD8B50(self);
    }
}

static s32 func_80BD84F0(EnPamera* self, PlayState* play) {
    Actor* actor = play->actorCtx.actorLists[ACTORCAT_DOOR].head;

    while (actor != NULL) {
        if ((actor->id == ACTOR_EN_DOOR) && (Math_Vec3f_DistXZ(&self->actor.world.pos, &actor->world.pos) < 200.0f)) {
            self->actor.child = actor;
            return true;
        }
        actor = actor->next;
    }
    self->actor.child = NULL;
    return false;
}

static void func_80BD8A38(EnPamera* self) {
    EnPamera_ChangeAnim(self, PAMELA_ANIM_1);
    self->actionFunc = func_80BD8A7C;
}

static void func_80BD9338(EnPamera* self, PlayState* play) {
    Actor* actor;

    func_80BD84F0(self, play);
    actor = self->actor.child;
    if ((actor != NULL) && (actor->id == ACTOR_EN_DOOR)) {
        ((EnDoor*)actor)->openTimer = -74;
    }
}

void func_80BD8DB0(EnPamera* self, PlayState* play) {
    Vec3f vec;
    s16 sp32;
    f32 dist;

    vec.x = self->pathPoints[self->waypointIndex].x;
    vec.y = self->pathPoints[self->waypointIndex].y;
    vec.z = self->pathPoints[self->waypointIndex].z;
    sp32 = Math_Vec3f_Yaw(&self->actor.world.pos, &vec);
    dist = 10.0f;
    if (self->waypointIndex == 0) {
        dist = 30.0f;
    }
    if (Math_Vec3f_StepToXZ(&self->actor.world.pos, &vec, self->actor.speed) > dist) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, sp32, 0xA, 0x3000, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (self->waypointIndex > 0) {
        self->waypointIndex--;
    } else {
        func_80BD9338(self, play);
        func_80BD8A38(self);
    }
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    self->actor.world.pos.y += self->actor.gravity * (2.0f / 3.0f);
}

void func_80BD9938(EnPamera* self) {
    self->actionFunc = func_80BD994C;
}

static void func_80BD9A9C(EnPamera* self) {
    self->actionFunc = EnPamera_HandleDialogue;
}

void func_80BD994C(EnPamera* self, PlayState* play) {
    if (Actor_TalkOfferAccepted(&self->actor, &play->state)) {
        if (Player_GetMask(play) == PLAYER_MASK_GIBDO) {
            func_80BD93CC(self, 0, 1);
            Message_StartTextbox(play, 0x15A8, &self->actor);

            self->unk_324 = 0x15A8;
        } else if ((GET_PLAYER_FORM != PLAYER_FORM_HUMAN) ||
                   (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_STONE_TOWER_TEMPLE) &&
                    !CHECK_WEEKEVENTREG(WEEKEVENTREG_75_20))) {
            func_80BD93CC(self, 1, 0);
            Message_StartTextbox(play, 0x158E, &self->actor);
            self->unk_324 = 0x158E;
        } else if (!(self->unk_322 & 1)) {
            self->unk_322 |= 1;
            Message_StartTextbox(play, 0x1587, &self->actor);
            self->unk_324 = 0x1587;
        } else {
            Message_StartTextbox(play, 0x158C, &self->actor);
            self->unk_324 = 0x158C;
        }
        func_80BD9A9C(self);
    } else {
        Actor_OfferTalk(&self->actor, play, 100.0f);
    }
}

#ifdef NON_MATCHING
// 13 words off, same length. The path pointer and the waypoint are one ldm, path pointer first; the game loads the
// waypoint, then the pointer with a writeback. Copying the waypoint into a local went to 17 and one short.
// The fall is gravity times 2/3, as in func_80BD8DB0. Reaching the last point calls func_80BD8CCC.
void func_80BD8B70(EnPamera* self, PlayState* play) {
    Vec3f vec;
    s16 yaw;

    vec.x = self->pathPoints[self->waypointIndex].x;
    vec.y = self->pathPoints[self->waypointIndex].y;
    vec.z = self->pathPoints[self->waypointIndex].z;
    yaw = Math_Vec3f_Yaw(&self->actor.world.pos, &vec);
    if (Math_Vec3f_StepToXZ(&self->actor.world.pos, &vec, self->actor.speed) > 10.0f) {
        Math_SmoothStepToS(&self->actor.shape.rot.y, yaw, 0xA, 0x3000, 0x100);
        self->actor.world.rot.y = self->actor.shape.rot.y;
    } else if (self->waypointIndex < (self->pathCount - 1)) {
        self->waypointIndex++;
    } else {
        func_80BD8CCC(self);
    }
    Actor_UpdateBgCheckInfo(play, &self->actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    self->actor.world.pos.y += self->actor.gravity * (2.0f / 3.0f);
}
#endif

#ifdef NON_MATCHING
// 4 words off, same size: the base for the two halfword stores stays in r2 where the game keeps it in r1,
// and the zero stays in r1 where the game uses r0.
void func_80BD8F60(EnPamera* self, PlayState* play) {
    Math_SmoothStepToS(&self->actor.shape.rot.y, self->actor.yawTowardsPlayer, 0xA, 0x3000, 0x1000);
    if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3.0f)) {
        EnPamera_ChangeAnim(self, PAMELA_ANIM_2);
        self->actor.speed = 3.0f;
        func_80BD93CC(self, 0, 0);
        func_80BD8D80(self);
    }
}
#endif

#ifdef NON_MATCHING
// 12 words off: the game forms the address of skelAnime.unk_3C after the first call (0x42F010), armcc before it. The
// frames are tested at 2/3 speed, the last one as the animation's end (0x42F094; mm: 25).
void func_80BD9F3C(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        SkelAnimeUnk3C& anim = self->skelAnime.unk_3C;

        if (FUN_004cfac0(&self->skelAnime, 2.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 6.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 10.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 14.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 18.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 22.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, anim.endFrame, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_PAMERA_WALK);
        }
        if (FUN_0022dc60(&self->skelAnime, anim.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            func_80BD93CC(self, 0, 0);
            EnPamera_ChangeAnim(self, PAMELA_ANIM_6);
        }
    }
}
#endif

void func_80BDA0FC(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            func_80BD93CC(self, 0, 0);
            EnPamera_ChangeAnim(self, PAMELA_ANIM_6);
        }
    }
}

void func_80BDA1C8(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_004cfac0(&self->skelAnime, 0.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 4.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 8.0f, 2.0f / 3) || FUN_004cfac0(&self->skelAnime, 12.0f, 2.0f / 3) ||
            FUN_004cfac0(&self->skelAnime, 16.0f, 2.0f / 3)) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_PAMERA_WALK);
        }
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            func_80BD93CC(self, 0, 0);
            EnPamera_ChangeAnim(self, PAMELA_ANIM_10);
        }
    }
}

void func_80BDA2E0(EnPamera* self, PlayState* play) {
    if (self->unk_31E == 1) {
        if (FUN_0022dc60(&self->skelAnime, self->skelAnime.unk_3C.endFrame, 2.0f / 3)) {
            self->unk_31E = 0;
            EnPamera_ChangeAnim(self, PAMELA_ANIM_12);
        }
    }
}
}
