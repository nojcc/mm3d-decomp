/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_OfferOcarinaInteractionNearby in its own unit: defining it in z_actor.cpp reschedules the functions
 * already matched there. Actor_OfferOcarinaInteraction is inlined, with the height range 20.0f.
 * Actor_OfferGetItem checks the explosive with < 0 (mm writes <= PLAYER_EXPLOSIVE_NONE), treats GI_RUPEE_PURPLE
 * like the other ids that skip the held-actor test, and passes 0 as CutsceneManager_Queue's second argument.
 * FUN_00494dc4 has no N64 counterpart: it is Actor_OfferGetItem from a position the caller passes, so the distance, the
 * height and the yaw are worked out from it (0x494DF4, 0x494E0C, 0x494E10), and GI_RUPEE_PURPLE is not among the ids
 * (0x494E5C).
 * CopyF32 copies a float where the game's bytes copy it through a core register (CONTRIBUTING section 6). */
#include "global.h"

extern "C" {

#ifdef NON_MATCHING
// 35 words off, same size. GET_PLAYER is the pool literal 0x20DC where the game adds 0x2000, so the actor and the
// player swap registers, and the height test compares the float's bits where the game uses vabs and vcmpe.
s32 Actor_OfferOcarinaInteractionNearby(Actor* actor, PlayState* play, f32 xzRange) {
    Player* player = GET_PLAYER(play);

    if ((player->actor.flags & ACTOR_FLAG_OCARINA_INTERACTION) || Player_InCsMode(play) ||
        (20.0f < fabsf(actor->playerHeightRel)) || (player->ocarinaInteractionDistance < actor->xzDistToPlayer) ||
        (xzRange < actor->xzDistToPlayer)) {
        return false;
    }

    player->ocarinaInteractionActor = actor;
    CopyF32(&player->ocarinaInteractionDistance, &actor->xzDistToPlayer);
    return true;
}
#endif

#ifdef NON_MATCHING
// 19 words off, two long. The player comes back in r4 and the actor stays in r5; the game keeps the player in r5
// and the actor in r4, so the distance compare and the offer store use different registers.
s32 Actor_OfferOcarinaInteraction(Actor* actor, PlayState* play, f32 xzRange, f32 yRange) {
    Player* player = GET_PLAYER(play);

    if ((player->actor.flags & ACTOR_FLAG_OCARINA_INTERACTION) || Player_InCsMode(play) ||
        (yRange < fabsf(actor->playerHeightRel)) || (player->ocarinaInteractionDistance < actor->xzDistToPlayer) ||
        (xzRange < actor->xzDistToPlayer)) {
        return false;
    }

    player->ocarinaInteractionActor = actor;
    CopyF32(&player->ocarinaInteractionDistance, &actor->xzDistToPlayer);
    return true;
}
#endif

#ifdef NON_MATCHING
// 8 words off, same size. The prologue saves play before lights, and the raycast takes play from that copy; the game
// saves lights first and takes play from the argument register.
void ActorShadow_DrawCircle(Actor* actor, Lights* lights, PlayState* play) {
    if (actor->bgCheckFlags & BGCHECKFLAG_PLAYER_400) {
        s32 floorBgId;
        f32 yPos = actor->world.pos.y;

        actor->world.pos.y += 50.0f;
        actor->floorHeight =
            BgCheck_EntityRaycastFloor5_2(play, &play->colCtx, &actor->floorPoly, &floorBgId, actor, &actor->world.pos);
        actor->floorBgId = floorBgId;
        actor->world.pos.y = yPos;
    }

    ActorShadow_Draw(actor, lights, play, 0, NULL);
}
#endif

s32 Actor_OfferGetItem(Actor* actor, PlayState* play, s32 getItemId, f32 xzRange, f32 yRange) {
    Player* player = GET_PLAYER(play);

    if (!(player->stateFlags1 &
          (PLAYER_STATE1_DEAD | PLAYER_STATE1_CHARGING_SPIN_ATTACK | PLAYER_STATE1_2000 | PLAYER_STATE1_4000 |
           PLAYER_STATE1_40000 | PLAYER_STATE1_80000 | PLAYER_STATE1_100000 | PLAYER_STATE1_200000)) &&
        (Player_GetExplosiveHeld(player) < 0)) {
        if ((actor->xzDistToPlayer <= xzRange) && (fabsf(actor->playerHeightRel) <= fabsf(yRange))) {
            if ((getItemId == GI_MASK_CIRCUS_LEADER) || (getItemId == GI_PENDANT_OF_MEMORIES) ||
                (getItemId == GI_DEED_LAND) || (getItemId == GI_RUPEE_PURPLE) ||
                (((player->heldActor != NULL) || (actor == player->talkActor)) &&
                 ((getItemId > GI_NONE) && (getItemId < GI_MAX))) ||
                !(player->stateFlags1 & (PLAYER_STATE1_CARRYING_ACTOR | PLAYER_STATE1_20000000))) {
                s16 yawDiff = actor->yawTowardsPlayer - player->actor.shape.rot.y;
                s32 absYawDiff = ABS_ALT(yawDiff);

                if ((getItemId != GI_NONE) || (player->getItemDirection < absYawDiff)) {
                    player->getItemId = getItemId;
                    player->interactRangeActor = actor;
                    player->getItemDirection = absYawDiff;

                    if ((getItemId > GI_NONE) && (getItemId < GI_MAX)) {
                        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_ITEM_GET], 0);
                    }

                    return true;
                }
            }
        }
    }

    return false;
}

