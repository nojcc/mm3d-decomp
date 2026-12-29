/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_en_item00.c. Function bodies as mm's but for `this`, which is `self` in C++, and what is noted below.
 * D_801AE194 and D_801AE214 are this file's data, placed at their addresses (symbols/data.csv); MM3D's tables hold
 * mm's values.
 * func_800A640C tests actor.params < ITEM00_RECOVERY_HEART where mm tests <= ITEM00_RUPEE_RED (the same values), and
 * turns shape.rot.y by 0x280 a frame, mm's 0x3C0 scaled for 30 frames a second.
 * EnItem00_Draw draws one model for every item (0x428B70, 0x428B7C) on a copy of the actor's modelMtx, larger and
 * higher for a Goron, a Zora and the Fierce Deity (0x428A44 to 0x428B64), where mm draws each kind its own way. With
 * the player's PLAYER_STATE1_400 set it draws only the heart piece and container, small key, shield, map and compass
 * (0x4289EC to 0x428A1C). FUN_003d0a88 (mm's EnItem00_Destroy) also frees MM3D's model (0x3D0AA0).
 * func_800A6A40 (0x4D9E8C) tests actor.params < ITEM00_RECOVERY_HEART where mm tests <= ITEM00_RUPEE_RED (0x4D9EF8),
 * copies the player's position through core registers (0x4D9EDC to 0x4D9EF0), which only CopyVec3f gives, and raises
 * the item by the player's form, a Goron's by PLAYER_STATE3_1000 and PLAYER_STATE3_80000 (0x4D9F54 to 0x4DA000), where
 * mm adds 20 for an adult. */
#include "global.h"
#include "copy_vec3f.h"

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

u8 D_801AE214[32] = { 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

s32 func_800A817C(s32 index) {
    if ((index < 0) || (index >= ARRAY_COUNT(D_801AE214))) {
        return 0;
    }

    return D_801AE214[index];
}

bool Item_CanDropBigFairy(PlayState* play, s32 index, s32 collectibleFlag) {
    return (func_800A8150(index) == ITEM00_BIG_FAIRY) && (!Flags_GetCollectible(play, collectibleFlag));
}

void func_800A640C(EnItem00* self, PlayState* play);
void func_800A6650(EnItem00* self, PlayState* play);

#ifdef NON_MATCHING
// func_800A6650: 9 words off, 2 instructions long. MM3D defines the effect colors and vectors in this file and loads
// each pair's second address, taking the first as an offset from it; they are extern here because the colors (0x67A6AC)
// sit 0x27C bytes before D_801AE194 with this file's other data between, and the vectors are .bss that the file's
// static initialiser (0x6199B8) fills with mm's { 0.0f, 0.1f, 0.0f } and { 0.0f, 0.01f, 0.0f }.
extern Color_RGBA8 sEffectPrimColor;
extern Color_RGBA8 sEffectEnvColor;
extern Vec3f sEffectVelocity;
extern Vec3f sEffectAccel;

void func_800A6650(EnItem00* self, PlayState* play) {
    s32 pad;
    Vec3f pos;

    if (self->actor.params <= ITEM00_RUPEE_RED) {
        self->actor.shape.rot.y += 0x280;
    }

    if ((play->gameplayFrames & 1) != 0) {
        pos.x = self->actor.world.pos.x + Rand_CenteredFloat(10.0f);
        pos.y = self->actor.world.pos.y + Rand_CenteredFloat(10.0f);
        pos.z = self->actor.world.pos.z + Rand_CenteredFloat(10.0f);
        EffectSsKirakira_SpawnSmall(play, &pos, &sEffectVelocity, &sEffectAccel, &sEffectPrimColor, &sEffectEnvColor);
    }

    if (self->actor.bgCheckFlags & (BGCHECKFLAG_GROUND | BGCHECKFLAG_GROUND_TOUCH)) {
        if (self->actor.velocity.y > -2.0f) {
            self->actionFunc = func_800A640C;
        } else {
            self->actor.velocity.y *= -0.8f;
            self->actor.bgCheckFlags &= ~BGCHECKFLAG_GROUND;
        }
    }
}
#endif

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
// Item_DropCollectible2, which inlines it too: 56 words off, 6 words long. MM3D keeps play in r7 where this keeps it in
// r9, and reaches the items, magicLevel and health through literals for gCommonData and gCommonData + 0x100.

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

Actor* Item_DropCollectible2(PlayState* play, Vec3f* spawnPos, u32 params) {
    Actor* spawnedActor = NULL;
    s32 pad;
    s32 param10000 = params & 0x10000;
    s16 param8000 = params & 0x8000;
    s16 param7F00 = params & 0x7F00;

    params &= 0xFF;

    if ((params & 0xFF) == ITEM00_3_HEARTS) {
        return NULL;
    }

    if ((((params & 0xFF) == ITEM00_FLEXIBLE) || ((params & 0xFF) == ITEM00_BIG_FAIRY)) && (param10000 == 0)) {
        if ((params & 0xFF) == ITEM00_FLEXIBLE) {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELF, spawnPos->x, spawnPos->y + 40.0f,
                                       spawnPos->z, 0, 0, 0, FAIRY_PARAMS(2, true, param7F00 >> 8), 1);
        } else {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ELFORG, spawnPos->x, spawnPos->y + 40.0f,
                                       spawnPos->z, 0, 0, 0, STRAY_FAIRY_PARAMS((param7F00 >> 8) & 0x7F, 0, 7), 1);
        }
        if (Flags_GetCollectible(play, (param7F00 >> 8) & 0x7F) == 0) {
            SoundSource_PlaySfxAtFixedWorldPos(play, spawnPos, 40, NA_SE_EV_BUTTERFRY_TO_FAIRY);
        }
    } else {
        params = func_800A7650(params & 0xFF);
        if (params != ITEM00_NO_DROP) {
            spawnedActor = Actor_Spawn(&play->actorCtx, play, ACTOR_EN_ITEM00, spawnPos->x, spawnPos->y, spawnPos->z, 0,
                                       0, 0, (s32)params | param8000 | param7F00, 1);
            if (spawnedActor != NULL) {
                if (param8000 == 0) {
                    spawnedActor->velocity.y = 0.0f;
                    spawnedActor->speed = 0.0f;
                    if (param10000 != 0) {
                        spawnedActor->gravity = 0.0f;
                    } else {
                        spawnedActor->gravity = -0.9f;
                    }
                    spawnedActor->world.rot.y = Rand_CenteredFloat(0x10000);
                    spawnedActor->flags |= 0x10;
                }
            }
        }
    }

    return spawnedActor;
}
#endif

