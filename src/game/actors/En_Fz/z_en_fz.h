// The Freezard. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Fz/z_en_fz.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_FZ_H
#define MM3D_Z_EN_FZ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENFZ_GET_APPEAR_TYPE(thisx) ((thisx)->params & 0x4000)

#define FZ_STATE_HIDDEN 0
#define FZ_STATE_FULLSIZE 1
#define FZ_STATE_CHANGING 2

struct EnFz;

typedef void (*EnFzActionFunc)(struct EnFz*, PlayState*);

typedef struct EnFz {
    /* 0x0000 */ Actor actor;
    /* 0x01F8 */ EnFzActionFunc actionFunc;
    /* 0x01FC */ char unk_1FC[0x14D4];
    /* 0x16D0 */ Vec3f originPos;
    /* 0x16DC */ char unk_16DC[0x10];
    /* 0x16EC */ f32 speedXZ;
    /* 0x16F0 */ u32 envAlpha;
    /* 0x16F4 */ s16 wizrobeFlag;
    /* 0x16F6 */ s16 internalClock;
    /* 0x16F8 */ s16 unusedTimer;
    /* 0x16FA */ s16 mainTimer;
    /* 0x16FC */ u8 isBgEnabled;
    /* 0x16FD */ u8 isMoving;
    /* 0x16FE */ u8 isColliderActive;
    /* 0x16FF */ u8 hitCounter;
    /* 0x1700 */ s16 unkBD0;
    /* 0x1702 */ s16 unkBD2;
    /* 0x1704 */ s16 unkBD4;
    /* 0x1706 */ u8 state;
    /* 0x1707 */ u8 drawBody;
    /* 0x1708 */ u8 isDying;
} EnFz;

void EnFz_IdleStationary(EnFz* self, PlayState* play); // 0x24553C
void EnFz_AimForSkate(EnFz* self, PlayState* play);    // 0x5467EC
void EnFz_Die(EnFz* self, PlayState* play);            // 0x52D2AC
void EnFz_SetupDie(EnFz* self, PlayState* play);       // 0x31A37C
void EnFz_Disappear(EnFz* self, PlayState* play);      // 0x51AF98
void EnFz_SetupWait(EnFz* self);                       // 0x2D8EC4
void EnFz_Wait(EnFz* self, PlayState* play);           // 0x51B174
void EnFz_Appear(EnFz* self, PlayState* play);         // 0x51B0B0

#ifdef __cplusplus
}
#endif

#endif
