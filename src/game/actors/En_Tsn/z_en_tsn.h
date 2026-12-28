// The fisherman and his seahorse actor. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Tsn/z_en_tsn.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_TSN_H
#define MM3D_Z_EN_TSN_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnTsn;

typedef void (*EnTsnActionFunc)(struct EnTsn*, PlayState*);

typedef struct EnTsn {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x2D8];
    /* 0x4D0 */ EnTsnActionFunc actionFunc;
    /* 0x4D4 */ struct EnTsn* fisherman;
    /* 0x4D8 */ char unk_4D8[0x40];
    /* 0x518 */ u16 flags;
} EnTsn;

#define ENTSN_GET_Z(thisx) ((thisx)->home.rot.z)
#define ENTSN_SET_Z(thisx, state) ((thisx)->home.rot.z = (state))

#define ENTSN_LOOK_AT_PLAYER (1 << 0)
#define ENTSN_CS_QUEUED (1 << 2)

void EnTsn_Seahorse_Idle(EnTsn* self, PlayState* play);  // 0x5843EC
void EnTsn_Seahorse_Talk(EnTsn* self, PlayState* play);  // 0x311BCC
void EnTsn_Fisherman_Talk(EnTsn* self, PlayState* play); // 0x584D40
void EnTsn_Fisherman_Idle(EnTsn* self, PlayState* play); // 0x5890A4
void FUN_002ace88(EnTsn* self, PlayState* play);         // 0x2ACE88, mm's EnTsn_Object_WaitForTextboxClose
void EnTsn_Object_Idle(EnTsn* self, PlayState* play);    // 0x543908

#ifdef __cplusplus
}
#endif

#endif
