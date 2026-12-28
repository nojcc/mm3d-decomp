/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/overlays/actors/ovl_En_Invadepoh_Demo/z_en_invadepoh_demo.c.
 * `this` is `self` in C++ as in zeldaret/oot3d. MM3D's cutscene frames are the N64 game's times 1.5, rounded up.
 * FUN_0033060c and FUN_00529e58 are mm's EnInvadepohDemo_Alien_FollowPath and EnInvadepohDemo_Romani_FollowPath,
 * which have the same code.
 * EnInvadepohDemo_Alien_Init kills the actor when objectSlot < 0 (mm's objectSlot <= OBJECT_SLOT_NONE), as do
 * EnInvadepohDemo_Romani_Init, EnInvadepohDemo_Cow_Init and EnInvadepohDemo_CowTail_Init.
 * The file's data is all here, at MM3D's values (the same as mm's): MM3D adds a static float before the tables
 * (sAlienEyeBeamOffsetX, -10.0f, which only EnInvadepohDemo_Alien_PostLimbDraw reads), a fifth UFO cue (4, which
 * kills the actor, 0x5925EC) and the cutscene file name sUfoCsName in .constdata; the eye beam matrices are 3x4.
 * Several of the tables' functions are named by address (z_en_invadepoh_demo.h); MM3D has a destroy per
 * type (mm's EnInvadepohDemo_DoNothing for three of them) and draws through models.
 * EnInvadepohDemo_Cow_Destroy and EnInvadepohDemo_CowTail_Destroy also free the skeleton (FUN_001fd148);
 * EnInvadepohDemo_Alien_Idle and EnInvadepohDemo_Romani_Idle update it with FUN_004cfab0 (mm's SkelAnime_Update);
 * EnInvadepohDemo_Alien_Idle and EnInvadepohDemo_Cow_Idle end in a branch to the next function, which the link turns
 * into a NOP.
 * EnInvadepohDemo_Ufo_Idle's sound is MM3D's 0x100040B.
 * EnInvadepohDemo_SelectCueAction (MM3D's): for the UFO, when the cutscene playing is romani_invader.jdb's
 * (FUN_001b2468) and at its frame 1377, plays sound 0x10007A0 and sets WEEKEVENTREG_89_10; the alien and cow cue
 * tests are cue->id >= FOLLOW_PATH_1 (mm's > IDLE); its UFO dash sound is 0x10003D2.
 * EnInvadepohDemo_Alien_PostLimbDraw is MM3D's: on limb 10 it builds both eye beam matrices from the limb's.
 * EnInvadepohDemo_CowTail_Draw draws with SkelAnime_DrawOpa and the actor's model matrix (mm: Gfx_SetupDL37_Opa
 * and SkelAnime_DrawFlexOpa). FUN_00538ea4, the destroy of the UFO in sDestroyFuncs (mm uses
 * EnInvadepohDemo_DoNothing), frees the model at +0xECC.
 */
#include "game/actors/En_Invadepoh_Demo/z_en_invadepoh_demo.h"

extern "C" {

#define DRAW_FLAG_SHOULD_DRAW 1
#define EN_INVADEPOH_DEMO_CUEID_NONE -1

// MM3D's: a tunable x offset of the aliens' eye beams (EnInvadepohDemo_Alien_PostLimbDraw).
static f32 sAlienEyeBeamOffsetX = -10.0f;

static s32 sCueTypes[EN_INVADEPOH_DEMO_TYPE_MAX] = {
    0x229, // CS_CMD_ACTOR_CUE_553, EN_INVADEPOH_DEMO_TYPE_ALIEN
    0x22A, // CS_CMD_ACTOR_CUE_554, EN_INVADEPOH_DEMO_TYPE_ROMANI
    0x233, // CS_CMD_ACTOR_CUE_563, EN_INVADEPOH_DEMO_TYPE_COW
    0x22B, // CS_CMD_ACTOR_CUE_555, EN_INVADEPOH_DEMO_TYPE_UFO
    -1,    // CS_CAM_STOP, EN_INVADEPOH_DEMO_TYPE_COW_TAIL
};

static EnInvadepohDemoFunc sInitFuncs[EN_INVADEPOH_DEMO_TYPE_MAX] = {
    EnInvadepohDemo_Alien_Init,   // EN_INVADEPOH_DEMO_TYPE_ALIEN
    EnInvadepohDemo_Romani_Init,  // EN_INVADEPOH_DEMO_TYPE_ROMANI
    EnInvadepohDemo_Cow_Init,     // EN_INVADEPOH_DEMO_TYPE_COW
    EnInvadepohDemo_Ufo_Init,     // EN_INVADEPOH_DEMO_TYPE_UFO
    EnInvadepohDemo_CowTail_Init, // EN_INVADEPOH_DEMO_TYPE_COW_TAIL
};

static EnInvadepohDemoFunc sDestroyFuncs[EN_INVADEPOH_DEMO_TYPE_MAX] = {
    FUN_00530378,                    // EN_INVADEPOH_DEMO_TYPE_ALIEN
    FUN_00592378,                    // EN_INVADEPOH_DEMO_TYPE_ROMANI
    EnInvadepohDemo_Cow_Destroy,     // EN_INVADEPOH_DEMO_TYPE_COW
    FUN_00538ea4,                    // EN_INVADEPOH_DEMO_TYPE_UFO
    EnInvadepohDemo_CowTail_Destroy, // EN_INVADEPOH_DEMO_TYPE_COW_TAIL
};

static EnInvadepohDemoFunc sAlienCueActionCsFuncs[EN_INVADEPOH_DEMO_ALIEN_CUEID_MAX] = {
    FUN_00249bb8,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_DO_NOTHING
    EnInvadepohDemo_Alien_Idle, // EN_INVADEPOH_DEMO_ALIEN_CUEID_IDLE
    FUN_0033060c,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_1
    FUN_0033060c,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_2
    FUN_0033060c,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_3
    FUN_0033060c,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_4
    FUN_0033060c,               // EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_5
};

static EnInvadepohDemoFunc sRomaniCueActionCsFuncs[EN_INVADEPOH_DEMO_ROMANI_CUEID_MAX] = {
    FUN_00249bb8,                // EN_INVADEPOH_DEMO_ROMANI_CUEID_DO_NOTHING
    EnInvadepohDemo_Romani_Idle, // EN_INVADEPOH_DEMO_ROMANI_CUEID_IDLE
    FUN_00529e58,                // EN_INVADEPOH_DEMO_ROMANI_CUEID_FOLLOW_PATH
};

static EnInvadepohDemoFunc sCowCueActionCsFuncs[EN_INVADEPOH_DEMO_COW_CUEID_MAX] = {
    FUN_00249bb8,                   // EN_INVADEPOH_DEMO_COW_CUEID_DO_NOTHING
    EnInvadepohDemo_Cow_Idle,       // EN_INVADEPOH_DEMO_COW_CUEID_IDLE
    EnInvadepohDemo_Cow_FollowPath, // EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1
    EnInvadepohDemo_Cow_FollowPath, // EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_2
    EnInvadepohDemo_Cow_FollowPath, // EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_3
};

static EnInvadepohDemoFunc sUfoCueActionCsFuncs[EN_INVADEPOH_DEMO_UFO_CUEID_MAX] = {
    FUN_00249bb8,                   // EN_INVADEPOH_DEMO_UFO_CUEID_DO_NOTHING
    EnInvadepohDemo_Ufo_Idle,       // EN_INVADEPOH_DEMO_UFO_CUEID_IDLE_1
    EnInvadepohDemo_Ufo_FollowPath, // EN_INVADEPOH_DEMO_UFO_CUEID_FOLLOW_PATH
    EnInvadepohDemo_Ufo_Idle,       // EN_INVADEPOH_DEMO_UFO_CUEID_IDLE_2
    FUN_005925ec,                   // EN_INVADEPOH_DEMO_UFO_CUEID_KILL, MM3D's
};

static EnInvadepohDemoFunc sDrawFuncs[EN_INVADEPOH_DEMO_TYPE_MAX] = {
    FUN_00247c94,                 // EN_INVADEPOH_DEMO_TYPE_ALIEN
    FUN_00529e2c,                 // EN_INVADEPOH_DEMO_TYPE_ROMANI
    FUN_00531028,                 // EN_INVADEPOH_DEMO_TYPE_COW
    FUN_0054591c,                 // EN_INVADEPOH_DEMO_TYPE_UFO
    EnInvadepohDemo_CowTail_Draw, // EN_INVADEPOH_DEMO_TYPE_COW_TAIL
};

static InitChainEntry sAlienInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 500, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 600, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 6000, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_STOP),
};

static InitChainEntry sRomaniInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(lockOnArrowOffset, 1500, ICHAIN_CONTINUE),
    ICHAIN_U8(attentionRangeType, ATTENTION_RANGE_6, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_STOP),
};

static InitChainEntry sCowInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 200, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 300, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_STOP),
};

static InitChainEntry sUfoInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE), ICHAIN_F32(cullingVolumeScale, 1000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 1000, ICHAIN_CONTINUE),  ICHAIN_VEC3S(shape.rot, 0, ICHAIN_CONTINUE),
    ICHAIN_F32(terminalVelocity, -100, ICHAIN_CONTINUE),       ICHAIN_VEC3F_DIV1000(scale, 800, ICHAIN_STOP),
};

