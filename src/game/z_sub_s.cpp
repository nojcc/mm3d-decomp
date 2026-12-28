/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_sub_s.c. Function bodies unchanged but for SubS_ArePlayerAndActorFacing's inner comparison, which MM3D
 * writes the other way round (`(s16)playerYawRange > playerYaw`). ActorPathing is in include/z3Dsubs.h.
 * SubS_GetDistSqAndOrientPoints is static: MM3D inlines it into SubS_MoveActorToPoint. SubS_ChangeAnimationBySpeedInfo
 * calls Animation_GetLastFrame as MM3D's FUN_00240c08(skelAnime, animation), the skeleton first, and Animation_Change
 * as FUN_0046bf8c.
 * SubS_ChangeAnimationByInfoS calls FUN_00240c08 and FUN_0046bf8c as SubS_ChangeAnimationBySpeedInfo does.
 * SubS_FindActorCustom tests actorIter for NULL (mm tests actorListStart, which it holds), as SubS_FindActor does.
 * SubS_UpdateLimb (NON_MATCHING) takes the matrix as a seventh argument and calls FUN_00224540 and FUN_002272ec on it
 * (mm's Matrix_MultVec3f, Matrix_Get and Matrix_MtxFToYXZRot on the current matrix).
 * SubS_ComputeTrackPointRot (NON_MATCHING) does not scale the step by gFramerateDivisorHalf, and tests
 * `prevRotStep > -stepMin` (mm's `-stepMin < prevRotStep`). SubS_TrackPointStep (NON_MATCHING) tests
 * `(s16)ABS(yaw) <= BINANG_ADD(...)` (mm's `BINANG_ADD(...) >= (s16)ABS(yaw)`), and the same for the pitch.
 * FUN_00289f84 is mm's SubS_ActorPathing_MoveWithoutGravityReverse; it calls FUN_004b15ec (mm's
 * Actor_MoveWithoutGravityReverse).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6).
 */
#include "global.h"
#include "game/actors/En_Door/z_en_door.h"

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
    f32 startFrame = skelAnime->unk_3C.curFrame;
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

s32 SubS_ChangeAnimationByInfoS(SkelAnime* skelAnime, AnimationInfoS* animationInfo, s32 animIndex) {
    s32 endFrame;
    s32 startFrame;

    animationInfo += animIndex;
    endFrame = animationInfo->endFrame;
    if (animationInfo->endFrame < 0) {
        endFrame = FUN_00240c08(skelAnime, animationInfo->animation);
    }
    startFrame = animationInfo->startFrame;
    if ((startFrame >= endFrame) || (startFrame < 0)) {
        return false;
    }
    if (animationInfo->playSpeed < 0.0f) {
        SWAP(s32, endFrame, startFrame);
    }
    FUN_0046bf8c(skelAnime, animationInfo->animation, animationInfo->playSpeed, startFrame, endFrame,
                 animationInfo->mode, animationInfo->morphFrames);
    return true;
}

Actor* SubS_FindActorCustom(PlayState* play, Actor* actor, Actor* actorListStart, u8 actorCategory, s16 actorId,
                            void* verifyData, VerifyFindActorFunc verifyActorFunc) {
    Actor* actorIter = actorListStart;

    if (actorIter == NULL) {
        actorIter = play->actorCtx.actorLists[actorCategory].head;
    }

    while ((actorIter != NULL) &&
           ((actorId != actorIter->id) ||
            ((actorId == actorIter->id) &&
             ((verifyActorFunc == NULL) ||
              ((verifyActorFunc != NULL) && !verifyActorFunc(play, actor, actorIter, verifyData)))))) {
        actorIter = actorIter->next;
    }

    return actorIter;
}

EnDoor* SubS_FindScheduleDoor(PlayState* play, s32 schType) {
    Actor* actor = NULL;
    EnDoor* door;

    while (true) {
        actor = SubS_FindActor(play, actor, ACTORCAT_DOOR, ACTOR_EN_DOOR);
        door = (EnDoor*)actor;

        if (door == NULL) {
            break;
        }

        if ((door->doorType == ENDOOR_TYPE_SCHEDULE) && (door->typeVar.schType == (u8)schType)) {
            break;
        }

        if (actor->next == NULL) {
            door = NULL;
            break;
        }

        actor = actor->next;
    }

    return door;
}

#ifdef NON_MATCHING
// 6 words off: stepRot and the matrix are in r9 and r10 the other way round, and the `stepRot || overrideRot` test
// is scheduled before the copy to pos where the game has it after.
s32 SubS_UpdateLimb(s16 newRotZ, s16 newRotY, Vec3f* pos, Vec3s* rot, s32 stepRot, s32 overrideRot, MtxF* mtx) {
    Vec3f newPos;
    Vec3f zeroVec;
    Vec3s newRot;

    CopyF32(&zeroVec.x, &gZeroVec3f.x);
    CopyF32(&zeroVec.y, &gZeroVec3f.y);
    CopyF32(&zeroVec.z, &gZeroVec3f.z);
    FUN_00224540(&newPos, mtx, &zeroVec);
    FUN_002272ec(mtx, &newRot, false);
    CopyF32(&pos->x, &newPos.x);
    CopyF32(&pos->y, &newPos.y);
    CopyF32(&pos->z, &newPos.z);

    if (!stepRot && !overrideRot) {
        rot->x = newRot.x;
        rot->y = newRot.y;
        rot->z = newRot.z;
        return true;
    }

    if (overrideRot) {
        newRot.z = newRotZ;
        newRot.y = newRotY;
    }

    Math_SmoothStepToS(&rot->x, newRot.x, 3, 0x2AA8, 0xB6);
    Math_SmoothStepToS(&rot->y, newRot.y, 3, 0x2AA8, 0xB6);
    Math_SmoothStepToS(&rot->z, newRot.z, 3, 0x2AA8, 0xB6);
    return true;
}
#endif

#ifdef NON_MATCHING
// 18 words off (with the jump table's relocations): SUBS_OFFER_MODE_GET_ITEM and SUBS_OFFER_MODE_AUTO load
// playerHeightRel and xzDistToPlayer with one VLDM where the game loads them one at a time, and 1.0f is in s2 (the
// game's s1).
s32 SubS_Offer(Actor* actor, PlayState* play, f32 xzRange, f32 yRange, s32 itemId, SubSOfferMode mode) {
    s32 canAccept = false;
    s16 screenPosX;
    s16 screenPosY;
    f32 xzDistToPlayerTemp;

    Actor_GetScreenPos(play, actor, &screenPosX, &screenPosY);

    switch (mode) {
        case SUBS_OFFER_MODE_GET_ITEM:
            yRange = fabsf(actor->playerHeightRel) + 1.0f;
            xzRange = actor->xzDistToPlayer + 1.0f;
            canAccept = Actor_OfferGetItem(actor, play, itemId, xzRange, yRange);
            break;

        case SUBS_OFFER_MODE_NEARBY:
            if ((fabsf(actor->playerHeightRel) <= yRange) && (actor->xzDistToPlayer <= xzRange)) {
                canAccept = Actor_OfferTalkExchange(actor, play, xzRange, yRange, itemId);
            }
            break;

        case SUBS_OFFER_MODE_ONSCREEN:
            //! @bug: Both x and y conditionals are always true, || should be an &&
            if (((screenPosX >= 0) || (screenPosX < SCREEN_WIDTH)) &&
                ((screenPosY >= 0) || (screenPosY < SCREEN_HEIGHT))) {
                canAccept = Actor_OfferTalkExchange(actor, play, xzRange, yRange, itemId);
            }
            break;

        case SUBS_OFFER_MODE_AUTO:
            yRange = fabsf(actor->playerHeightRel) + 1.0f;
            xzRange = actor->xzDistToPlayer + 1.0f;
            xzDistToPlayerTemp = actor->xzDistToPlayer;
            actor->xzDistToPlayer = 0.0f;
            actor->flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
            canAccept = Actor_OfferTalkExchange(actor, play, xzRange, yRange, itemId);
            actor->xzDistToPlayer = xzDistToPlayerTemp;
            break;

        case SUBS_OFFER_MODE_AUTO_TARGETED:
            //! @bug: Both x and y conditionals are always true, || should be an &&
            if (((screenPosX >= 0) || (screenPosX < SCREEN_WIDTH)) &&
                ((screenPosY >= 0) || (screenPosY < SCREEN_HEIGHT)) && (fabsf(actor->playerHeightRel) <= yRange) &&
                (actor->xzDistToPlayer <= xzRange) && actor->isLockedOn) {
                actor->flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                canAccept = Actor_OfferTalkExchange(actor, play, xzRange, yRange, itemId);
            }
            break;

        case SUBS_OFFER_MODE_AUTO_NEARBY_ONSCREEN:
            //! @bug: Both x and y conditionals are always true, || should be an &&
            if (((screenPosX >= 0) || (screenPosX < SCREEN_WIDTH)) &&
                ((screenPosY >= 0) || (screenPosY < SCREEN_HEIGHT)) && (fabsf(actor->playerHeightRel) <= yRange) &&
                (actor->xzDistToPlayer <= xzRange)) {
                actor->flags |= ACTOR_FLAG_TALK_OFFER_AUTO_ACCEPTED;
                canAccept = Actor_OfferTalkExchange(actor, play, xzRange, yRange, itemId);
            }
            break;

        default:
            break;
    }

    return canAccept;
}
#endif

#ifdef NON_MATCHING
// 10 words off: prevRot and -rotMax are in ip and r3 the other way round.
s16 SubS_ComputeTrackPointRot(s16* rot, s16 rotMax, s16 target, f32 slowness, f32 stepMin, f32 stepMax) {
    s16 prevRot = *rot;
    f32 step;
    f32 prevRotStep;

    step = BINANG_TO_DEG(target - *rot);
    prevRotStep = step;
    if (step >= 0.0f) {
        step /= slowness;
        step = CLAMP(step, stepMin, stepMax);
        *rot += DEG_TO_BINANG_ALT2(step);
        if (prevRotStep < stepMin) {
            *rot = target;
        }
        if (rotMax != 0) {
            *rot = CLAMP(*rot, -rotMax, rotMax);
        }
    } else {
        step = (step / slowness) * -1.0f;
        step = CLAMP(step, stepMin, stepMax);
        *rot -= DEG_TO_BINANG_ALT2(step);
        if (prevRotStep > -stepMin) {
            *rot = target;
        }
        if (rotMax != 0) {
            *rot = CLAMP(*rot, -rotMax, rotMax);
        }
    }

    return prevRot - *rot;
}
#endif

#ifdef NON_MATCHING
// 20 words off: the u16 options are loaded and converted to f32 for each SubS_ComputeTrackPointRot call in another
// order (the game loads rotStepMax first).
s32 SubS_TrackPoint(Vec3f* target, Vec3f* focusPos, Vec3s* shapeRot, Vec3s* trackTarget, Vec3s* headRot,
                    Vec3s* torsoRot, TrackOptionsSet* options) {
    s16 pitch;
    s16 yaw;
    s16 pad;
    s16 targetY;
    f32 diffX = target->x - focusPos->x;
    s16 targetX;
    f32 diffZ = target->z - focusPos->z;

    yaw = Math_Atan2S_XY(diffZ, diffX);
    pitch = Math_Atan2S_XY(sqrtf(SQ(diffX) + SQ(diffZ)), target->y - focusPos->y);
    Math_SmoothStepToS(&trackTarget->x, pitch, 4, 0x2710, 0);
    Math_SmoothStepToS(&trackTarget->y, yaw, 4, 0x2710, 0);

    targetX =
        SubS_ComputeTrackPointRot(&headRot->x, options->headRotX.rotMax, trackTarget->x, options->headRotX.slowness,
                                  options->headRotX.rotStepMin, options->headRotX.rotStepMax);
    //! @bug: torsoRotX uses headRotX slowness
    SubS_ComputeTrackPointRot(&torsoRot->x, options->torsoRotX.rotMax, targetX, options->headRotX.slowness,
                              options->torsoRotX.rotStepMin, options->torsoRotX.rotStepMax);

    targetY = trackTarget->y - shapeRot->y;
    SubS_ComputeTrackPointRot(&headRot->y, options->headRotY.rotMax, targetY - torsoRot->y, options->headRotY.slowness,
                              options->headRotY.rotStepMin, options->headRotY.rotStepMax);
    SubS_ComputeTrackPointRot(&torsoRot->y, options->torsoRotY.rotMax, targetY - headRot->y,
                              options->torsoRotY.slowness, options->torsoRotY.rotStepMin,
                              options->torsoRotY.rotStepMax);

    return true;
}
#endif

#ifdef NON_MATCHING
// 9 words off: each clamped head step is stored before `yaw - *headXRotStep` (and the pitch's) is computed for the
// torso's Math_ApproachS, where the game computes it first.
s32 SubS_TrackPointStep(Vec3f* worldPos, Vec3f* focusPos, s16 shapeYRot, Vec3f* yawTarget, Vec3f* pitchTarget,
                        s16* headZRotStep, s16* headXRotStep, s16* torsoZRotStep, s16* torsoXRotStep,
                        u16 headZRotStepMax, u16 headXRotStepMax, u16 torsoZRotStepMax, u16 torsoXRotStepMax) {
    s16 yaw = Math_Vec3f_Yaw(worldPos, yawTarget) - shapeYRot;
    s16 pad;
    s16 pad2;
    s16 pitch = Math_Vec3f_Pitch(focusPos, pitchTarget);

    if ((s16)ABS(yaw) <= BINANG_ADD(headXRotStepMax, torsoXRotStepMax)) {
        Math_ApproachS(headXRotStep, yaw - *torsoXRotStep, 4, 0x2AA8);
        *headXRotStep = CLAMP(*headXRotStep, -headXRotStepMax, headXRotStepMax);
        Math_ApproachS(torsoXRotStep, yaw - *headXRotStep, 4, 0x2AA8);
        *torsoXRotStep = CLAMP(*torsoXRotStep, -torsoXRotStepMax, torsoXRotStepMax);
    } else {
        Math_ApproachS(headXRotStep, 0, 4, 0x2AA8);
        Math_ApproachS(torsoXRotStep, 0, 4, 0x2AA8);
    }

    if ((s16)ABS(pitch) <= BINANG_ADD(headZRotStepMax, torsoZRotStepMax)) {
        Math_ApproachS(headZRotStep, pitch - *torsoZRotStep, 4, 0x2AA8);
        *headZRotStep = CLAMP(*headZRotStep, -headZRotStepMax, headZRotStepMax);
        Math_ApproachS(torsoZRotStep, pitch - *headZRotStep, 4, 0x2AA8);
        *torsoZRotStep = CLAMP(*torsoZRotStep, -torsoZRotStepMax, torsoZRotStepMax);
    } else {
        Math_ApproachS(headZRotStep, 0, 4, 0x2AA8);
        Math_ApproachS(torsoZRotStep, 0, 4, 0x2AA8);
    }

    return true;
}
#endif

void SubS_SetOfferMode(u16* flags, u16 offerMode, u16 mask) {
    *flags = (*flags & ~mask) | offerMode;
}

s32 FUN_00289f84(PlayState* play, ActorPathing* actorPath) {
    FUN_004b15ec(actorPath->actor);
    return false;
}

s32 FUN_005451d4(PlayState* play, ActorPathing* actorPath) {
    Actor_MoveWithGravity(actorPath->actor);
    return false;
}
}
