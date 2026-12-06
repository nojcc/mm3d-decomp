/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0), commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b,
 * src/game/z_actor.cpp. Function bodies unchanged: Actor_Kill, Actor_Find, Actor_IsFacingAndNearPlayer, Actor_SetScale,
 * Actor_WorldDistXZToPoint, Actor_ApplyDamage, Actor_IsFacingPlayer, Actor_WorldYawTowardPoint, ActorShape_Init,
 * ActorShadow_DrawWhiteCircle, ActorShadow_DrawHorse, Actor_ProcessInitChain; Actor_IsFacingAndNearPlayer's
 * yDistToPlayer is MM's playerHeightRel. The Actor fields they read are MM3D's (include/z3Dactor.h). From zeldaret/mm
 * (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c:
 * Actor_WorldPitchTowardPoint and the Flags_* functions (the switch and collectible flags too); Flags_UnsetTreasure has
 * no N64 counterpart and is written like Flags_UnsetClear; Actor_GetSlopeDirection, Actor_WorldDistXYZToActor,
 * Actor_ActorAIsFacingActorB, Actor_ActorAIsFacingAndNearActorB and Actor_TestFloorInDirection, unchanged
 * (Actor_WorldYawTowardActor is static: MM3D inlines it and has no copy of its own); Player_IsFacingActor reads the
 * player as the head of the player category's list, where the N64 game's GET_PLAYER casts it to Player*.
 * Actor_FindSharedMemoryEntry, Player_SetCsAction, Player_SetCsActionWithHaltedActors, Actor_TextboxIsClosing,
 * func_800B8C20, Actor_KillAllWithMissingObject and Actor_OtherIsTargeted are unchanged; ActorListEntry's first is head
 * here. */
#include "global.h"
#include "game/actors/En_Box/z_en_box.h"

extern "C" {

void Actor_Kill(Actor* actor) {
    actor->draw = 0;
    actor->update = 0;
    actor->flags &= ~0x1;
}

Actor* Actor_Find(ActorContext* actorCtx, s32 actorId, s32 actorCategory) {
    Actor* actor = actorCtx->actorLists[actorCategory].head;

    while (actor != NULL) {
        if (actorId == actor->id) {
            return actor;
        }
        actor = actor->next;
    }

    return NULL;
}

s32 Actor_IsFacingAndNearPlayer(Actor* actor, f32 range, s16 maxAngle) {
    const s16 yawDiff = actor->yawTowardsPlayer - actor->shape.rot.y;

    if (ABS(yawDiff) < maxAngle) {
        const f32 xyzDistanceFromLink = __sqrtf(SQ(actor->xzDistToPlayer) + SQ(actor->playerHeightRel));

        if (xyzDistanceFromLink < range) {
            return true;
        }
    }

    return false;
}

void Actor_SetScale(Actor* actor, f32 scale) {
    actor->scale.z = scale;
    actor->scale.y = scale;
    actor->scale.x = scale;
}

f32 Actor_WorldDistXZToPoint(Actor* actor, Vec3f* point) {
    return Math_Vec3f_DistXZ(&actor->world.pos, point);
}

u8 Actor_ApplyDamage(Actor* actor) {
    if (actor->colChkInfo.health <= actor->colChkInfo.damage) {
        actor->colChkInfo.health = 0;
    } else {
        actor->colChkInfo.health -= actor->colChkInfo.damage;
    }

    return actor->colChkInfo.health;
}

s32 Actor_IsFacingPlayer(Actor* actor, s16 angle) {
    s16 yawDiff = actor->yawTowardsPlayer - actor->shape.rot.y;
    return ABS(yawDiff) < angle;
}

s16 Actor_WorldPitchTowardPoint(Actor* actor, Vec3f* point) {
    return Math_Vec3f_Pitch(&actor->world.pos, point);
}

s16 Actor_WorldYawTowardPoint(Actor* actor, Vec3f* point) {
    return Math_Vec3f_Yaw(&actor->world.pos, point);
}

s32 Flags_GetSwitch(PlayState* play, s32 flag) {
    if ((flag > SWITCH_FLAG_NONE) && (flag < 0x80)) {
        return play->actorCtx.sceneFlags.switches[(flag & ~0x1F) >> 5] & (1 << (flag & 0x1F));
    }
    return 0;
}

void Flags_SetSwitch(PlayState* play, s32 flag) {
    if ((flag > SWITCH_FLAG_NONE) && (flag < 0x80)) {
        play->actorCtx.sceneFlags.switches[(flag & ~0x1F) >> 5] |= 1 << (flag & 0x1F);
    }
}

void Flags_UnsetSwitch(PlayState* play, s32 flag) {
    if ((flag > SWITCH_FLAG_NONE) && (flag < 0x80)) {
        play->actorCtx.sceneFlags.switches[(flag & ~0x1F) >> 5] &= ~(1 << (flag & 0x1F));
    }
}

s32 Flags_GetCollectible(PlayState* play, s32 flag) {
    if ((flag > 0) && (flag < 0x80)) {
        return play->actorCtx.sceneFlags.collectible[(flag & ~0x1F) >> 5] & (1 << (flag & 0x1F));
    }
    return 0;
}

void Flags_SetCollectible(PlayState* play, s32 flag) {
    if ((flag > 0) && (flag < 0x80)) {
        play->actorCtx.sceneFlags.collectible[(flag & ~0x1F) >> 5] |= 1 << (flag & 0x1F);
    }
}

s32 Flags_GetTreasure(PlayState* play, s32 flag) {
    return play->actorCtx.sceneFlags.chest & (1 << flag);
}

void Flags_SetTreasure(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest |= (1 << flag);
}

void Flags_UnsetTreasure(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest &= ~(1 << flag);
}

s32 Flags_GetAllTreasure(PlayState* play) {
    return play->actorCtx.sceneFlags.chest;
}

void Flags_SetAllTreasure(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest = flag;
}

s32 Flags_GetClear(PlayState* play, s32 roomNumber) {
    return play->actorCtx.sceneFlags.clearedRoom & (1 << roomNumber);
}

void Flags_SetClear(PlayState* play, s32 roomNumber) {
    play->actorCtx.sceneFlags.clearedRoom |= (1 << roomNumber);
}

s32 Flags_GetClearTemp(PlayState* play, s32 roomNumber) {
    return play->actorCtx.sceneFlags.clearedRoomTemp & (1 << roomNumber);
}

void Flags_SetClearTemp(PlayState* play, s32 roomNumber) {
    play->actorCtx.sceneFlags.clearedRoomTemp |= (1 << roomNumber);
}

void ActorShape_Init(ActorShape* shape, f32 yOffset, ActorShadowFunc shadowDraw, f32 shadowScale) {
    shape->yOffset = yOffset;
    shape->shadowDraw = shadowDraw;
    shape->shadowScale = shadowScale;
    shape->shadowAlpha = 255;
}

void ActorShadow_DrawWhiteCircle(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 0, &gWhiteColor);
}

void ActorShadow_DrawHorse(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 1, NULL);
}

