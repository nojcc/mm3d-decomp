// The pushable block. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Oshihiki/z_obj_oshihiki.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_OSHIHIKI_H
#define MM3D_Z_OBJ_OSHIHIKI_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjOshihiki;

typedef void (*ObjOshihikiActionFunc)(struct ObjOshihiki*, PlayState*);

#define OBJOSHIHIKI_GET_F(thisx) ((thisx)->params & 0xF)
#define OBJOSHIHIKI_GET_SWITCH_FLAG(thisx) (((thisx)->params >> 8) & 0x7F)
#define OBJOSHIHIKI_GET_FF00(thisx) (((thisx)->params >> 8) & 0xFF)

typedef enum {
    /* 0 */ OBJOSHIHIKI_F_0,
    /* 1 */ OBJOSHIHIKI_F_1,
    /* 2 */ OBJOSHIHIKI_F_2,
    /* 3 */ OBJOSHIHIKI_F_3,
    /* 4 */ OBJOSHIHIKI_F_4,
    /* 5 */ OBJOSHIHIKI_F_5
} ObjOshihikiParam;

#define OBJOSHIHIKI_FF00_0 0
#define OBJOSHIHIKI_FF00_80 0x80

#define PUSHBLOCK_ON_SCENE (1 << 0)
#define PUSHBLOCK_SETUP_ON_SCENE (1 << 1)
#define PUSHBLOCK_ON_ACTOR (1 << 2)
#define PUSHBLOCK_SETUP_ON_ACTOR (1 << 3)
#define PUSHBLOCK_PUSH (1 << 4)
#define PUSHBLOCK_SETUP_PUSH (1 << 5)
#define PUSHBLOCK_FALL (1 << 6)
#define PUSHBLOCK_SETUP_FALL (1 << 7)
#define PUSHBLOCK_MOVE_UNDER (1 << 8)

typedef struct ObjOshihiki {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ObjOshihikiActionFunc actionFunc;
    /* 0x210 */ void* unk_210;  // ObjOshihiki_Init hands it to FUN_001f4fec
    /* 0x214 */ u16 stateFlags; // PUSHBLOCK_*
    /* 0x216 */ s16 timer;
    /* 0x218 */ f32 yawSin;
    /* 0x21C */ f32 yawCos;
    /* 0x220 */ f32 pushSpeed;
    /* 0x224 */ f32 pushDist;
    /* 0x228 */ f32 direction;
    /* 0x22C */ s32 floorBgIds[5];
    /* 0x240 */ CollisionPoly* floorPolys[5];
    /* 0x254 */ f32 floorHeights[5];
    /* 0x268 */ s16 highestFloor;
    /* 0x26A */ u8 cantMove;
} ObjOshihiki;

void ObjOshihiki_Init(Actor* thisx, PlayState* play);                                    // 0x466C30
void ObjOshihiki_Update(Actor* thisx, PlayState* play);                                  // 0x4A9D48
void ObjOshihiki_OnScene(ObjOshihiki* self, PlayState* play);                            // 0x3152EC
void ObjOshihiki_SetupOnActor(ObjOshihiki* self, PlayState* play);                       // 0x4186BC
void ObjOshihiki_OnActor(ObjOshihiki* self, PlayState* play);                            // 0x314FF0
void ObjOshihiki_SetupOnScene(ObjOshihiki* self, PlayState* play);                       // 0x4186FC
void ObjOshihiki_SetGround(ObjOshihiki* self, PlayState* play);                          // 0x4C2C18
void ObjOshihiki_SetupFall(ObjOshihiki* self, PlayState* play);                          // 0x2ADD20
void ObjOshihiki_Fall(ObjOshihiki* self, PlayState* play);                               // 0x525E18
s32 ObjOshihiki_CheckWall(PlayState* play, s16 angle, f32 direction, ObjOshihiki* self); // 0x28F694

#ifdef __cplusplus
}
#endif

#endif
