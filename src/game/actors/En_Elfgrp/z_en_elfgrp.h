// A group of Stray Fairies at a Fairy Fountain. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Elfgrp/z_en_elfgrp.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ELFGRP_H
#define MM3D_Z_EN_ELFGRP_H

#include "global.h"
#include "game/actors/En_Elforg/z_en_elforg.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ELFGRP_STATE_0 (1 << 0)
#define ELFGRP_STATE_1 (1 << 1)
#define ELFGRP_STATE_2 (1 << 2)
#define ELFGRP_STATE_3 (1 << 3)
#define ELFGRP_STATE_4 (1 << 4)

#define ENELFGRP_TYPE_MAGIC 0
#define ENELFGRP_TYPE_KINDNESS 4

#define SPAWNED_STRAY_FAIRY_TYPE_RETURNING 1

// MM3D's total (mm: 25), the count EnElfgrp_SetFountainFairiesCount treats as a full fountain.
#define STRAY_FAIRY_TOTAL 20
#define STRAY_FAIRY_SCATTERED_TOTAL 15

#define ENELFGRP_GET_TYPE(thisx) ((thisx)->params & 0xF)
#define ENELFGRP_GET_SWITCH_FLAG_PARAMS(thisx) (((thisx)->params & 0xFE00) >> 9)
#define ENELFGRP_GET_SWITCHFLAG_ROT(thisx) ((thisx)->home.rot.z)

struct EnElfgrp;

typedef void (*EnElfgrpActionFunc)(struct EnElfgrp*, PlayState*);

typedef struct EnElfgrp {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s16 timer;
    /* 0x1FA */ u8 talkedOnceFlag;
    /* 0x1FB */ u8 type;
    /* 0x1FC */ s8 unk_148; // set and not used
    /* 0x1FD */ char unk_1FD[0x1];
    /* 0x1FE */ u16 stateFlags;
    /* 0x200 */ EnElfgrpActionFunc actionFunc;
} EnElfgrp;

void EnElfgrp_DoNothing(EnElfgrp* self, PlayState* play);                                   // 0x58B968
void func_80A3A0AC(EnElfgrp* self, PlayState* play);                                        // 0x2CC500
void func_80A3A0F4(EnElfgrp* self, PlayState* play);                                        // 0x340124
void func_80A3A274(EnElfgrp* self, PlayState* play);                                        // 0x3B7850
void func_80A3A210(EnElfgrp* self, PlayState* play);                                        // 0x3E0694
s32 EnElfgrp_GetHeldFairiesCount(PlayState* play, s32 type);                                // 0x3762A8
void EnElfgrp_SpawnStrayFairies(EnElfgrp* self, PlayState* play, s32 count, s32 fairyType); // 0x2A2FFC
void func_80A3A4AC(EnElfgrp* self, PlayState* play);                                        // 0x33212C
void func_80A3A484(EnElfgrp* self, PlayState* play);                                        // 0x373B8C

#ifdef __cplusplus
}
#endif

#endif
