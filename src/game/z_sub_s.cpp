/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_sub_s.c. Function bodies unchanged but for SubS_ArePlayerAndActorFacing's inner comparison, which MM3D
 * writes the other way round (`(s16)playerYawRange > playerYaw`). ActorPathing is in include/z3Dsubs.h.
 * SubS_GetDistSqAndOrientPoints is static: MM3D inlines it into SubS_MoveActorToPoint. SubS_ChangeAnimationBySpeedInfo
 * calls Animation_GetLastFrame as MM3D's FUN_00240c08(skelAnime, animation), the skeleton first, and Animation_Change
 * as FUN_0046bf8c. */
#include "global.h"

extern "C" {

void SubS_TimePathing_FillKnots(f32 knots[], s32 order, s32 numPoints) {
    s32 i;
    f32 val = 0.0f;

    for (i = 0; i < numPoints; i++) {
        if ((i >= order) && (i < (numPoints - order + 1))) {
            val += 1.0f;
        }
        knots[i] = val;
    }
}

s32 SubS_AngleDiffLessEqual(s16 angleA, s16 threshold, s16 angleB) {
    return (ABS_ALT(BINANG_SUB(angleB, angleA)) <= threshold) ? true : false;
}

s32 SubS_StartCutscene(Actor* actor, s16 nextCsId, s16 curCsId, s32 type) {
    s32 isStarted = false;

    if ((curCsId != CS_ID_NONE) && (CutsceneManager_GetCurrentCsId() == curCsId)) {
        CutsceneManager_Stop(curCsId);
        CutsceneManager_Queue(nextCsId, 1);
    } else if (CutsceneManager_IsNext(nextCsId, 0)) {
        switch (type) {
            case SUBS_CUTSCENE_WITH_PLAYER:
                CutsceneManager_StartWithPlayerCs(nextCsId, actor);
                break;

            case SUBS_CUTSCENE_NORMAL:
                CutsceneManager_Start(nextCsId, actor);
                break;

            case SUBS_CUTSCENE_WITH_PLAYER_SET_FLAG:
                CutsceneManager_StartWithPlayerCsAndSetFlag(nextCsId, actor);
                break;

            default:
                break;
        }
        isStarted = true;
    } else {
        CutsceneManager_Queue(nextCsId, 1);
    }

    return isStarted;
}

#ifdef NON_MATCHING
// 5 words off: the cleared flags and prevFlags are in r1 and r0 the other way round, and the flags are stored a step
// later.
s32 SubS_ActorPathing_Update(PlayState* play, ActorPathing* actorPath, ActorPathingComputeFunc computePointInfoFunc,
                             ActorPathingUpdateFunc updateActorInfoFunc, ActorPathingUpdateFunc moveFunc,
                             ActorPathingUpdateFunc setNextPointFunc) {
    s32 shouldSetNextPoint;
    s32 reupdate;

    actorPath->computePointInfoFunc = computePointInfoFunc;
    actorPath->updateActorInfoFunc = updateActorInfoFunc;
    actorPath->moveFunc = moveFunc;
    actorPath->setNextPointFunc = setNextPointFunc;
    actorPath->flags &= ~ACTOR_PATHING_REACHED_TEMPORARY;
    reupdate = false;
    if (actorPath->flags & ACTOR_PATHING_MOVE_BACKWARDS) {
        if (!(actorPath->prevFlags & ACTOR_PATHING_MOVE_BACKWARDS)) {
            actorPath->curPointIndex--;
        }
    } else if (actorPath->prevFlags & ACTOR_PATHING_MOVE_BACKWARDS) {
        actorPath->curPointIndex++;
    }
    do {
        shouldSetNextPoint = false;
        if (actorPath->computePointInfoFunc != NULL) {
            actorPath->computePointInfoFunc(play, actorPath);
        }
        if (actorPath->updateActorInfoFunc != NULL) {
            shouldSetNextPoint = actorPath->updateActorInfoFunc(play, actorPath);
        }
        if (shouldSetNextPoint) {
            if (actorPath->setNextPointFunc != NULL) {
                reupdate = actorPath->setNextPointFunc(play, actorPath);
            }
        } else if (actorPath->moveFunc != NULL) {
            reupdate = actorPath->moveFunc(play, actorPath);
        }
    } while (reupdate);
    actorPath->prevFlags = actorPath->flags;
    return false;
}
#endif

void SubS_ActorPathing_ComputePointInfo(PlayState* play, ActorPathing* actorPath) {
    Vec3f diff;

    actorPath->curPoint.x = actorPath->points[actorPath->curPointIndex].x + actorPath->pointOffset.x;
    actorPath->curPoint.y = actorPath->points[actorPath->curPointIndex].y + actorPath->pointOffset.y;
    actorPath->curPoint.z = actorPath->points[actorPath->curPointIndex].z + actorPath->pointOffset.z;
    diff.x = actorPath->curPoint.x - actorPath->worldPos->x;
    diff.y = actorPath->curPoint.y - actorPath->worldPos->y;
    diff.z = actorPath->curPoint.z - actorPath->worldPos->z;
    actorPath->distSqToCurPointXZ = Math3D_Dist1DSq(diff.x, diff.z);
    actorPath->distSqToCurPoint = Math3D_Vec3fMagnitudeSq(&diff);
    actorPath->rotToCurPoint.y = Math_Atan2S_XY(diff.z, diff.x);
    actorPath->rotToCurPoint.x = Math_Atan2S_XY(sqrtf(actorPath->distSqToCurPointXZ), -diff.y);
    actorPath->rotToCurPoint.z = 0;
}

s32 SubS_ActorPathing_SetNextPoint(PlayState* play, ActorPathing* actorPath) {
    s32 reupdate = true;

    Math_Vec3f_Copy(&actorPath->prevPoint, &actorPath->curPoint);
    if (!(actorPath->flags & ACTOR_PATHING_MOVE_BACKWARDS)) {
        if (actorPath->curPointIndex >= actorPath->endPointIndex) {
            if (actorPath->flags & ACTOR_PATHING_RETURN_TO_START) {
                actorPath->curPointIndex = actorPath->begPointIndex;
            } else if (actorPath->flags & ACTOR_PATHING_SWITCH_DIRECTION) {
                actorPath->flags |= ACTOR_PATHING_MOVE_BACKWARDS;
            } else {
                reupdate = false;
            }
            actorPath->flags |= ACTOR_PATHING_REACHED_END;
        } else {
            actorPath->curPointIndex++;
        }
        actorPath->flags |= ACTOR_PATHING_REACHED_POINT;
    } else {
        if (actorPath->begPointIndex >= actorPath->curPointIndex) {
            if (actorPath->flags & ACTOR_PATHING_RETURN_TO_START) {
                actorPath->curPointIndex = actorPath->endPointIndex;
            } else if (actorPath->flags & ACTOR_PATHING_SWITCH_DIRECTION) {
                actorPath->flags &= ~ACTOR_PATHING_MOVE_BACKWARDS;
            } else {
                reupdate = false;
            }
            actorPath->flags |= ACTOR_PATHING_REACHED_END;
        } else {
            actorPath->curPointIndex--;
        }
    }
    actorPath->flags |= ACTOR_PATHING_REACHED_POINT;
    return reupdate;
}

s32 SubS_FillCutscenesList(Actor* actor, s16 csIdList[], s16 numCutscenes) {
    s16 csId;
    s32 i;

    for (i = 0; i < numCutscenes; i++) {
        csIdList[i] = CS_ID_NONE;
    }

    csId = actor->csId;
    i = 0;

    while (csId != CS_ID_NONE) {
        // Note: Infinite loop if numCutscenes is less than possible additional csIdList
        if (i < numCutscenes) {
            csIdList[i] = csId;
            csId = CutsceneManager_GetAdditionalCsId(csId);
            i++;
        }
    }

    return i;
}

static s16 SubS_GetDistSqAndOrientPoints(Vec3f* vecA, Vec3f* vecB, f32* distSq) {
    f32 diffX = vecA->x - vecB->x;
    f32 diffZ = vecA->z - vecB->z;

    *distSq = SQ(diffX) + SQ(diffZ);
    return Math_Atan2S(diffX, diffZ);
}

s32 SubS_MoveActorToPoint(Actor* actor, Vec3f* point, s16 rotStep) {
    Vec3f offsetBefore;
    Vec3f offsetAfter;
    f32 distSqBefore;
    f32 distSqAfter;

    Actor_WorldToActorCoords(actor, &offsetBefore, point);
    Math_SmoothStepToS(&actor->world.rot.y, SubS_GetDistSqAndOrientPoints(point, &actor->world.pos, &distSqBefore), 4,
                       rotStep, 1);
    actor->shape.rot.y = actor->world.rot.y;
    Actor_MoveWithGravity(actor);
    Actor_WorldToActorCoords(actor, &offsetAfter, point);
    SubS_GetDistSqAndOrientPoints(point, &actor->world.pos, &distSqAfter);
    return ((offsetBefore.z > 0.0f) && (offsetAfter.z <= 0.0f)) ? true : false;
}

Actor* SubS_FindActor(PlayState* play, Actor* actorListStart, u8 actorCategory, s16 actorId) {
    Actor* actor = actorListStart;

    if (actor == NULL) {
        actor = play->actorCtx.actorLists[actorCategory].head;
    }

    while ((actor != NULL) && (actorId != actor->id)) {
        actor = actor->next;
    }

    return actor;
}

s32 SubS_CopyPointFromPathCheckBounds(Path* path, s32 pointIndex, Vec3f* dst) {
    Vec3s* point;

    if ((path == NULL) || (pointIndex >= path->count) || (pointIndex < 0)) {
        return false;
    }

    point = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    point = &point[pointIndex];
    dst->x = point->x;
    dst->y = point->y;
    dst->z = point->z;
    return true;
}

s32 SubS_CopyPointFromPath(Path* path, s32 pointIndex, Vec3f* dst) {
    Vec3s* point;

    if (path == NULL) {
        return false;
    }

    point = (Vec3s*)Lib_SegmentedToVirtual(path->points);
    point = &point[pointIndex];
    dst->x = point->x;
    dst->y = point->y;
    dst->z = point->z;

    return true;
}

s16 SubS_GetDistSqAndOrientPath(Path* path, s32 pointIndex, Vec3f* pos, f32* distSq) {
    Vec3s* point;
    f32 diffX = 0.0f;
    f32 diffZ = 0.0f;

    if (path != NULL) {
        point = (Vec3s*)Lib_SegmentedToVirtual(path->points);
        point = &point[pointIndex];
        diffX = point->x - pos->x;
        diffZ = point->z - pos->z;
    }

    *distSq = SQ(diffX) + SQ(diffZ);
    return Math_Atan2S(diffX, diffZ);
}

s32 SubS_CopyPointFromPathList(Path* paths, s32 pathIndex, s32 pointIndex, Vec3f* dst) {
    Path* path = &paths[pathIndex];
    Vec3s* point = &((Vec3s*)Lib_SegmentedToVirtual(path->points))[pointIndex];

    dst->x = point->x;
    dst->y = point->y;
    dst->z = point->z;

    return false;
}

s8 SubS_IsObjectLoaded(s8 objectSlot, PlayState* play) {
    return !Object_IsLoaded(&play->objectCtx, objectSlot) ? false : true;
}

s8 SubS_GetObjectSlot(s16 objectId, PlayState* play) {
    return Object_GetSlot(&play->objectCtx, objectId);
}

Path* SubS_GetAdditionalPath(PlayState* play, u8 pathIndex, s32 limit) {
    Path* path;
    s32 i = 0;

    do {
        path = &play->setupPathList[pathIndex];
        if (i >= limit) {
            break;
        }
        pathIndex = path->additionalPathIndex;
        i++;
    } while (pathIndex != ADDITIONAL_PATH_INDEX_NONE);

    return path;
}

Actor* SubS_FindNearestActor(Actor* actor, PlayState* play, u8 actorCategory, s16 actorId) {
    Actor* actorIter = NULL;
    Actor* actorTmp;
    f32 dist;
    Actor* closestActor = NULL;
    f32 minDist = 99999.0f;
    s32 isSetup = false;

    do {
        actorIter = SubS_FindActor(play, actorIter, actorCategory, actorId);

        actorTmp = actorIter;
        if (actorTmp == NULL) {
            break;
        }
        actorIter = actorTmp;

        if (actorIter != actor) {
            dist = Actor_WorldDistXYZToActor(actor, actorIter);
            if (!isSetup || dist < minDist) {
                closestActor = actorIter;
                minDist = dist;
                isSetup = true;
            }
        }

        actorIter = actorIter->next;
    } while (actorIter != NULL);

    return closestActor;
}
#ifdef NON_MATCHING
// 6 words off: the rounding's 0.5 is accumulated in s1 where the game uses s0. MM3D counts gameplayFrames at 30 a
// second and scales them back to the N64's 20 for the fidget angles.
s32 SubS_UpdateFidgetTables(PlayState* play, s16* fidgetTableY, s16* fidgetTableZ, s32 tableLen) {
    u32 frames = play->gameplayFrames;
    s32 n64Frames = (frames > 0) ? (s32)(frames * 2.0f / 3.0f + 0.5f) : (s32)(frames * 2.0f / 3.0f - 0.5f);
    s32 i;

    for (i = 0; i < tableLen; i++) {
        fidgetTableY[i] = (i * 50 + 0x814) * n64Frames;
        fidgetTableZ[i] = (i * 50 + 0x940) * n64Frames;
    }

    return true;
}
#endif

s32 SubS_ArePlayerAndActorFacing(PlayState* play, Actor* actor, void* data) {
    Player* player = GET_PLAYER(play);
    Vec3s* yawRanges = (Vec3s*)data;
    s16 playerYaw = ABS(BINANG_SUB(Actor_WorldYawTowardActor(&player->actor, actor), player->actor.shape.rot.y));
    s16 actorYaw = ABS(BINANG_SUB(actor->yawTowardsPlayer, actor->shape.rot.y));
    s32 areFacing = false;
    s32 actorYawRange = ABS(yawRanges->y);
    s32 playerYawRange;

    if (actorYaw < (s16)actorYawRange) {
        playerYawRange = ABS(yawRanges->x);
        if ((s16)playerYawRange > playerYaw) {
            areFacing = true;
        }
    }

    return areFacing;
}

void SubS_ChangeAnimationBySpeedInfo(SkelAnime* skelAnime, AnimationSpeedInfo* animationInfo, s32 nextAnimIndex,
                                     s32* curAnimIndex) {
    AnimationSpeedInfo* animation = &animationInfo[nextAnimIndex];
    f32 startFrame = skelAnime->curFrame;
    f32 endFrame;
    f32 morphFrames;

    if ((*curAnimIndex < 0) || (nextAnimIndex == *curAnimIndex)) {
        morphFrames = 0.0f;
        if (*curAnimIndex < 0) {
            startFrame = 0.0f;
        }
    } else {
        morphFrames = animation->morphFrames;
        if (nextAnimIndex != *curAnimIndex) {
            startFrame = 0.0f;
        }
    }
    if (animation->playSpeed >= 0.0f) {
        endFrame = FUN_00240c08(skelAnime, animation->animation);
    } else {
        startFrame = FUN_00240c08(skelAnime, animation->animation);
        endFrame = 0.0f;
    }
    FUN_0046bf8c(skelAnime, animation->animation, animation->playSpeed, startFrame, endFrame, animation->mode,
                 morphFrames);
    *curAnimIndex = nextAnimIndex;
}
}
