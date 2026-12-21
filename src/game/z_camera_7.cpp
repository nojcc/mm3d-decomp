/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0), commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69,
 * src/code/z_camera.c: Camera_SetStateFlag and Camera_UnsetStateFlag, unchanged. Their own unit because z_camera.cpp
 * keeps static copies that MM3D inlines there, while Play_Update, CutsceneManager_Start and others call these out of
 * line. */
#include "global.h"

extern "C" {

s16 Camera_SetStateFlag(Camera* camera, s16 flags) {
    camera->stateFlags |= flags;
    return camera->stateFlags;
}

s16 Camera_UnsetStateFlag(Camera* camera, s16 flags) {
    camera->stateFlags &= ~flags;
    return camera->stateFlags;
}
}
