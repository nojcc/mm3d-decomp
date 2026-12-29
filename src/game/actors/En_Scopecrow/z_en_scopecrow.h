// The crow the telescope looks at. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Scopecrow/z_en_scopecrow.h, as far as func_80BCD590 reads it.
#ifndef MM3D_Z_EN_SCOPECROW_H
#define MM3D_Z_EN_SCOPECROW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnScopecrow;

typedef void (*EnScopecrowActionFunc)(struct EnScopecrow*, PlayState*);

typedef struct EnScopecrow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x344];
    /* 0x5C8 */ EnScopecrowActionFunc actionFunc;
} EnScopecrow;

void EnScopecrow_Draw(Actor* thisx, PlayState* play);   // 0x4A4BC8
void func_80BCD640(EnScopecrow* self, PlayState* play); // 0x2BA168
void func_80BCD590(EnScopecrow* self, PlayState* play); // 0x3DCBE0

#ifdef __cplusplus
}
#endif

#endif
