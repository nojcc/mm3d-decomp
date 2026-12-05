/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sub_s.c.
 * Function bodies unchanged; ActorPathing is in include/z3Dsubs.h. */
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
}
