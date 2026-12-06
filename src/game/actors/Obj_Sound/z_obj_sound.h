// A sound or music source. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Sound/z_obj_sound.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_SOUND_H
#define MM3D_Z_OBJ_SOUND_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ObjSoundType {
    /* 0 */ OBJ_SOUND_TYPE_SFX,
    /* 1 */ OBJ_SOUND_TYPE_BGM,
    /* 2 */ OBJ_SOUND_TYPE_FIXED_SFX,
    /* 3 */ OBJ_SOUND_TYPE_FANFARE
} ObjSoundType;

typedef struct ObjSound {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 unk_1F8;
    /* 0x1F9 */ u8 sfxType;
    /* 0x1FA */ s16 soundType;
} ObjSound;

#ifdef __cplusplus
}
#endif

#endif