void Actor_ProcessInitChain(Actor* actor, InitChainEntry* chain) {
    do {
        sIChainHandlers[chain->type](actor, chain);
    } while ((chain++->cont) != 0);
}

void Actor_GetSlopeDirection(CollisionPoly* floorPoly, Vec3f* slopeNormal, s16* downwardSlopeYaw) {
    slopeNormal->x = COLPOLY_GET_NORMAL(floorPoly->normal.x);
    slopeNormal->y = COLPOLY_GET_NORMAL(floorPoly->normal.y);
    slopeNormal->z = COLPOLY_GET_NORMAL(floorPoly->normal.z);
    *downwardSlopeYaw = Math_Atan2S_XY(slopeNormal->z, slopeNormal->x);
}

static s16 Actor_WorldYawTowardActor(Actor* actorA, Actor* actorB) {
    return Math_Vec3f_Yaw(&actorA->world.pos, &actorB->world.pos);
}

f32 Actor_WorldDistXYZToActor(Actor* actorA, Actor* actorB) {
    return Math_Vec3f_DistXYZ(&actorA->world.pos, &actorB->world.pos);
}

s32 Actor_ActorAIsFacingActorB(Actor* actorA, Actor* actorB, s16 maxAngleDiff) {
    s16 dist = Actor_WorldYawTowardActor(actorA, actorB) - actorA->shape.rot.y;

    if (ABS_ALT(dist) < maxAngleDiff) {
        return true;
    }
    return false;
}

s32 Actor_ActorAIsFacingAndNearActorB(Actor* actorA, Actor* actorB, f32 range, s16 maxAngleDiff) {
    if (Actor_WorldDistXYZToActor(actorA, actorB) < range) {
        s16 dist = Actor_WorldYawTowardActor(actorA, actorB) - actorA->shape.rot.y;

        if (ABS_ALT(dist) < maxAngleDiff) {
            return true;
        }
    }
    return false;
}

s32 Player_IsFacingActor(Actor* actor, s16 maxAngleDiff, PlayState* play) {
    Actor* player = play->actorCtx.actorLists[ACTORCAT_PLAYER].head;
    s16 yawDiff = BINANG_ADD(actor->yawTowardsPlayer, 0x8000) - player->shape.rot.y;

    if (ABS_ALT(yawDiff) < maxAngleDiff) {
        return true;
    }
    return false;
}

void Actor_SetDropFlag(Actor* actor, ColliderElement* elem) {
    ColliderElement* acHitElem = elem->acHitElem;

    if (acHitElem == NULL) {
        actor->dropFlag = DROPFLAG_NONE;
    } else if (acHitElem->atDmgInfo.dmgFlags & DMG_FIRE_ARROW) {
        actor->dropFlag = DROPFLAG_1;
    } else if (acHitElem->atDmgInfo.dmgFlags & DMG_ICE_ARROW) {
        actor->dropFlag = DROPFLAG_2;
    } else if (acHitElem->atDmgInfo.dmgFlags & DMG_LIGHT_ARROW) {
        actor->dropFlag = DROPFLAG_20;
    } else {
        actor->dropFlag = DROPFLAG_NONE;
    }
}