void func_800A640C(EnItem00* self, PlayState* play) {
    if ((self->actor.params < ITEM00_RECOVERY_HEART) ||
        ((self->actor.params == ITEM00_RECOVERY_HEART) && (self->unk152 < 0)) ||
        (self->actor.params == ITEM00_HEART_PIECE) || (self->actor.params == ITEM00_HEART_CONTAINER)) {
        self->actor.shape.rot.y += 0x280;
    } else if ((self->actor.params >= ITEM00_SHIELD_HERO) && (self->actor.params != ITEM00_DEKU_NUTS_10) &&
               (self->actor.params < ITEM00_BOMBS_0)) {
        if (self->unk152 == -1) {
            if (!Math_SmoothStepToS(&self->actor.shape.rot.x, self->actor.world.rot.x - 0x4000, 2, 0xBB8, 0x5DC)) {
                self->unk152 = -2;
            }
        } else if (!Math_SmoothStepToS(&self->actor.shape.rot.x, -0x4000 - self->actor.world.rot.x, 2, 0xBB8, 0x5DC)) {
            self->unk152 = -1;
        }

        Math_SmoothStepToS(&self->actor.world.rot.x, 0, 2, 0x9C4, 0x1F4);
    } else if ((self->actor.params == ITEM00_MAP) || (self->actor.params == ITEM00_COMPASS)) {
        self->unk152 = -1;
        self->actor.shape.rot.y += 0x280;
    }

    if ((self->actor.params == ITEM00_HEART_PIECE) || (self->actor.params == ITEM00_HEART_CONTAINER)) {
        self->actor.shape.yOffset = (Math_SinS(self->actor.shape.rot.y) * 150.0f) + 850.0f;
    }

    Math_SmoothStepToF(&self->actor.speed, 0.0f, 1.0f, 0.5f, 0.0f);

    if (self->unk14C == 0) {
        if ((self->actor.params != ITEM00_SMALL_KEY) && (self->actor.params != ITEM00_HEART_PIECE) &&
            (self->actor.params != ITEM00_HEART_CONTAINER)) {
            self->unk14C = -1;
        }
    }

    if (self->unk152 == 0) {
        if ((self->actor.params != ITEM00_SMALL_KEY) && (self->actor.params != ITEM00_HEART_PIECE) &&
            (self->actor.params != ITEM00_HEART_CONTAINER)) {
            Actor_Kill(&self->actor);
        }
    }

    if ((self->actor.gravity != 0.0f) && !(self->actor.bgCheckFlags & BGCHECKFLAG_GROUND)) {
        self->actionFunc = func_800A6650;
    }
}

