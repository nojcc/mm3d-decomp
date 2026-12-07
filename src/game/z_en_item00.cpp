/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_en_item00.c. Function bodies unchanged but for `this`, which is `self` in C++. D_801AE194 is this file's
 * data, placed at its address (symbols/data.csv); MM3D's table holds mm's values. */
#include "global.h"

extern "C" {

s32 D_801AE194[32] = {
    ITEM00_NO_DROP,        ITEM00_RUPEE_GREEN, ITEM00_RUPEE_BLUE,  ITEM00_NO_DROP,         ITEM00_RUPEE_RED,
    ITEM00_RUPEE_PURPLE,   ITEM00_NO_DROP,     ITEM00_RUPEE_HUGE,  ITEM00_COMPASS,         ITEM00_MUSHROOM_CLOUD,
    ITEM00_RECOVERY_HEART, ITEM00_3_HEARTS,    ITEM00_HEART_PIECE, ITEM00_HEART_CONTAINER, ITEM00_MAGIC_JAR_SMALL,
    ITEM00_MAGIC_JAR_BIG,  ITEM00_FLEXIBLE,    ITEM00_BIG_FAIRY,   ITEM00_NO_DROP,         ITEM00_DEKU_NUTS_10,
    ITEM00_NO_DROP,        ITEM00_BOMBS_A,     ITEM00_NO_DROP,     ITEM00_NO_DROP,         ITEM00_NO_DROP,
    ITEM00_DEKU_STICK,     ITEM00_NO_DROP,     ITEM00_NO_DROP,     ITEM00_NO_DROP,         ITEM00_NO_DROP,
    ITEM00_ARROWS_10,      ITEM00_ARROWS_30,
};

s32 func_800A8150(s32 index) {
    if ((index < 0) || (index >= ARRAY_COUNT(D_801AE194))) {
        return ITEM00_NO_DROP;
    }

    return D_801AE194[index];
}

bool Item_CanDropBigFairy(PlayState* play, s32 index, s32 collectibleFlag) {
    return (func_800A8150(index) == ITEM00_BIG_FAIRY) && (!Flags_GetCollectible(play, collectibleFlag));
}

void func_800A640C(EnItem00* self, PlayState* play);

void EnItem00_WaitForHeartObject(EnItem00* self, PlayState* play) {
    s32 objectSlot = Object_GetSlot(&play->objectCtx, OBJECT_GI_HEARTS);

    if (Object_IsLoaded(&play->objectCtx, objectSlot)) {
        self->actor.objectSlot = objectSlot;
        self->actionFunc = func_800A640C;
    }
}

#ifdef NON_MATCHING
// Item_DropCollectible with func_800A7650, which it inlines: 107 words off, 2 instructions short. MM3D keeps play in r9
// and spills param20000 to the stack where this spills play, and it computes params & 0xFF at each use.
#define INV_CONTENT(item) (gCommonData.save.items[gItemSlots[item]])

void func_800A6780(EnItem00* self, PlayState* play);

static s16 func_800A7650(s16 dropId) {
    if ((((dropId == ITEM00_BOMBS_A) || (dropId == ITEM00_BOMBS_0) || (dropId == ITEM00_BOMBS_B)) &&
         (INV_CONTENT(ITEM_BOMB) == ITEM_NONE)) ||
        (((dropId == ITEM00_ARROWS_10) || (dropId == ITEM00_ARROWS_30) || (dropId == ITEM00_ARROWS_40) ||
          (dropId == ITEM00_ARROWS_50)) &&
         (INV_CONTENT(ITEM_BOW) == ITEM_NONE)) ||
        (((dropId == ITEM00_MAGIC_JAR_BIG) || (dropId == ITEM00_MAGIC_JAR_SMALL)) &&
         (gCommonData.save.magicLevel == 0))) {
        return ITEM00_NO_DROP;
    }

    if (dropId == ITEM00_RECOVERY_HEART) {
        if (gCommonData.save.healthCapacity == gCommonData.save.health) {
            return ITEM00_RUPEE_GREEN;
        }
    }

    return dropId;
}

#define FAIRY_PARAMS(type, boolParam, collectibleFlag) \
    (((type)) | (((boolParam) & 0x1) << 8) | ((((collectibleFlag) & 0x7F) << 9) & 0xFE00))
#define STRAY_FAIRY_PARAMS(flag, nonDungeonArea, type) \
    ((((flag) & 0x7F) << 9) | (((nonDungeonArea) & 7) << 6) | ((type) & 0xF))

Actor* Item_DropCollectible(PlayState* play, Vec3f* spawnPos, u32 params) {
    s32 pad;
    Actor* spawnedActor = NULL;
    s32 newParamFF;
    s32 param10000 = params & 0x10000;
    s16 param8000 = params & 0x8000;
    s16 param7F00 = params & 0x7F00;
    s32 param20000 = params & 0x20000;
    s32 paramFF = params & 0xFF;
    s32 i;

    params &= 0x7FFF;
    newParamFF = params & 0xFF;

    if (paramFF == ITEM00_3_HEARTS) {
        for (i = 0; i < 3; i++) {
            spawnedActor = Item_DropCollectible(play, spawnPos, param7F00 | ITEM00_RECOVERY_HEART | param8000);
        }
    } else if (paramFF == ITEM00_MUSHROOM_CLOUD) {
        param7F00 >>= 8;
        if (!Flags_GetCollectible(play, param7F00)) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_OBJ_KINOKO, spawnPos->x, spawnPos->y, spawnPos->z, 0, 0, 0,
                        param7F00, 1);
        }
    } else if (((paramFF == ITEM00_FLEXIBLE) || (newParamFF == ITEM00_BIG_FAIRY)) && (param10000 == 0)) {
        newParamFF = params & 0xFF;
        if (newParamFF == ITEM00_FLEXIBLE) {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELF, spawnPos->x, spawnPos->y + 40.0f,
                                       spawnPos->z, 0, 0, 0, FAIRY_PARAMS(2, true, param7F00 >> 8), 1);
            if (!Flags_GetCollectible(play, (param7F00 >> 8) & 0x7F)) {
                SoundSource_PlaySfxAtFixedWorldPos(play, spawnPos, 40, NA_SE_EV_BUTTERFRY_TO_FAIRY);
            }
        } else {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELFORG, spawnPos->x, spawnPos->y + 40.0f,
                                       spawnPos->z, 0, 0, 0, STRAY_FAIRY_PARAMS((param7F00 >> 8) & 0x7F, 0, 7), 1);
            if (param20000 == 0) {
                if (!Flags_GetCollectible(play, (param7F00 >> 8) & 0x7F)) {
                    SoundSource_PlaySfxAtFixedWorldPos(play, spawnPos, 40, NA_SE_EV_BUTTERFRY_TO_FAIRY);
                }
            }
        }
    } else {
        if (param8000 == 0) {
            params = func_800A7650(newParamFF);
        }
        if ((s32)params != ITEM00_NO_DROP) {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ITEM00, spawnPos->x, spawnPos->y, spawnPos->z, 0,
                                       0, 0, (s32)params | param8000 | param7F00, 1);
            if ((spawnedActor != NULL) && (param8000 == 0)) {
                if (param10000 == 0) {
                    spawnedActor->velocity.y = 8.0f;
                } else {
                    spawnedActor->velocity.y = -2.0f;
                }
                spawnedActor->speed = 2.0f;
                spawnedActor->gravity = -0.9f;
                spawnedActor->world.rot.y = Rand_CenteredFloat(0x10000);
                Actor_SetScale(spawnedActor, 0.0f);
                ((EnItem00*)spawnedActor)->actionFunc = func_800A6780;
                ((EnItem00*)spawnedActor)->unk152 = 0xDC;
                if ((spawnedActor->params != ITEM00_SMALL_KEY) && (spawnedActor->params != ITEM00_HEART_PIECE) &&
                    (spawnedActor->params != ITEM00_HEART_CONTAINER)) {
                    spawnedActor->room = -1;
                }
                spawnedActor->flags |= 0x0010;
            }
        }
    }

    return spawnedActor;
}
#endif
}
