// The fish, bug and butterfly group spawner. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Mure/z_obj_mure.h and .c, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_MURE_H
#define MM3D_Z_OBJ_MURE_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct ObjMure;

typedef void (*ObjMureActionFunc)(struct ObjMure*, PlayState*);

typedef enum {
    /* 0 */ OBJMURE_TYPE_GRASS,
    /* 1 */ OBJMURE_TYPE_UNDEFINED,
    /* 2 */ OBJMURE_TYPE_FISH,
    /* 3 */ OBJMURE_TYPE_BUGS,
    /* 4 */ OBJMURE_TYPE_BUTTERFLY,
    /* 5 */ OBJMURE_TYPE_MAX
} ObjMureType;

#define OBJMURE_MAX_SPAWNS 15

typedef struct {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ u8 unk_1F8[0x5F];
    /* 0x257 */ u8 unk_197; // the N64 game's name, after its offset
} ObjMureChild;

typedef struct ObjMure {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ObjMureActionFunc actionFunc;
    /* 0x1FC */ s16 chNum;
    /* 0x1FE */ s16 ptn;
    /* 0x200 */ s16 svNum;
    /* 0x202 */ s16 type;
    /* 0x204 */ Actor* children[OBJMURE_MAX_SPAWNS];
    /* 0x240 */ s8 childrenStates[OBJMURE_MAX_SPAWNS];
    /* 0x250 */ s16 unk_19C; // the N64 game's names, after their offsets
    /* 0x252 */ s16 unk_19E;
    /* 0x254 */ s16 unk_1A0;
} ObjMure; // size = 0x258

// mm's sZClip, sMaxChildSpawns and sTypeGroupBehaviorFunc in z_obj_mure.c.
extern f32 sObjMureZClip[OBJMURE_TYPE_MAX];                               // 0x0068B7F8
extern s32 sObjMureMaxChildSpawns[];                                      // 0x0068B80C
extern ObjMureActionFunc sObjMureTypeGroupBehaviorFunc[OBJMURE_TYPE_MAX]; // 0x0068B83C

void FUN_002d296c(ObjMure* self, PlayState* play);            // 0x2D296C, mm's ObjMure_InitialAction (z_obj_mure.c)
void ObjMure_CulledState(ObjMure* self, PlayState* play);     // 0x526678
void ObjMure_SetFollowTargets(ObjMure* self, f32 randMax);    // 0x592414
void ObjMure_SetChildToFollowPlayer(ObjMure* self, s32 idx1); // 0x529FB0
void ObjMure_GroupBehavior0(ObjMure* self, PlayState* play);  // 0x3459A4
void ObjMure_ActiveState(ObjMure* self, PlayState* play);     // 0x544ED8

#ifdef __cplusplus
}
#endif

#endif
