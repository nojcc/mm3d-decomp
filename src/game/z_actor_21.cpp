/* armcc 5.04 b82 NON_MATCHING. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_actor.c.
 * Actor_SpawnAsChildAndCutscene, with Flags_GetClear, Actor_AddToCategory, Actor_FreeOverlay and
 * Actor_LoadOverlay inlined. MM3D's:
 *   - no overlay is loaded (0x1F49FC), and one more argument goes to mm's Actor_Init (0x1F4C48);
 *   - the object's slot is tested below 0 (0x1F4A2C), where mm tests for -1 or less;
 *   - it makes the actor's material and sets unk_1F4 (0x1F4B9C to 0x1F4BD8). */
#include <new>
#include "global.h"
#include "unk_17f1f4.h"
#include "source_locations.h"

extern "C" {

#ifdef NON_MATCHING
#define HALFDAYBIT_ALL 0x3FF // mm's

// About 47 words off.
static void Actor_AddToCategory(ActorContext* actorCtx, Actor* actor, u8 actorCategory) {
    Actor* actorAux;
    Actor* lastActor;

    actor->category = actorCategory;

    actorCtx->totalLoadedActors++;
    actorCtx->actorLists[actorCategory].length++;
    lastActor = actorCtx->actorLists[actorCategory].head;

    if (lastActor == NULL) {
        actorCtx->actorLists[actorCategory].head = actor;
        return;
    }

    actorAux = lastActor->next;
    while (actorAux != NULL) {
        lastActor = actorAux;
        actorAux = actorAux->next;
    }

    lastActor->next = actor;
    actor->prev = lastActor;
}

static void Actor_FreeOverlay(ActorOverlay* entry) {
    if (entry->numLoaded == 0) {
        if (entry->loadedRamAddr != NULL) {
            if (!(entry->allocType & ALLOCTYPE_PERMANENT)) {
                if (entry->allocType & ALLOCTYPE_ABSOLUTE) {
                    entry->loadedRamAddr = NULL;
                } else {
                    FUN_001dace8(D_0072F7F0, entry->loadedRamAddr);
                    entry->loadedRamAddr = NULL;
                }
            }
        }
    }
}

static ActorProfile* Actor_LoadOverlay(ActorContext* actorCtx, s16 index) {
    ActorOverlay* overlayEntry = &D_00657768[index];
    ActorProfile* profile;

    if (overlayEntry->vramStart == NULL) {
        profile = overlayEntry->profile;
    }

    return profile;
}

Actor* Actor_SpawnAsChildAndCutscene(ActorContext* actorCtx, PlayState* play, s16 index, f32 x, f32 y, f32 z, s16 rotX,
                                     s16 rotY, s16 rotZ, s32 params, u32 csId, u32 halfDaysBits, Actor* parent,
                                     s32 arg13) {
    Actor* actor;
    ActorProfile* profile;
    s32 objectSlot;
    ActorOverlay* overlayEntry;

    if (actorCtx->totalLoadedActors >= 255) {
        return NULL;
    }

    profile = Actor_LoadOverlay(actorCtx, index);
    if (profile == NULL) {
        return NULL;
    }

    objectSlot = Object_GetSlot(&play->objectCtx, profile->objectId);
    if ((objectSlot < 0) ||
        ((profile->type == ACTORCAT_ENEMY) && (play->actorCtx.sceneFlags.clearedRoom & (1 << play->roomNum)) &&
         (profile->id != ACTOR_BOSS_05))) {
        Actor_FreeOverlay(&D_00657768[index]);
        return NULL;
    }

    actor = (Actor*)FUN_001df978(D_0072F7F0, profile->instanceSize, LOC_z_actor_cpp_10836);
    if (actor == NULL) {
        Actor_FreeOverlay(&D_00657768[index]);
        return NULL;
    }

    overlayEntry = &D_00657768[index];
    if (overlayEntry->vramStart != NULL) {
        overlayEntry->numLoaded++;
    }

    memset(actor, 0, profile->instanceSize);
    actor->overlayEntry = overlayEntry;
    actor->id = profile->id;
    actor->flags = profile->flags;

    if (profile->id == ACTOR_EN_PART) {
        actor->objectSlot = rotZ;
        rotZ = 0;
    } else {
        actor->objectSlot = objectSlot;
    }

    actor->init = profile->init;
    actor->destroy = profile->destroy;
    actor->update = profile->update;
    actor->draw = profile->draw;

    if (parent != NULL) {
        actor->room = parent->room;
        actor->parent = parent;
        parent->child = actor;
    } else {
        actor->room = play->roomNum;
    }

    actor->home.pos.x = x;
    actor->home.pos.y = y;
    actor->home.pos.z = z;
    actor->home.rot.x = rotX;
    actor->home.rot.y = rotY;
    actor->home.rot.z = rotZ;
    actor->params = params & 0xFFFF;
    actor->csId = csId & 0x7F;

    if (actor->csId == 0x7F) {
        actor->csId = CS_ID_NONE;
    }

    if (halfDaysBits != 0) {
        actor->halfDaysBits = halfDaysBits;
    } else {
        actor->halfDaysBits = HALFDAYBIT_ALL;
    }

    actor->unk_17C = new (FUN_001df978(D_0072F7F0, sizeof(Unk1D7194), LOC_z_actor_cpp_10944)) Unk1D7194();
    ((ModelMaterial*)actor->unk_17C)->unk_000 = FUN_001da234();
    actor->unk_1F4 = 1.0f;

    Actor_AddToCategory(actorCtx, actor, profile->type);
    FUN_001910b8(actor, play, arg13);

    return actor;
}
#endif
}
