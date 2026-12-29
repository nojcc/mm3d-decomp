// A cursed object that turns clean once its area is purified. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Purify/z_obj_purify.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_PURIFY_H
#define MM3D_Z_OBJ_PURIFY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjPurify;

typedef void (*ObjPurifyActionFunc)(struct ObjPurify*, PlayState*);

typedef struct ObjPurify {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjPurifyActionFunc actionFunc;
    /* 0x210 */ u8 gfxIndex;
    /* 0x211 */ char unk_211[0x3];
    /* 0x214 */ void* unk_214[4]; // MM3D's models, two opaque then two translucent by gfxIndex; Init clears them
    /* 0x224 */ s16 timer;        // the purify wait; 45 frames (mm's 30, scaled by 3 / 2)
    /* 0x226 */ s16 objectSlot;
    /* 0x228 */ f32 unk168[2]; // mm's unk168
} ObjPurify;

// MM3D's is 0x28 bytes, mm's 0x20; only the fields Init reads are named.
typedef struct ObjPurifyInfo {
    /* 0x00 */ s16 objectId;
    /* 0x04 */ f32 scale;
    /* 0x08 */ char unk_08[0x1C];
    /* 0x24 */ u8 isDekuCity;
} ObjPurifyInfo; // size = 0x28

#define OBJPURIFY_GET_INFO_INDEX(thisx) ((thisx)->params & 0xF)
#define OBJPURIFY_GET_UNK_FLAG(thisx) (((thisx)->params >> 0xC) & 1)

extern ObjPurifyInfo sObjPurifyInfo[]; // 0x0068BAB8

void ObjPurify_Init(Actor* thisx, PlayState* play);         // 0x40A5BC
void func_80A84EC0(ObjPurify* self, PlayState* play);       // 0x2CE19C
void func_80A851C8(Actor* thisx, PlayState* play);          // 0x466DE0
void func_80A85074(ObjPurify* self, PlayState* play);       // 0x340234
void func_80A85304(Actor* thisx, PlayState* play);          // 0x488870
void func_80A85010(ObjPurify* self, PlayState* play);       // 0x3821F8
void ObjPurify_DoNothing(ObjPurify* self, PlayState* play); // 0x340230

static inline s32 ObjPurify_IsPurified(ObjPurify* self) {
    ObjPurifyInfo* info = &sObjPurifyInfo[OBJPURIFY_GET_INFO_INDEX(&self->dyna.actor)];

    if (!info->isDekuCity) {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_12_01)) {
            return true;
        }
    } else {
        if (CHECK_WEEKEVENTREG(WEEKEVENTREG_CLEARED_WOODFALL_TEMPLE)) {
            return true;
        }
    }
    return false;
}

#ifdef __cplusplus
}
#endif

#endif