static InitChainEntry sCowTailInitChain[] = {
    ICHAIN_F32(cullingVolumeDistance, 20000, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeScale, 100, ICHAIN_CONTINUE),
    ICHAIN_F32(cullingVolumeDownward, 100, ICHAIN_CONTINUE),
    ICHAIN_VEC3F_DIV1000(scale, 10, ICHAIN_STOP),
};

// MM3D's eye beam matrices are 3x4.
MtxF sInvadepohDemoAlienLeftEyeBeamMtxF;
MtxF sInvadepohDemoAlienRightEyeBeamMtxF;

void EnInvadepohDemo_Cow_FollowPath(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        if (((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1) && (play->csCtx.curFrame == 515)) ||
            ((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_2) && (play->csCtx.curFrame == 632)) ||
            ((self->cueId == EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_3) && (play->csCtx.curFrame == 782))) {
            Actor_PlaySfx(&self->actor, NA_SE_EV_COW_CRY);
        }

        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            EnInvadepohDemo_Cow_UpdateCommon(self, play);
        }
    }
}

void FUN_0033060c(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            FUN_004cfab0(&self->skelAnime);
        }
    }
}

void FUN_00529e58(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        } else {
            FUN_004cfab0(&self->skelAnime);
        }
    }
}

void EnInvadepohDemo_Ufo_FollowPath(EnInvadepohDemo* self, PlayState* play) {
    Path* path = &play->setupPathList[self->pathIndex];
    s32 pathCount = path->count;
    Vec3s* points = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    Vec3f point;

    if (pathCount != 0) {
        self->ufoRotZ += 0x258;
        Math_Vec3s_ToVec3f(&point, &points[self->pointIndex]);
        if (Math_Vec3f_StepTo(&self->actor.world.pos, &point, self->speed) < self->speed) {
            self->pointIndex++;
            if (self->pointIndex >= pathCount) {
                Actor_Kill(&self->actor);
            }
        }
    }
}