void func_800A6A40(EnItem00* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    if (self->getItemId != GI_NONE) {
        if (!Actor_HasParent(&self->actor, play)) {
            Actor_OfferGetItem(&self->actor, play, self->getItemId, 50.0f, 80.0f);
            self->unk152++;
        } else {
            self->getItemId = GI_NONE;
        }
    }

    if (self->unk152 == 0) {
        Actor_Kill(&self->actor);
        return;
    }

    CopyVec3f(&self->actor.world.pos, &player->actor.world.pos);

    if (self->actor.params < ITEM00_RECOVERY_HEART) {
        self->actor.shape.rot.y += 0x3C0;
    } else if (self->actor.params == ITEM00_RECOVERY_HEART) {
        self->actor.shape.rot.y = 0;
    }

    self->actor.world.pos.y += (40.0f + (Math_SinS(self->unk152 * 15000) * (self->unk152 * 0.3f)));

    switch (GET_PLAYER_FORM) {
        case PLAYER_FORM_HUMAN:
            self->actor.world.pos.y += 10.0f;
            break;

        case PLAYER_FORM_DEKU:
            self->actor.world.pos.y += 5.0f;
            break;

        case PLAYER_FORM_GORON:
            self->actor.world.pos.y +=
                (player->stateFlags3 & (PLAYER_STATE3_1000 | PLAYER_STATE3_80000)) ? 15.0f : 40.0f;
            break;

        case PLAYER_FORM_ZORA:
            self->actor.world.pos.y += 30.0f;
            break;

        case PLAYER_FORM_FIERCE_DEITY:
            self->actor.world.pos.y += 60.0f;
            break;
    }
}

#ifdef NON_MATCHING
// 36 words off: the game loads 1.5 and 2.0, the Fierce Deity's and the Zora's, before it tests the player's form
// (0x428A44); armcc loads them in their own case. The game's order comes out only with the two held in variables.
void EnItem00_Draw(Actor* thisx, PlayState* play) {
    EnItem00* self = (EnItem00*)thisx;
    Mtx34 mtx(self->actor.modelMtx);

    if (GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_400) {
        switch (self->actor.params) {
            case ITEM00_HEART_PIECE:
            case ITEM00_HEART_CONTAINER:
            case ITEM00_SMALL_KEY:
            case ITEM00_SHIELD_HERO:
            case ITEM00_MAP:
            case ITEM00_COMPASS:
                break;

            default:
                return;
        }
    }

    if (!(self->unk14E & self->unk150) && (self->model != NULL)) {
        switch (GET_PLAYER_FORM) {
            case PLAYER_FORM_GORON:
                Mtx_Scale(&mtx, 1.8f, 1.8f, 1.8f);
                mtx.mf[1][3] += 5.0f;
                break;

            case PLAYER_FORM_FIERCE_DEITY:
            case PLAYER_FORM_ZORA:
                Mtx_Scale(&mtx, 1.5f, 1.5f, 1.5f);
                mtx.mf[1][3] += 2.0f;
                break;
        }
        FUN_001fe898(self->model, &mtx);
        FUN_0020a898(self->model, 1);
    }
}
#endif

void FUN_003d0a88(Actor* thisx, PlayState* play) {
    EnItem00* self = (EnItem00*)thisx;

    Collider_DestroyCylinder(play, &self->collider);
    FUN_004d196c(self, &self->model, NULL);
}
}