s32 FUN_00494dc4(Actor* actor, PlayState* play, s32 getItemId, Vec3f* pos, f32 xzRange, f32 yRange) {
    Player* player = GET_PLAYER(play);
    f32 xzDist = Math_Vec3f_DistXZ(pos, &player->actor.world.pos);
    f32 yDist = player->actor.world.pos.y - pos->y;
    s16 yaw = Math_Vec3f_Yaw(pos, &player->actor.world.pos);

    if (!(player->stateFlags1 &
          (PLAYER_STATE1_DEAD | PLAYER_STATE1_CHARGING_SPIN_ATTACK | PLAYER_STATE1_2000 | PLAYER_STATE1_4000 |
           PLAYER_STATE1_40000 | PLAYER_STATE1_80000 | PLAYER_STATE1_100000 | PLAYER_STATE1_200000)) &&
        (Player_GetExplosiveHeld(player) < 0)) {
        if ((xzDist <= xzRange) && (fabsf(yDist) <= fabsf(yRange))) {
            if ((getItemId == GI_MASK_CIRCUS_LEADER) || (getItemId == GI_PENDANT_OF_MEMORIES) ||
                (getItemId == GI_DEED_LAND) ||
                (((player->heldActor != NULL) || (actor == player->talkActor)) &&
                 ((getItemId > GI_NONE) && (getItemId < GI_MAX))) ||
                !(player->stateFlags1 & (PLAYER_STATE1_CARRYING_ACTOR | PLAYER_STATE1_20000000))) {
                s16 yawDiff = yaw - player->actor.shape.rot.y;
                s32 absYawDiff = ABS_ALT(yawDiff);

                if ((getItemId != GI_NONE) || (player->getItemDirection < absYawDiff)) {
                    player->getItemId = getItemId;
                    player->interactRangeActor = actor;
                    player->getItemDirection = absYawDiff;

                    if ((getItemId > GI_NONE) && (getItemId < GI_MAX)) {
                        CutsceneManager_Queue(play->playerCsIds[PLAYER_CS_ID_ITEM_GET], 0);
                    }

                    return true;
                }
            }
        }
    }

    return false;
}

#ifdef NON_MATCHING
// 31 words off, one long. The frame is 32 bytes and the three stack arguments are stored one at a time; the game's
// frame is 28 and it stores them with one stm through fp. The rotation shifts and the y/z loads use different
// registers. The last argument is forwarded as Actor_SpawnAsChildAndCutscene's last argument. MM3D's spawn takes it;
// mm's Actor_SpawnEntry does not.
Actor* Actor_SpawnEntry(ActorContext* actorCtx, ActorEntry* actorEntry, PlayState* play, s32 arg3) {
    s16 rotX = (actorEntry->rot.x >> 7) & 0x1FF;
    s16 rotY = (actorEntry->rot.y >> 7) & 0x1FF;
    s16 rotZ = (actorEntry->rot.z >> 7) & 0x1FF;

    if (!(actorEntry->id & 0x8000)) {
        rotY = DEG_TO_BINANG(rotY);
    } else if (rotY > 180) {
        rotY -= 360;
    }

    if (!(actorEntry->id & 0x4000)) {
        rotX = DEG_TO_BINANG(rotX);
    } else if (rotX > 180) {
        rotX -= 360;
    }

    if (!(actorEntry->id & 0x2000)) {
        rotZ = DEG_TO_BINANG(rotZ);
    } else if (rotZ > 180) {
        rotZ -= 360;
    }

    return Actor_SpawnAsChildAndCutscene(actorCtx, play, actorEntry->id & 0x1FFF, actorEntry->pos.x, actorEntry->pos.y,
                                         actorEntry->pos.z, rotX, rotY, rotZ, actorEntry->params & 0xFFFF,
                                         actorEntry->rot.y & 0x7F,
                                         ((actorEntry->rot.x & 7) << 7) | (actorEntry->rot.z & 0x7F), NULL, arg3);
}
#endif
}