void EnInvadepohDemo_Alien_Init(EnInvadepohDemo* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, sAlienInitChain);
    self->actor.flags = ACTOR_FLAG_UPDATE_CULLING_DISABLED | ACTOR_FLAG_IGNORE_QUAKE | ACTOR_FLAG_MINIMAP_ICON_ENABLED;
    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_UCH);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actionFunc = EnInvadepohDemo_Alien_WaitForObject;
}

void EnInvadepohDemo_Romani_Init(EnInvadepohDemo* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, sRomaniInitChain);
    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_MA1);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actionFunc = EnInvadepohDemo_Romani_WaitForObject;
}

#ifdef NON_MATCHING
// self and play swap r4 and r5 (the game keeps self in r4 and play in r5).
void EnInvadepohDemo_Cow_Init(EnInvadepohDemo* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, sCowInitChain);
    Actor_SpawnAsChild(&play->actorCtx, &self->actor, play, ACTOR_EN_INVADEPOH_DEMO, 0.0f, 0.0f, 0.0f, 0, 0, 0,
                       EN_INVADEPOH_DEMO_TYPE_COW_TAIL);
    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_COW);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actionFunc = EnInvadepohDemo_Cow_WaitForObject;
}
#endif

// MM3D's UFO is a model of gameplay_keep's archive (file 163) playing its material animation 74, where mm draws a
// display list.
void EnInvadepohDemo_Ufo_Init(EnInvadepohDemo* self, PlayState* play) {
    ZARInfo* zarInfo;
    void* cmb;
    AnimPlayer* anim;

    Actor_ProcessInitChain(&self->actor, sUfoInitChain);
    self->actionFunc = EnInvadepohDemo_SelectCueAction;
    self->drawFlags |= DRAW_FLAG_SHOULD_DRAW;
    zarInfo = &Object_GetLoadedEntry(play, Object_GetSlot(&play->objectCtx, GAMEPLAY_KEEP))->zarInfo;
    cmb = ZARInfo_GetCMBByIndex(zarInfo, 163, 1);
    self->model = (Model*)FUN_001fd6f4(FUN_001f19e8(), cmb, self->actor.unk_17C);
    self->model->materialAnim->SetAnim(FUN_001f269c(zarInfo, 74));
    self->model->materialAnim->SetSpeed(1.0f);
    self->model->materialAnim->SetLoop(true);
}

