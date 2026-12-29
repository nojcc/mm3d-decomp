/* armcc 5.04 b82 matched TU. */
/* From zeldaret/oot3d (https://github.com/zeldaret/oot3d, CC0-1.0), commit 3a4fc4f9f99711d7935be6e21956f01e4fb8566b,
 * src/game/z_actor.cpp. Function bodies unchanged: Actor_Kill, Actor_Find, Actor_IsFacingAndNearPlayer, Actor_SetScale,
 * FUN_00503b04, Actor_ApplyDamage, Actor_IsFacingPlayer, FUN_004e81c4, ActorShape_Init,
 * FUN_004c6fe4, ActorShadow_DrawHorse, Actor_ProcessInitChain; Actor_IsFacingAndNearPlayer's
 * yDistToPlayer is MM's playerHeightRel. The Actor fields they read are MM3D's (include/z3Dactor.h).
 * From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_actor.c: FUN_004e81bc and the Flags_* functions (the switch and collectible flags too); FUN_004d42d4 has
 * no N64 counterpart and is written like Flags_UnsetClear; Actor_GetSlopeDirection, Actor_WorldDistXYZToActor,
 * Actor_ActorAIsFacingActorB, Actor_ActorAIsFacingAndNearActorB and Actor_TestFloorInDirection, unchanged
 * (Actor_WorldYawTowardActor too: MM3D inlines it into these and keeps a copy for actors); Player_IsFacingActor reads
 * the player as the head of the player category's list, where the N64 game's GET_PLAYER casts it to Player*.
 * func_800B8D50, func_800B8D98 and FUN_00508608 (0x508608, mm's func_800B8DD4) are mm's, with func_800B8D10 static
 * (inlined into all three; func_800B8D98 inlines func_800B8D50 as well).
 * Actor_FindSharedMemoryEntry, Player_SetCsAction, Player_SetCsActionWithHaltedActors, Actor_TextboxIsClosing,
 * func_800B8C20, Actor_KillAllWithMissingObject and Actor_OtherIsTargeted are unchanged; ActorListEntry's first is head
 * here. Also from mm's z_actor.c, unchanged: Actor_IsTargeted, Actor_SetClosestSecretDistance,
 * Actor_UpdateVelocityWithoutGravity, Actor_SetDropFlagJntSph, Actor_RequestQuake, func_800BC444
 * (func_800BC1B4 static: MM3D inlines it), func_800B7128 (func_800B7118 static, inlined) and
 * Attention_ShouldReleaseLockOn (Attention_ActorIsInRange static, inlined);
 * with MM3D's constants: Actor_PlaySfx_FlaggedTimer's thresholds are 60 and 150 (mm: 40 and 100),
 * Player_GetRunSpeedLimit's first speed is 8.0f (mm: 15.0f), Player_GetHeight's Zora height is 74.0f (mm: 68.0f);
 * Actor_SetClosestSecretDistance compares the player's distance with the actor's, where mm compares the actor's with
 * the player's. func_800BC444 does not match yet (NON_MATCHING). Actor_FindNearby is in z_actor_2.cpp: the game
 * calls Actor_WorldDistXYZToActor from it, which this file inlines. Actor_SetObjectDependency is
 * empty in MM3D (mm sets segment 6 to the actor's object): ObjPzlblock_Update's call to it is a NOP in the game.
 * Also from mm's z_actor.c, unchanged: Actor_WorldDistXZToActor, FUN_00494fec (mm's Actor_HeightDiff),
 * Actor_OfferTalkExchangeEquiCylinder, Actor_OfferTalk (which inlines it), Actor_OfferTalkNearColChkInfoCylinder,
 * Actor_TalkOfferAccepted, Actor_OcarinaInteractionAccepted, Actor_OfferGetItemNearby, Actor_OfferCarry,
 * Actor_ChangeCategory, Actor_PlaySfx_FlaggedCentered2, FUN_004c7000 (mm's Actor_PlaySfx_FlaggedCentered1),
 * Actor_PlaySfx_Flagged, Actor_PlaySeq_FlaggedKamaroDance, FUN_004b1588 (mm's Actor_PlaySeq_FlaggedMusicBoxHouse),
 * Actor_HasParent and Actor_HasNoParent; Actor_PlaySfx plays the sound at the actor's world.pos, where mm uses its
 * projectedPos. Enemy_StartFinishingBlow is unchanged, and so is Actor_SetPlayerImpact (its type parameter is an s32,
 * mm's PlayerImpactType). func_800BA798 clears two of the save's bits at its end (0x23EA00), where mm clears
 * msgCtx.unk_12030; Actor_Delete, Actor_Destroy and CollisionCheck_ClearContext are FUN_00172414, FUN_00191238 and
 * FUN_001743cc, by their places in it. FUN_004d4358, a shadow MirRay2_Init (0x3B0A88) passes to ActorShape_Init, has
 * the shape of mm's ActorShadow_DrawWhiteCircle: the shadow type is 0 and the colour, at 0x657400, is { 255, 255, 200,
 * 255 }. Init passes it only when params & 0xF isn't 1 and params & 0xF0 isn't 0 (0x3B0AD4 to 0x3B0B20).
 * ActorShadow_DrawCircle passes 0 where mm passes gCircleShadowDL (0x2038F4). */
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

