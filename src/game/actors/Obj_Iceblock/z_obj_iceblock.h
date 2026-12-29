// The ice block made with Ice Arrows. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Obj_Iceblock/z_obj_iceblock.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_OBJ_ICEBLOCK_H
#define MM3D_Z_OBJ_ICEBLOCK_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ObjIceBlockUnkStruct {
    /* 0x0 */ s16 unk_00;
    /* 0x2 */ s16 unk_02;
    /* 0x4 */ f32 unk_04;
    /* 0x8 */ f32 unk_08;
    /* 0xC */ f32 unk_0C;
} ObjIceBlockUnkStruct; // size = 0x10

typedef struct ObjIceBlockUnkStruct2 {
    /* 0x0 */ CollisionPoly* unk_00;
    /* 0x4 */ f32 unk_04;
    /* 0x8 */ s32 unk_08;
    /* 0xC */ f32 unk_0C;
} ObjIceBlockUnkStruct2; // size = 0x10

struct ObjIceblock;

typedef void (*ObjIceblockActionFunc)(struct ObjIceblock*, PlayState*);
typedef void (*ObjIceblockExtendedDrawFunc)(struct ObjIceblock*, PlayState*);

// Its fields are mm's, 0xBC bytes later.
typedef struct ObjIceblock {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ ColliderCylinder collider; // mm's name
    /* 0x264 */ ObjIceblockActionFunc actionFunc;
    /* 0x268 */ ObjIceblockExtendedDrawFunc extendedDrawFunc;
    /* 0x26C */ s32 unk_1B0;
    /* 0x270 */ ObjIceBlockUnkStruct unk_1B4[4];
    /* 0x2B0 */ ObjIceBlockUnkStruct2 unk_1F4[5];
    /* 0x300 */ f32 unk_244;   // the water surface's height
    /* 0x304 */ Vec3f unk_248; // mm's name, after its offset there
    /* 0x310 */ char unk_310[0x10];
    /* 0x320 */ f32* unk_264;
    /* 0x324 */ f32 unk_268;
    /* 0x328 */ s16 unk_26C;
    /* 0x32A */ s16 unk_26E[4];
    /* 0x332 */ s16 unk_276;
    /* 0x334 */ s16 unk_278;
    /* 0x336 */ char unk_336[0x26];
    /* 0x35C */ s16 stateTimer; // re-used per actionFunc
    /* 0x35E */ char unk_35E[0xE];
    /* 0x36C */ s8 unk_2B0;
    /* 0x36D */ s8 spawnCutsceneTimer;
    /* 0x36E */ char unk_36E[0x2];
    /* 0x370 */ struct Model* model;      // MM3D's own, like waterModel
    /* 0x374 */ struct Model* unk_374[3]; // with model before it, the four flames' models
    /* 0x380 */ struct Model* waterModel;
    /* 0x384 */ f32 unk_2B4;
} ObjIceblock;

#define ICEBLOCK_GET_ICEBERG(thisx) ((thisx)->params & 1)

s32 func_80A23D08(ObjIceblock* self, PlayState* play);                          // 0x46B910
s32 func_80A23F90(ObjIceblock* self, PlayState* play);                          // 0x48E010
void ObjIceblock_Draw(Actor* thisx, PlayState* play2);                          // 0x4A8F58
void ObjIceBlock_AttemptSpawnCutscene(ObjIceblock* self, PlayState* play);      // 0x340538
void func_80A2586C(ObjIceblock* self, PlayState* play);                         // 0x2CF09C
void func_80A26BF8(ObjIceblock* self, PlayState* play);                         // 0x43EDD0
void func_80A25994(ObjIceblock* self, PlayState* play);                         // 0x2CF2AC
void func_80A25AA8(ObjIceblock* self, PlayState* play);                         // 0x2CF3F8
void func_80A26B74(ObjIceblock* self, PlayState* play);                         // 0x43EEC0
void func_80A2339C(PlayState* play, Vec3f* arg1, f32 arg2, f32 arg3, s32 arg4); // 0x4DEFF8
s32 FUN_0048e104(ObjIceblock* self);                                            // 0x48E104: mm's func_80A25238
s32 func_80A24954(ObjIceblock* self, PlayState* play);                          // 0x4E739C
void func_80A25BBC(ObjIceblock* self, PlayState* play);                         // 0x5789C4
void func_80A25C70(ObjIceblock* self, PlayState* play);                         // 0x523278
void func_80A25D28(ObjIceblock* self, PlayState* play);                         // 0x313064
s32 FUN_004c2e20(ObjIceblock* self, PlayState* play, f32 arg2, Vec3f* arg3);    // 0x4C2E20: mm's func_80A24118
void FUN_003139c8(ObjIceblock* self, PlayState* play);                          // 0x3139C8: where mm sets func_80A25E50
void func_80A25FD4(ObjIceblock* self, PlayState* play);                         // 0x343E0C
void func_80A262EC(ObjIceblock* self, PlayState* play);                         // 0x46E9E4

static inline void func_80A2541C(ObjIceblock* self, PlayState* play) {
    Player* player = GET_PLAYER(play);

    player->stateFlags2 &= ~PLAYER_STATE2_10;
    self->dyna.pushForce = 0.0f;
}

static inline void func_80A23690(ObjIceblock* self) {
    self->dyna.actor.velocity.y += self->dyna.actor.gravity;
    if (self->dyna.actor.velocity.y < self->dyna.actor.terminalVelocity) {
        self->dyna.actor.velocity.y = self->dyna.actor.terminalVelocity;
    }
    self->dyna.actor.world.pos.y += self->dyna.actor.velocity.y;
}

#ifdef __cplusplus
}
#endif

#endif