void EnInvadepohDemo_CowTail_Init(EnInvadepohDemo* self, PlayState* play) {
    Actor_ProcessInitChain(&self->actor, sCowTailInitChain);
    self->objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_COW);
    if (self->objectSlot < 0) {
        Actor_Kill(&self->actor);
        return;
    }

    self->actionFunc = EnInvadepohDemo_CowTail_WaitForObject;
}

void EnInvadepohDemo_Cow_Destroy(EnInvadepohDemo* self, PlayState* play) {
    Actor* thisx = &self->actor;

    if (thisx->child != NULL) {
        thisx->child->parent = NULL;
    }

    FUN_001fd148(&self->skelAnime);
    Actor_Kill(thisx->child);
}

void EnInvadepohDemo_CowTail_Destroy(EnInvadepohDemo* self, PlayState* play) {
    if (self->actor.parent != NULL) {
        self->actor.parent->child = NULL;
    }

    FUN_001fd148(&self->skelAnime);
}

void EnInvadepohDemo_Alien_Idle(EnInvadepohDemo* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
}

void EnInvadepohDemo_Romani_Idle(EnInvadepohDemo* self, PlayState* play) {
    FUN_004cfab0(&self->skelAnime);
}

void EnInvadepohDemo_Cow_Idle(EnInvadepohDemo* self, PlayState* play) {
    EnInvadepohDemo_Cow_UpdateCommon(self, play);
}

void EnInvadepohDemo_Ufo_Idle(EnInvadepohDemo* self, PlayState* play) {
    self->ufoRotZ += 0x258;
    Actor_PlaySfx_Flagged(&self->actor, 0x100040B);
}

static const char sUfoCsName[0x20] = "romani_invader.jdb";

