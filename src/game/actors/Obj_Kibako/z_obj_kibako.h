// The small crate. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Kibako/z_obj_kibako.h, with MM3D's layout: mm's fields 0xB4 bytes later, then a
// skeleton (the bank 1 crate) or a model (bank 0), and the play state, which the spin statics live in.
#ifndef MM3D_Z_OBJ_KIBAKO_H
#define MM3D_Z_OBJ_KIBAKO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define KIBAKO_COLLECTIBLE_ID(thisx) ((thisx)->params & 0x3F)
#define KIBAKO_COLLECTIBLE_FLAG(thisx) (((thisx)->params >> 0x8) & 0x7F)
#define KIBAKO_BANK_INDEX(thisx) (((thisx)->params >> 0xF) & 1)
#define KIBAKO_BOMBER_CAN_HIDE_IN_BOX(thisx) (((thisx)->params >> 7) & 1)

struct ObjKibako;

typedef void (*ObjKibakoActionFunc)(struct ObjKibako*, PlayState*);

typedef struct ObjKibako {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjKibakoActionFunc actionFunc;
    /* 0x1FC */ ColliderCylinder collider;
    /* 0x254 */ s16 timer;
    /* 0x256 */ s16 objectSlot;
    /* 0x258 */ s8 isDropCollected;
    /* 0x259 */ s8 unk199;
    /* 0x25A */ char unk_25A[0x2];
    /* 0x25C */ SkelAnime skelAnime; // bank 1's crate
    /* 0x2E4 */ char unk_2E4[0x4];
    /* 0x2E8 */ SkelJoint jointTable[1];
    /* 0x31C */ SkelJoint morphTable[1];
    /* 0x350 */ void* model;     // bank 0's crate (FUN_001f4fec)
    /* 0x354 */ PlayState* play; // MM3D's: mm's file-level spin statics are the play state's (0xCDA8)
    /* 0x358 */ u8 isOccupied;   // MM3D's: set while a Bomber hides in the crate; it plays animations 0 and 1
    /* 0x359 */ char unk_359[0x3];
    /* 0x35C */ f32 endFrame; // the last frame of the bank 1 crate's animation
} ObjKibako;                  // size = 0x360

// Animations are indices in MM3D: the bank 1 crate's.
#define KIBAKO_ANIM_0 ((struct AnimationHeader*)0)
#define KIBAKO_ANIM_1 ((struct AnimationHeader*)1)
#define KIBAKO_ANIM_2 ((struct AnimationHeader*)2)

void ObjKibako_Init(Actor* thisx, PlayState* play2);         // 0x409E34
void ObjKibako_Destroy(Actor* thisx, PlayState* play2);      // 0x409F54
void ObjKibako_Update(Actor* thisx, PlayState* play);        // 0x466498
void ObjKibako_Draw(Actor* thisx, PlayState* play);          // 0x466420
void ObjKibako_AirBreak(ObjKibako* self, PlayState* play);   // 0x2F335C
void ObjKibako_WaterBreak(ObjKibako* self, PlayState* play); // 0x48BCFC
void func_80926B54(ObjKibako* self, PlayState* play);        // 0x25FB38
void FUN_002ae894(ObjKibako* self);                          // 0x2AE894
void ObjKibako_Idle(ObjKibako* self, PlayState* play);       // 0x528228
void ObjKibako_Held(ObjKibako* self, PlayState* play);       // 0x5449B8
void ObjKibako_Thrown(ObjKibako* self, PlayState* play);     // 0x525B40

#ifdef __cplusplus
}
#endif

#endif
