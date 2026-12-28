/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_scene.c.
 * Object_GetSlot is unchanged. Object_IsLoaded counts an object as loaded once its id is not negative (MM3D's;
 * mm tests id > 0). Entrance_CreateFromSpawn keeps the entrance's scene and sets the spawn with layer 0, where mm
 * keeps the current layer, and MM3D's entrance is a word without mm's masks,
 * shifted as unsigned. Scene_SetExitFade sets the transition type only while PlayState.unk_CCAA is 0, and clears
 * unk_C535 with it (MM3D's); its Entrance_GetTransitionFlags is FUN_0018e58c.
 * FUN_0014c340 has the body of mm's Scene_ResetTransitionActorList, and is called in its place (0x1382D4).
 * Scene_CommandSkyboxSettings (0x4ECCB8, entry 0x11 of D_00692758) takes the scene file first and returns s32, as
 * D_00692758's entries do (mm's takes play and cmd and returns void), and drops mm's Scene_LoadAreaTextures; MM3D's
 * bytes 2 and 3 are set, over 255, on PlayState.unk_0100 when byte 3 is not 0 (0x4ECCF0 to 0x4ECD4C). */
#include "global.h"
#include "z3Dscene.h"
#include "grezzo/class_00639d78.h"
#include "sdk/result.h"

extern "C" {

extern const char D_006927E4[][52]; // 0x006927E4: the objects' files, by id
void FUN_001d4614(ZARInfo* zarInfo, s32 objectId, void* data, u32 size, s32 arg4); // 0x1D4614

s32 Object_GetSlot(ObjectContext* objectCtx, s16 objectId) {
    s32 i;

    for (i = 0; i < objectCtx->numEntries; i++) {
        if (ABS_ALT(objectCtx->slots[i].id) == objectId) {
            return i;
        }
    }

    return OBJECT_SLOT_NONE;
}

s32 Object_IsLoaded(ObjectContext* objectCtx, s32 slot) {
    return objectCtx->slots[slot].id >= 0;
}

u16 Entrance_CreateFromSpawn(s32 spawn) {
    s32 scene = (u32)gCommonData.entrance >> 9; // the entrance without its spawn and layer

    return (scene << 9) | (spawn << 4);
}

void Scene_SetExitFade(PlayState* play) {
    if (play->unk_CCAA == 0) {
        play->transitionType = FUN_0018e58c(play->nextEntrance) & 0x7F;
        play->unk_C535 = 0;
    }
}

// 0x1758A4: MM3D's Object_UpdateEntries. Asks for the file of each object whose id is negative, sets the object up once
// the file is read, and returns whether nothing is left to load.
bool FUN_001758a4(ObjectContext* objectCtx) {
    s32 i = 0;
    ObjectEntry* entry = objectCtx->slots;
    bool done = true;

    for (; i < objectCtx->numEntries; i++) {
        if (entry->id < 0) {
            s32 id = -entry->id;
            const char* path = D_006927E4[id];

            if (entry->request == NULL) {
                entry->segment = NULL;
                entry->size = 0;
                entry->request = FUN_0020a9dc(path);
                entry->request->SetUnk0C(id | 0x40000000);
                FUN_001f1990(&D_006F8180, entry->request);
                done = false;
            } else if (!FUN_001cdb04(entry->request)) {
                done = false;
            } else {
                s16 loaded = id;

                entry->id = loaded;
                if (!SdkResult_IsFailure(entry->request->GetResult())) {
                    entry->segment = entry->request->GetData();
                    entry->size = entry->request->GetSize();
                    FUN_001d4614(&entry->zarInfo, loaded, entry->segment, entry->size, 0);
                }
                FUN_001de154(entry->request);
                entry->request = NULL;
            }
        }
        entry++;
    }
    return done;
}

void FUN_0014c340(GameState* state, TransitionActorList* transitionActors) {
    transitionActors->count = 0;
}

s32 Scene_CommandSkyboxSettings(char* scene, PlayState* play, SceneCmd* cmd) {
    play->skyboxId = cmd->skyboxSettings.skyboxId & 3;
    play->skyboxConfig = play->changeSkyboxNextConfig = cmd->skyboxSettings.skyboxConfig;
    play->lightMode = cmd->skyboxSettings.envLightMode;

    if (cmd->skyboxSettings.unk_3 != 0) {
        FUN_00609e30(play->unk_0100);
        FUN_001baffc(play->unk_0100, cmd->skyboxSettings.unk_2 / 255.0f, 1.0f);
        FUN_001bafe4(play->unk_0100, cmd->skyboxSettings.unk_3 / 255.0f, 1.0f);
        FUN_001bafcc(play->unk_0100, 1);
    }
    return true;
}
}