#ifdef NON_MATCHING
// play and the cutscene id / cue swap r5 and r6 (19 words off); otherwise as the game, with MM3D's UFO block.
void EnInvadepohDemo_SelectCueAction(EnInvadepohDemo* self, PlayState* play) {
    CsCmdActorCue* cue;
    s32 cueIdOffset;

    if (Cutscene_IsCueInChannel(play, sCueTypes[self->type])) {
        if (self->type == EN_INVADEPOH_DEMO_TYPE_UFO) {
            s32 csId = FUN_001b2468(sUfoCsName, play);

            if ((csId == CutsceneManager_GetCurrentCsId()) && (csId != CS_ID_NONE) && (play->csCtx.curFrame == 1377)) {
                Audio_PlaySfx(0x10007A0);
                SET_WEEKEVENTREG(WEEKEVENTREG_89_10);
            }
        }

        self->cueChannel = Cutscene_GetCueChannel(play, sCueTypes[self->type]);
        cue = play->csCtx.actorCues[self->cueChannel];

        switch (self->type) {
            case EN_INVADEPOH_DEMO_TYPE_UFO:
                if (self->cueId != cue->id) {
                    if (cue->id == EN_INVADEPOH_DEMO_UFO_CUEID_FOLLOW_PATH) {
                        Actor_PlaySfx(&self->actor, 0x10003D2);
                    }

                    self->cueId = cue->id;
                }
                break;

            case EN_INVADEPOH_DEMO_TYPE_ROMANI:
                if (self->cueId != cue->id) {
                    self->cueId = cue->id;
                }
                break;

            case EN_INVADEPOH_DEMO_TYPE_ALIEN:
                if (cue->id >= EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_1) {
                    cueIdOffset = cue->id - EN_INVADEPOH_DEMO_ALIEN_CUEID_FOLLOW_PATH_1;
                    if (self->cueIdOffset != cueIdOffset) {
                        break;
                    }
                }

                if (self->cueId != cue->id) {
                    self->cueId = cue->id;
                }
                break;

            case EN_INVADEPOH_DEMO_TYPE_COW:
                if (cue->id >= EN_INVADEPOH_DEMO_COW_CUEID_FOLLOW_PATH_1) {
                    cueIdOffset = cue->id - EN_INVADEPOH_DEMO_COW_CUEID_IDLE;
                    if (self->cueIdOffset != cueIdOffset) {
                        break;
                    }
                }

                if (self->cueId != cue->id) {
                    self->cueId = cue->id;
                }
                break;

            default:
                break;
        }

        switch (self->type) {
            case EN_INVADEPOH_DEMO_TYPE_UFO:
                sUfoCueActionCsFuncs[self->cueId](self, play);
                break;

            case EN_INVADEPOH_DEMO_TYPE_ALIEN:
                sAlienCueActionCsFuncs[self->cueId](self, play);
                break;

            case EN_INVADEPOH_DEMO_TYPE_ROMANI:
                sRomaniCueActionCsFuncs[self->cueId](self, play);
                break;

            case EN_INVADEPOH_DEMO_TYPE_COW:
                sCowCueActionCsFuncs[self->cueId](self, play);
                break;

            default:
                break;
        }
    }
}
#endif

#ifdef NON_MATCHING
// Register allocation differs (the game keeps limbMtx in r4 and the offset's address in r5) and armcc reloads the
// matrix base, 11 words longer.
void EnInvadepohDemo_Alien_PostLimbDraw(void* arg0, s32 limbIndex, MtxF* limbMtx) {
    if (limbIndex == 10) {
        Vec3f translation;

        FUN_001fe8a0(&sInvadepohDemoAlienLeftEyeBeamMtxF, limbMtx);
        translation.x = (sAlienEyeBeamOffsetX + 68.145f) * 40.0f;
        translation.y = 77.954f * 40.0f;
        translation.z = 17.328f * 40.0f;
        FUN_0020bba4(&sInvadepohDemoAlienLeftEyeBeamMtxF, &sInvadepohDemoAlienLeftEyeBeamMtxF, &translation);
        FUN_0022ae28(&sInvadepohDemoAlienLeftEyeBeamMtxF, MTXMODE_APPLY, BINANG_TO_RAD(-0x53ED));
        FUN_00226120(&sInvadepohDemoAlienLeftEyeBeamMtxF, MTXMODE_APPLY, BINANG_TO_RAD(-0x3830));
        sInvadepohDemoAlienLeftEyeBeamMtxF.mf[0][2] *= 1.5f;
        sInvadepohDemoAlienLeftEyeBeamMtxF.mf[1][2] *= 1.5f;
        sInvadepohDemoAlienLeftEyeBeamMtxF.mf[2][2] *= 1.5f;

        FUN_001fe8a0(&sInvadepohDemoAlienRightEyeBeamMtxF, limbMtx);
        translation.x = (sAlienEyeBeamOffsetX + 68.145f) * 40.0f;
        translation.y = 77.954f * 40.0f;
        translation.z = -17.328f * 40.0f;
        FUN_0020bba4(&sInvadepohDemoAlienRightEyeBeamMtxF, &sInvadepohDemoAlienRightEyeBeamMtxF, &translation);
        FUN_0022ae28(&sInvadepohDemoAlienRightEyeBeamMtxF, MTXMODE_APPLY, BINANG_TO_RAD(-0x53ED));
        FUN_00226120(&sInvadepohDemoAlienRightEyeBeamMtxF, MTXMODE_APPLY, BINANG_TO_RAD(-0x47D0));
        sInvadepohDemoAlienRightEyeBeamMtxF.mf[0][2] *= 1.5f;
        sInvadepohDemoAlienRightEyeBeamMtxF.mf[1][2] *= 1.5f;
        sInvadepohDemoAlienRightEyeBeamMtxF.mf[2][2] *= 1.5f;
    }
}
#endif

