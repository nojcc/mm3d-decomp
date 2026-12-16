/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_scene.c.
 * Object_GetSlot is unchanged. Object_IsLoaded counts an object as loaded once its id is not negative (MM3D's;
 * mm tests id > 0). Entrance_CreateFromSpawn keeps the entrance's scene and sets the spawn with layer 0, where mm
 * keeps the current layer, and MM3D's entrance is a word without mm's masks,
 * shifted as unsigned. Scene_SetExitFade sets the transition type only while PlayState.unk_CCAA is 0, and clears
 * unk_C535 with it (MM3D's); its Entrance_GetTransitionFlags is FUN_0018e58c. */
#include "global.h"

extern "C" {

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
    s32 scene = (u32)gCommonData.entrance >> 9;

    return (scene << 9) | (spawn << 4);
}

void Scene_SetExitFade(PlayState* play) {
    if (play->unk_CCAA == 0) {
        play->transitionType = FUN_0018e58c(play->nextEntrance) & 0x7F;
        play->unk_C535 = 0;
    }
}
}