void func_800B4AEC(PlayState* play, Actor* actor, f32 y) {
    s32 floorBgId;
    f32 yPos = actor->world.pos.y;

    actor->world.pos.y += y;
    actor->floorHeight =
        BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &actor->floorPoly, &floorBgId, actor, &actor->world.pos);
    actor->floorBgId = floorBgId;
    actor->world.pos.y = yPos;
}

s32 func_800B90AC(PlayState* play, Actor* actor, CollisionPoly* polygon, s32 bgId, Vec3f* arg4) {
    if (SurfaceType_GetFloorType(&play->colCtx, polygon, bgId) == FLOOR_TYPE_8) {
        return true;
    }

    return false;
}

void Actor_DeactivateLens(PlayState* play) {
    if (play->actorCtx.lensActive) {
        play->actorCtx.lensActive = false;
        Magic_Reset(play);
    }
}

s32 Actor_IsSmallChest(struct EnBox* chest) {
    if (chest->type == ENBOX_TYPE_SMALL || chest->type == ENBOX_TYPE_SMALL_INVISIBLE ||
        chest->type == ENBOX_TYPE_SMALL_ROOM_CLEAR || chest->type == ENBOX_TYPE_SMALL_SWITCH_FLAG_FALL ||
        chest->type == ENBOX_TYPE_SMALL_SWITCH_FLAG) {
        return true;
    }
    return false;
}

s16 Actor_TestFloorInDirection(Actor* actor, PlayState* play, f32 distance, s16 angle) {
    s16 ret;
    u16 bgCheckFlags;
    f32 dx;
    f32 dz;
    Vec3f actorPos;

    Math_Vec3f_Copy(&actorPos, &actor->world.pos);

    bgCheckFlags = actor->bgCheckFlags;

    dx = Math_SinS(angle) * distance;
    dz = Math_CosS(angle) * distance;

    actor->world.pos.x += dx;
    actor->world.pos.z += dz;

    Actor_UpdateBgCheckInfo(play, actor, 0.0f, 0.0f, 0.0f, UPDBGCHECKINFO_FLAG_4);
    Math_Vec3f_Copy(&actor->world.pos, &actorPos);

    ret = actor->bgCheckFlags & BGCHECKFLAG_GROUND;

    actor->bgCheckFlags = bgCheckFlags;

    return ret;
}

void Actor_SetSpeeds(Actor* actor, f32 speed) {
    actor->speed = Math_CosS(actor->world.rot.x) * speed;
    actor->velocity.y = -Math_SinS(actor->world.rot.x) * speed;
}

void* Actor_FindSharedMemoryEntry(PlayState* play, s16 id) {
    ActorSharedMemoryEntry* entry = play->actorCtx.actorSharedMemory;
    s32 i;

    for (i = 0; i < ARRAY_COUNT(play->actorCtx.actorSharedMemory); i++) {
        if (id == entry->id) {
            return entry->ptr;
        }

        entry++;
    }

    return NULL;
}

s32 Player_SetCsAction(PlayState* play, Actor* csActor, u8 csAction) {
    Player* player = GET_PLAYER(play);

    if ((player->csAction == PLAYER_CSACTION_5) ||
        ((csAction == PLAYER_CSACTION_END) && (player->csAction == PLAYER_CSACTION_NONE))) {
        return false;
    }

    player->csAction = csAction;
    player->csActor = csActor;
    player->cv.haltActorsDuringCsAction = false;
    return true;
}

s32 Player_SetCsActionWithHaltedActors(PlayState* play, Actor* csActor, u8 csAction) {
    Player* player = GET_PLAYER(play);

    if (Player_SetCsAction(play, csActor, csAction)) {
        player->cv.haltActorsDuringCsAction = true;
        return true;
    }
    return false;
}

s32 Actor_TextboxIsClosing(Actor* actor, PlayState* play) {
    if (Message_GetState(&play->msgCtx) == TEXT_STATE_CLOSING) {
        actor->flags &= ~ACTOR_FLAG_TALK;
        return true;
    }

    return false;
}

void func_800B8C20(Actor* actorA, Actor* actorB, PlayState* play) {
    Actor* parent = actorA->parent;

    if (parent->id == ACTOR_PLAYER) {
        Player* player = (Player*)parent;

        player->heldActor = actorB;
        player->interactRangeActor = actorB;
    }

    parent->child = actorB;
    actorB->parent = parent;
    actorA->parent = NULL;
}

void Actor_KillAllWithMissingObject(PlayState* play, ActorContext* actorCtx) {
    Actor* actor;
    s32 category;

    for (category = 0; category < ACTORCAT_COUNT; category++) {
        actor = actorCtx->actorLists[category].head;

        while (actor != NULL) {
            if (!Object_IsLoaded(&play->objectCtx, actor->objectSlot)) {
                Actor_Kill(actor);
            }

            actor = actor->next;
        }
    }
}

s32 Actor_OtherIsTargeted(PlayState* play, Actor* actor) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags3 & PLAYER_STATE3_HOSTILE_LOCK_ON) && !actor->isLockedOn) {
        return true;
    }

    return false;
}
}