void EnInvadepohDemo_CowTail_Draw(EnInvadepohDemo* self, PlayState* play) {
    SkelAnime_DrawOpa(&self->skelAnime, &self->actor.modelMtx, NULL, NULL, &self->actor, 0);
}

void FUN_00538ea4(EnInvadepohDemo* self, PlayState* play) {
    if (self->model != NULL) {
        FUN_001ee4b4(FUN_001f19e8(), self->model);
        self->model = NULL;
    }
}

#ifdef NON_MATCHING
// The game keeps a pool base in r4 and stores pointIndex and objectSlot with one stm off a second base; armcc uses
// writeback (27 words off).
void EnInvadepohDemo_Init(Actor* thisx, PlayState* play) {
    s32 pad;
    EnInvadepohDemo* self = (EnInvadepohDemo*)thisx;

    self->cueIdOffset = EN_INVADEPOH_DEMO_GET_CUEID_OFFSET(&self->actor);
    self->type = EN_INVADEPOH_DEMO_GET_TYPE(&self->actor);
    if ((self->type < EN_INVADEPOH_DEMO_TYPE_ALIEN) || (self->type > EN_INVADEPOH_DEMO_TYPE_COW_TAIL)) {
        Actor_Kill(&self->actor);
        return;
    }

    if (self->type == EN_INVADEPOH_DEMO_TYPE_UFO) {
        self->actor.world.rot.z = 0;
        self->speed = EN_INVADEPOH_DEMO_GET_SPEED(&self->actor);
        self->actor.shape.rot.z = self->actor.world.rot.z;
    } else {
        self->actor.world.rot.z = 0;
        self->speed = EN_INVADEPOH_DEMO_GET_SPEED(&self->actor) / 10.0f;
        self->actor.shape.rot.z = self->actor.world.rot.z;
    }

    self->drawFlags = 0;
    self->cueId = EN_INVADEPOH_DEMO_CUEID_NONE;
    self->ufoRotZ = 0;
    self->pathIndex = EN_INVADEPOH_DEMO_GET_PATH_INDEX(&self->actor);
    self->pointIndex = 0;
    self->objectSlot = OBJECT_SLOT_NONE;
    sInitFuncs[self->type](self, play);
}
#endif

void FUN_004d9d98(Actor* thisx, PlayState* play) {
    s32 pad;
    EnInvadepohDemo* self = (EnInvadepohDemo*)thisx;

    sDestroyFuncs[self->type](self, play);
}

void EnInvadepohDemo_Draw(Actor* thisx, PlayState* play) {
    s32 pad;
    EnInvadepohDemo* self = (EnInvadepohDemo*)thisx;

    if ((self->cueId != EN_INVADEPOH_DEMO_CUEID_NONE) && (self->drawFlags & DRAW_FLAG_SHOULD_DRAW)) {
        sDrawFuncs[self->type](self, play);
    }
}
}
