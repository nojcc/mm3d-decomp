// The Goron Elder. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Jg/z_en_jg.h, as far as
// it is used.
#ifndef MM3D_Z_EN_JG_H
#define MM3D_Z_EN_JG_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnJg;

typedef void (*EnJgActionFunc)(struct EnJg*, PlayState*);

#define EN_JG_IS_IN_GORON_SHRINE(thisx) ((thisx)->params & 0x1)

typedef struct EnJg {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xCB4];
    /* 0xEAC */ EnJgActionFunc actionFunc;
    /* 0xEB0 */ char unk_EB0[0x44];
    /* 0xEF4 */ s16 csId;
    /* 0xEF6 */ char unk_EF6[0x2];
    /* 0xEF8 */ u16 flags;
    /* 0xEFA */ u16 textId;
    /* 0xEFC */ s8 focusedShrineGoronParam;
} EnJg;

#define FLAG_SHRINE_GORON_ARMS_RAISED (1 << 0)

void EnJg_SetupGoronShrineCheer(EnJg* self);             // 0x334500
void EnJg_GoronShrineCheer(EnJg* self, PlayState* play); // 0x266820
s32 EnJg_GetNextTextId(EnJg* self);                      // 0x3B076C
void EnJg_GoronShrineIdle(EnJg* self, PlayState* play);  // 0x2669EC
void EnJg_GoronShrineTalk(EnJg* self, PlayState* play);  // 0x266950

#ifdef __cplusplus
}
#endif

#endif
