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
    /* 0x1F8 */ char unk_1F8[0xB84];
    /* 0xD7C */ EnScopenutsActionFunc actionFunc;
    /* 0xD80 */ char unk_D80[0x60];
    /* 0xDE0 */ Path* path;
    /* 0xDE4 */ s32 unk_334; // mm's names, after their offsets there
    /* 0xDE8 */ s16 csId;
    /* 0xDEA */ char unk_DEA[0x4];
    /* 0xDEE */ s16 unk_33E;
    /* 0xDF0 */ s16 unk_340;
    /* 0xDF2 */ char unk_DF2[0xA];
    /* 0xDFC */ s16 unk_34C;
    /* 0xDFE */ char unk_DFE[0x1E];
    /* 0xE1C */ s16 unk_36C;
    /* 0xE1E */ s16 unk_36E;
} EnScopenuts;

void func_80BCBFFC(EnScopenuts* self, PlayState* play); // 0x32F6F8
void func_80BCC288(EnScopenuts* self, PlayState* play); // 0x3705EC
void func_80BCB1C8(EnScopenuts* self, PlayState* play); // 0x2EBC74

#ifdef __cplusplus
}
#endif

#endif
