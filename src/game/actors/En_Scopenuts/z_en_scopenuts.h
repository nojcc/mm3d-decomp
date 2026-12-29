// The Business Scrub who flies off with the Heart Piece. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Scopenuts/z_en_scopenuts.h; its fields at MM3D's offsets, 0xAB0 past mm's.
#ifndef MM3D_Z_EN_SCOPENUTS_H
#define MM3D_Z_EN_SCOPENUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnScopenuts;

typedef void (*EnScopenutsActionFunc)(struct EnScopenuts*, PlayState*);

typedef struct EnScopenuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0xAF8];
    /* 0xD7C */ EnScopenutsActionFunc actionFunc;
    /* 0xD80 */ char unk_D80[0x58];
    /* 0xDD8 */ u16 unk_328;
    /* 0xDDA */ char unk_DDA[0x2];
    /* 0xDDC */ f32 unk_32C;
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ s32 unk_334; // mm's names, after their offsets there
    /* 0xDE8 */ s16 csId;
    /* 0xDEA */ char unk_DEA[0x2];
    /* 0xDEC */ u16 unk_33C;
    /* 0xDEE */ s16 unk_33E;
    /* 0xDF0 */ s16 unk_340;
    /* 0xDF2 */ char unk_DF2[0x6];
    /* 0xDF8 */ s32 animIndex;
    /* 0xDFC */ s16 unk_34C;
    /* 0xDFE */ char unk_DFE[0x2];
    /* 0xE00 */ f32 unk_350;
    /* 0xE04 */ char unk_E04[0x4];
    /* 0xE08 */ s16 unk_358;
    /* 0xE0A */ s16 unk_35A;
    /* 0xE0C */ char unk_E0C[0xC];
    /* 0xE18 */ f32 unk_368;
    /* 0xE1C */ s16 unk_36C;
    /* 0xE1E */ s16 unk_36E;
    /* 0xE20 */ s16 unk_370;
    /* 0xE22 */ s16 unk_372;
} EnScopenuts;

void func_80BCBFFC(EnScopenuts* self, PlayState* play);                // 0x32F6F8
void func_80BCC288(EnScopenuts* self, PlayState* play);                // 0x3705EC
void func_80BCB1C8(EnScopenuts* self, PlayState* play);                // 0x2EBC74
void func_80BCBA00(EnScopenuts* self, PlayState* play);                // 0x32F42C
void func_80BCB90C(EnScopenuts* self, PlayState* play);                // 0x3DCCDC
void func_80BCB980(EnScopenuts* self, PlayState* play);                // 0x40C9A8
void func_80BCBD28(EnScopenuts* self, PlayState* play);                // 0x2EBDFC
void func_80BCB6D0(EnScopenuts* self, PlayState* play);                // 0x3DCD60
void func_80BCB078(EnScopenuts* self, PlayState* play);                // 0x2BA520
void EnScopenuts_Draw(Actor* thisx, PlayState* play);                  // 0x4A4C64
void FUN_004b0d3c(void* arg0, s32 limbIndex, MtxF* mtx, Actor* thisx); // 0x4B0D3C, EnScopenuts_Draw's limb callback
void func_80BCB52C(EnScopenuts* self, PlayState* play);                // 0x40CA14
void func_80BCB230(EnScopenuts* self, PlayState* play);                // 0x2EC148

#ifdef __cplusplus
}
#endif

#endif
