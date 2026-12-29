/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_snap.c.
 * Function body as mm's but for the save, which is MM3D's CommonData (include/z3Dsave.h): its SaveData holds the
 * picture flags directly where the N64 game's has them in saveInfo. Snap_SetFlag is static (MM3D inlines it into
 * Snap_RecordPictographedActors), and PictoActor's validationFunc is at MM3D's 0x1F8 (0x1AD8C0). */
#include "game/actors/En_Kakasi/z_en_kakasi.h"

extern "C" {

u32 Snap_CheckFlag(s32 flag) {
    CommonData* saveCtx = &gCommonData;

    if (flag < 0x20) {
        return saveCtx->save.pictoFlags0 & (1 << flag);
    } else {
        flag &= 0x1F;
        return saveCtx->save.pictoFlags1 & (1 << flag);
    }
}

static void Snap_SetFlag(s32 flag) {
    if (flag < 0x20) {
        gCommonData.save.pictoFlags0 |= (1 << flag);
    } else {
        flag &= 0x1F;
        gCommonData.save.pictoFlags1 |= (1 << flag);
    }
}

s32 Snap_RecordPictographedActors(PlayState* play) {
    PictoActor* pictoActor;
    Actor* actor;
    s32 category = 0;
    s32 seen;
    s32 validCount = 0;

    gCommonData.save.pictoFlags0 = 0;
    gCommonData.save.pictoFlags1 = 0;

    if (play->sceneNum == SCENE_20SICHITAI) {
        Snap_SetFlag(PICTO_VALID_IN_SWAMP);
    }

    for (; category < ACTORCAT_COUNT; category++) {
        for (actor = play->actorCtx.actorLists[category].head; actor != NULL; actor = actor->next) {
            seen = 0;

            // Actors which must be pictographed in a specific scene
            switch (play->sceneNum) {
                case SCENE_20SICHITAI:
                    if ((actor->id == ACTOR_EN_MNK) || (actor->id == ACTOR_EN_BIGOKUTA)) {
                        seen = PICTO_SEEN_IN_SCENE;
                    }
                    break;

                default:
                    seen = 0;
                    break;
            }

            // Actors which may be pictographed anywhere
            switch (actor->id) {
                case ACTOR_EN_KAKASI:
                    if (KAKASI_GET_ABOVE_GROUND(actor) == 1) {
                        seen |= PICTO_SEEN_ANYWHERE;
                        break; // falls through if it is not above ground, in mm too
                    }
                case ACTOR_EN_ZOV:
                    seen |= PICTO_SEEN_ANYWHERE;
                    break;

                case ACTOR_EN_BAL:
                    seen |= PICTO_SEEN_ANYWHERE;
                    break;

                case ACTOR_EN_DNQ:
                    seen |= PICTO_SEEN_ANYWHERE;
                    break;

                case ACTOR_EN_GE1:
                case ACTOR_EN_GE3:
                case ACTOR_EN_KAIZOKU:
                case ACTOR_EN_GE2:
                    seen |= PICTO_SEEN_ANYWHERE;
                    break;

                default:
                    break;
            }

            if (!seen) {
                continue;
            }

            // If actor is recordable, run its validity function and record if valid
            pictoActor = (PictoActor*)actor;
            if (pictoActor->validationFunc != NULL) {
                if (pictoActor->validationFunc(play, actor) == 0) {
                    validCount++;
                }
            }
        }
    }

    return validCount;
}
}