static bool func_800B7118(Player* player) {
    return player->stateFlags1 & PLAYER_STATE1_ITEM_AIMED;
}

s32 func_800B7128(Player* player) {
    return func_800B7118(player) && (player->unk_ACC != 0);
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

f32 FUN_00503b04(Actor* actor, Vec3f* point) {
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

s16 FUN_004e81bc(Actor* actor, Vec3f* point) {
    return Math_Vec3f_Pitch(&actor->world.pos, point);
}

s16 FUN_004e81c4(Actor* actor, Vec3f* point) {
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

void FUN_004c6ea0(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest |= (1 << flag);
}

void FUN_004d42d4(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest &= ~(1 << flag);
}

s32 FUN_005001f0(PlayState* play) {
    return play->actorCtx.sceneFlags.chest;
}

void FUN_005001fc(PlayState* play, s32 flag) {
    play->actorCtx.sceneFlags.chest = flag;
}

s32 Flags_GetClear(PlayState* play, s32 roomNumber) {
    return play->actorCtx.sceneFlags.clearedRoom & (1 << roomNumber);
}

void Flags_SetClear(PlayState* play, s32 roomNumber) {
    play->actorCtx.sceneFlags.clearedRoom |= (1 << roomNumber);
}

s32 FUN_00503ab4(PlayState* play, s32 roomNumber) {
    return play->actorCtx.sceneFlags.clearedRoomTemp & (1 << roomNumber);
}

void FUN_004efda4(PlayState* play, s32 roomNumber) {
    play->actorCtx.sceneFlags.clearedRoomTemp |= (1 << roomNumber);
}

void ActorShape_Init(ActorShape* shape, f32 yOffset, ActorShadowFunc shadowDraw, f32 shadowScale) {
    shape->yOffset = yOffset;
    shape->shadowDraw = shadowDraw;
    shape->shadowScale = shadowScale;
    shape->shadowAlpha = 255;
}

void FUN_004c6fe4(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 0, &gWhiteColor);
}

void ActorShadow_DrawCircle(Actor* actor, Lights* lights, PlayState* play) {
    if (actor->bgCheckFlags & BGCHECKFLAG_PLAYER_400) {
        func_800B4AEC(play, actor, 50.0f);
    }

    ActorShadow_Draw(actor, lights, play, 0, NULL);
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

s16 Actor_WorldYawTowardActor(Actor* actorA, Actor* actorB) {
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

void func_800BA798(PlayState* play, ActorContext* actorCtx) {
    Actor* actor;
    s32 category;

    for (category = 0; category < ACTORCAT_COUNT; category++) {
        actor = actorCtx->actorLists[category].head;

        while (actor != NULL) {
            if ((actor->room >= 0) && (actor->room != play->roomNum) && (actor->room != play->prevRoomNum)) {
                if (!actor->isDrawn) {
                    actor = FUN_00172414(actorCtx, actor, play);
                } else {
                    Actor_Kill(actor);
                    FUN_00191238(actor, play);
                    actor = actor->next;
                }
            } else {
                actor = actor->next;
            }
        }
    }

    FUN_001743cc(play, &play->colChkCtx);
    actorCtx->sceneFlags.clearedRoomTemp = 0;
    actorCtx->sceneFlags.switches[3] = 0;
    actorCtx->sceneFlags.collectible[3] = 0;
    gCommonData.save.unk_12D1 &= 0xCF;
}

s32 Actor_OtherIsTargeted(PlayState* play, Actor* actor) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags3 & PLAYER_STATE3_HOSTILE_LOCK_ON) && !actor->isLockedOn) {
        return true;
    }

    return false;
}

s32 Actor_IsTargeted(PlayState* play, Actor* actor) {
    Player* player = GET_PLAYER(play);

    if ((player->stateFlags3 & PLAYER_STATE3_HOSTILE_LOCK_ON) && actor->isLockedOn) {
        return true;
    }

    return false;
}

void Actor_SetClosestSecretDistance(Actor* actor, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (player->closestSecretDistSq > actor->xyzDistToPlayerSq) {
        player->closestSecretDistSq = actor->xyzDistToPlayerSq;
    }
}

void Actor_PlaySfx_FlaggedTimer(Actor* actor, s32 timer) {
    actor->audioFlags &= ~ACTOR_AUDIO_FLAG_SFX_ALL;
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SFX_TIMER;

    if (timer < 60) {
        actor->sfxId = 3;
    } else if (timer < 150) {
        actor->sfxId = 2;
    } else {
        actor->sfxId = 1;
    }
}

void Actor_UpdateVelocityWithoutGravity(Actor* actor) {
    f32 speedXZ = Math_CosS(actor->world.rot.x) * actor->speed;

    actor->velocity.x = Math_SinS(actor->world.rot.y) * speedXZ;
    actor->velocity.y = Math_SinS(actor->world.rot.x) * actor->speed;
    actor->velocity.z = Math_CosS(actor->world.rot.y) * speedXZ;
}

void Actor_SetDropFlagJntSph(Actor* actor, ColliderJntSph* jntSph) {
    s32 i;
    ColliderJntSphElement* jntSphElem;
    ColliderElement* acHitElem;
    s32 flag;

    actor->dropFlag = DROPFLAG_NONE;

    for (i = jntSph->count - 1; i >= 0; i--) {
        jntSphElem = &jntSph->elements[i];
        acHitElem = jntSphElem->base.acHitElem;

        if (acHitElem == NULL) {
            flag = DROPFLAG_NONE;
        } else {
            s32 dmgFlags = acHitElem->atDmgInfo.dmgFlags;

            if (dmgFlags & DMG_FIRE_ARROW) {
                flag = DROPFLAG_1;
            } else if (dmgFlags & DMG_ICE_ARROW) {
                flag = DROPFLAG_2;
            } else {
                flag = (dmgFlags & DMG_LIGHT_ARROW) ? DROPFLAG_20 : DROPFLAG_NONE;
            }
        }

        actor->dropFlag |= flag;
    }
}

f32 Player_GetHeight(Player* player) {
    f32 extraHeight;

    if (player->stateFlags1 & PLAYER_STATE1_800000) {
        extraHeight = 32.0f;
    } else {
        extraHeight = 0.0f;
    }

    switch (player->transformation) {
        default:
        case PLAYER_FORM_FIERCE_DEITY:
            return extraHeight + 124.0f;

        case PLAYER_FORM_GORON:
            return extraHeight + ((player->stateFlags3 & PLAYER_STATE3_1000) ? 34.0f : 80.0f);

        case PLAYER_FORM_ZORA:
            return extraHeight + 74.0f;

        case PLAYER_FORM_DEKU:
            return extraHeight + 36.0f;

        case PLAYER_FORM_HUMAN:
            return extraHeight + 44.0f;
    }
}

f32 Player_GetRunSpeedLimit(Player* player) {
    if (player->stateFlags1 & PLAYER_STATE1_800000) {
        return 8.0f;
    } else if (player->stateFlags1 & PLAYER_STATE1_8000000) {
        return (R_RUN_SPEED_LIMIT / 100.0f) * 0.6f;
    } else {
        return R_RUN_SPEED_LIMIT / 100.0f;
    }
}

void Actor_RequestQuake(PlayState* play, s16 y, s16 duration) {
    s16 quakeIndex = Quake_Request(&play->mainCamera, QUAKE_TYPE_3);

    Quake_SetSpeed(quakeIndex, 20000);
    Quake_SetPerturbations(quakeIndex, y, 0, 0, 0);
    Quake_SetDuration(quakeIndex, duration);
}

#ifdef NON_MATCHING
// func_800BC444's and func_800BC270's context: MM3D inlines it there, and Actor_GetArrowDmgFlags in func_800BC270.
// func_800BC270 is 24 words off: one float move, as the game builds the distance bound in s1 and compares the
// distance in s0 with it (here the distance moves to s1 and the bound takes s0), which shifts its literal pool.
static s32 func_800BC1B4(Actor* actor, Actor* projectile, f32 distance, f32 speed) {
    if ((speed > 0.0f) && (Actor_WorldDistXYZToActor(projectile, actor) < ((speed * 2.5f) + distance))) {
        s16 temp_v1 = BINANG_SUB(Actor_WorldYawTowardActor(projectile, actor), projectile->world.rot.y);

        if (ABS_ALT(temp_v1) < 0x1400) {
            return true;
        }
    }

    return false;
}

static u32 Actor_GetArrowDmgFlags(s32 params) {
    if ((params < 0) || (params >= ARRAY_COUNT(sArrowDmgFlags))) {
        return 0;
    }

    return sArrowDmgFlags[params];
}

Actor* func_800BC270(PlayState* play, Actor* actor, f32 distance, u32 dmgFlags) {
    Actor* itemAction = play->actorCtx.actorLists[ACTORCAT_ITEMACTION].head;

    while (itemAction != NULL) {
        if (((itemAction->id == ACTOR_ARMS_HOOK) && (dmgFlags & DMG_HOOKSHOT)) ||
            ((itemAction->id == ACTOR_EN_BOOM) && (dmgFlags & DMG_ZORA_BOOMERANG)) ||
            ((itemAction->id == ACTOR_EN_ARROW) && (Actor_GetArrowDmgFlags(itemAction->params) & dmgFlags))) {
            f32 speed;

            if ((itemAction->speed <= 0.0f) && (GET_PLAYER(play)->unk_D57 != 0)) {
                if (itemAction->id == ACTOR_ARMS_HOOK) {
                    speed = 20.0f;
                } else if (itemAction->id == ACTOR_EN_BOOM) {
                    speed = 12.0f;
                } else {
                    u32 arrowDmgFlags = Actor_GetArrowDmgFlags(itemAction->params);

                    if (arrowDmgFlags == DMG_DEKU_NUT) {
                        speed = 80.0f;
                    } else if (arrowDmgFlags == DMG_DEKU_BUBBLE) {
                        speed = 60.0f;
                    } else {
                        speed = 150.0f;
                    }
                }
            } else {
                speed = itemAction->speed;
            }

            if (func_800BC1B4(actor, itemAction, distance, speed)) {
                break;
            }
        }

        itemAction = itemAction->next;
    }

    return itemAction;
}
#endif

#ifdef NON_MATCHING
// 9 words off: distance is kept in s20 and copied into s16 each pass, where this keeps it in s16.
Actor* func_800BC444(PlayState* play, Actor* actor, f32 distance) {
    Actor* explosive = play->actorCtx.actorLists[ACTORCAT_EXPLOSIVES].head;

    while (explosive != NULL) {
        if (((explosive->id == ACTOR_EN_BOM) || (explosive->id == ACTOR_EN_BOM_CHU) ||
             (explosive->id == ACTOR_EN_BOMBF))) {
            if (func_800BC1B4(actor, explosive, distance, explosive->speed)) {
                break;
            }
        }
        explosive = explosive->next;
    }

    return explosive;
}
#endif

static s32 Attention_ActorIsInRange(Actor* actor, f32 distSq) {
    return distSq < gAttentionRanges[actor->attentionRangeType].attentionRangeSq;
}

s32 Attention_ShouldReleaseLockOn(Actor* actor, Player* player, s32 ignoreLeash) {
    if ((actor->update == NULL) || !(actor->flags & ACTOR_FLAG_ATTENTION_ENABLED) ||
        (actor->flags & ACTOR_FLAG_LOCK_ON_DISABLED)) {
        return true;
    }

    if (!ignoreLeash) {
        s16 yawDiffAbs = ABS_ALT(BINANG_SUB(BINANG_SUB(actor->yawTowardsPlayer, 0x8000), player->actor.shape.rot.y));
        f32 distSq;

        if ((player->focusActor == NULL) && (yawDiffAbs > (0x10000 / 6))) {
            distSq = FLT_MAX;
        } else {
            distSq = actor->xyzDistToPlayerSq;
        }

        return !Attention_ActorIsInRange(actor, gAttentionRanges[actor->attentionRangeType].lockOnLeashScale * distSq);
    }

    return false;
}

void Actor_SetObjectDependency(PlayState* play, Actor* actor) {
}

f32 Actor_WorldDistXZToActor(Actor* actorA, Actor* actorB) {
    return Math_Vec3f_DistXZ(&actorA->world.pos, &actorB->world.pos);
}

f32 FUN_00494fec(Actor* actor1, Actor* actor2) {
    return actor2->world.pos.y - actor1->world.pos.y;
}

s32 Actor_OfferTalkExchangeEquiCylinder(Actor* actor, PlayState* play, f32 radius, s32 exchangeItemAction) {
    return Actor_OfferTalkExchange(actor, play, radius, radius, exchangeItemAction);
}

s32 Actor_OfferTalk(Actor* actor, PlayState* play, f32 radius) {
    return Actor_OfferTalkExchangeEquiCylinder(actor, play, radius, PLAYER_IA_NONE);
}

s32 Actor_OfferTalkNearColChkInfoCylinder(Actor* actor, PlayState* play) {
    f32 cylRadius = actor->colChkInfo.cylRadius + 50.0f;

    return Actor_OfferTalk(actor, play, cylRadius);
}

s32 Actor_TalkOfferAccepted(Actor* actor, GameState* gameState) {
    if (actor->flags & ACTOR_FLAG_TALK) {
        actor->flags &= ~ACTOR_FLAG_TALK;
        return true;
    }

    return false;
}

s32 Actor_OcarinaInteractionAccepted(Actor* actor, GameState* gameState) {
    if (actor->flags & ACTOR_FLAG_OCARINA_INTERACTION) {
        actor->flags &= ~ACTOR_FLAG_OCARINA_INTERACTION;
        return true;
    }

    return false;
}

s32 Actor_OfferGetItemNearby(Actor* actor, PlayState* play, s32 getItemId) {
    return Actor_OfferGetItem(actor, play, getItemId, 50.0f, 10.0f);
}

s32 Actor_OfferCarry(Actor* actor, PlayState* play) {
    return Actor_OfferGetItemNearby(actor, play, GI_NONE);
}

void Actor_ChangeCategory(PlayState* play, ActorContext* actorCtx, Actor* actor, u8 actorCategory) {
    actorCtx->actorLists[actor->category].categoryChanged = true;
    actor->category = actorCategory;
}

void FUN_004c7000(Actor* actor, u32 sfxId) {
    actor->sfxId = sfxId;
    actor->audioFlags &= ~ACTOR_AUDIO_FLAG_SFX_ALL;
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SFX_CENTERED_1;
}

void Actor_PlaySfx_FlaggedCentered2(Actor* actor, u32 sfxId) {
    actor->sfxId = sfxId;
    actor->audioFlags &= ~ACTOR_AUDIO_FLAG_SFX_ALL;
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SFX_CENTERED_2;
}

void Actor_PlaySfx_Flagged(Actor* actor, u32 sfxId) {
    actor->sfxId = sfxId;
    actor->audioFlags &= ~ACTOR_AUDIO_FLAG_SFX_ALL;
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SFX_ACTOR_POS_1;
}

void Actor_PlaySeq_FlaggedKamaroDance(Actor* actor) {
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SEQ_KAMARO_DANCE;
}

void FUN_004b1588(Actor* actor) {
    actor->audioFlags |= ACTOR_AUDIO_FLAG_SEQ_MUSIC_BOX_HOUSE;
}

s32 Actor_HasParent(Actor* actor, PlayState* play) {
    if (actor->parent != NULL) {
        return true;
    } else {
        return false;
    }
}

s32 Actor_HasNoParent(Actor* actor, PlayState* play) {
    if (actor->parent == NULL) {
        return true;
    }

    return false;
}

void Actor_PlaySfx(Actor* actor, u32 sfxId) {
    Audio_PlaySfx_AtPos(&actor->world.pos, sfxId);
}

void Enemy_StartFinishingBlow(PlayState* play, Actor* actor) {
    play->actorCtx.freezeFlashTimer = 5;
    SoundSource_PlaySfxAtFixedWorldPos(play, &actor->world.pos, 20, NA_SE_EN_LAST_DAMAGE);
}

#ifdef NON_MATCHING
// armcc allocates r4, r1 and r2 to the x, z and rot.x copies where the game uses r1, r2 and r4.
void Actor_SetFocus(Actor* actor, f32 height) {
    CopyF32(&actor->focus.pos.x, &actor->world.pos.x);
    actor->focus.pos.y = actor->world.pos.y + height;
    CopyF32(&actor->focus.pos.z, &actor->world.pos.z);
    actor->focus.rot.x = actor->world.rot.x;
    actor->focus.rot.y = actor->world.rot.y;
    actor->focus.rot.z = actor->world.rot.z;
}
#endif

static void func_800B8D10(PlayState* play, Actor* actor, f32 arg2, s16 arg3, f32 arg4, s32 arg5, u32 arg6) {
    Player* player = GET_PLAYER(play);

    player->unk_B74 = arg6;
    player->unk_B75 = arg5;
    player->unk_B78 = arg2;
    player->unk_B76 = arg3;
    player->unk_B7C = arg4;
}

void func_800B8D50(PlayState* play, Actor* actor, f32 arg2, s16 yaw, f32 arg4, u32 arg5) {
    func_800B8D10(play, actor, arg2, yaw, arg4, 3, arg5);
}

void func_800B8D98(PlayState* play, Actor* actor, f32 arg2, s16 arg3, f32 arg4) {
    func_800B8D50(play, actor, arg2, arg3, arg4, 0);
}

void FUN_00508608(PlayState* play, Actor* actor, f32 arg2, s16 arg3, f32 arg4, u32 arg5) {
    func_800B8D10(play, actor, arg2, arg3, arg4, 2, arg5);
}

f32 Actor_GetPlayerImpact(PlayState* play, f32 range, Vec3f* pos, s32* type) {
    f32 dist;

    if ((play->actorCtx.playerImpact.timer == 0) || (range == 0.0f)) {
        return -1.0f;
    }

    dist = Math_Vec3f_DistXYZ(&play->actorCtx.playerImpact.pos, pos) / range;
    *type = play->actorCtx.playerImpact.type;

    return play->actorCtx.playerImpact.dist - dist;
}

s32 Actor_SetPlayerImpact(PlayState* play, s32 type, s32 timer, f32 dist, Vec3f* pos) {
    if ((play->actorCtx.playerImpact.timer != 0) && (dist < play->actorCtx.playerImpact.dist)) {
        return false;
    }

    play->actorCtx.playerImpact.type = type;
    play->actorCtx.playerImpact.timer = timer;
    play->actorCtx.playerImpact.dist = dist;
    Math_Vec3f_Copy(&play->actorCtx.playerImpact.pos, pos);

    return true;
}

void FUN_004d4358(Actor* actor, Lights* lights, PlayState* play) {
    ActorShadow_Draw(actor, lights, play, 0, &D_00657400);
}
}
