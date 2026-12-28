// The masks seen in cutscenes. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Dm_Char05/z_dm_char05.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_DM_CHAR05_H
#define MM3D_Z_DM_CHAR05_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar05;

typedef void (*DmChar05ActionFunc)(struct DmChar05*, PlayState*);

typedef struct DmChar05 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x90];
    /* 0x288 */ DmChar05ActionFunc actionFunc;
    /* 0x28C */ char unk_28C[0x2];
    /* 0x28E */ u8 unk_18E; // mm's names, after their offsets there
    /* 0x28F */ u8 objectSlot;
    /* 0x290 */ Vec3f unk_190;
} DmChar05;

void FUN_00382754(DmChar05* self, PlayState* play);  // 0x382754, mm's func_80AAC9DC
void func_80AACAE4(DmChar05* self, PlayState* play); // 0x46E304
void FUN_004c4cec(DmChar05* self, PlayState* play);  // 0x4C4CEC, mm's func_80AACD68
void FUN_00491a1c(DmChar05* self, PlayState* play);  // 0x491A1C, mm's func_80AACE5C
void FUN_004ad7ec(DmChar05* self, PlayState* play);  // 0x4AD7EC, MM3D's action for cue 570

#ifdef __cplusplus
}
#endif

#endif
