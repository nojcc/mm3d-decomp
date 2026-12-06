// Gabora, the Mountain Smithy. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Kgy/z_en_kgy.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_KGY_H
#define MM3D_Z_EN_KGY_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#include "game/actors/En_Kbt/z_en_kbt.h"

#define ENKGY_GET_1F(thisx) ((thisx)->params & 0x1F)

struct EnKgy;

typedef void (*EnKgyActionFunc)(struct EnKgy*, PlayState*);

typedef struct EnKgy {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x830];
    /* 0xAB0 */ EnKbt* zubora;
    /* 0xAB4 */ char unk_AB4[0x40];
    /* 0xAF4 */ s16 unk_2E4; // the N64 game's name, after its offset there
    /* 0xAF6 */ char unk_AF6[0x26];
    /* 0xB1C */ EnKgyActionFunc actionFunc;
} EnKgy;

void func_80B411DC(EnKgy* self, PlayState* play, s32 arg2); // 0x4AD87C
void func_80B41E18(EnKgy* self, PlayState* play);           // 0x2CB58C
void func_80B41C30(EnKgy* self, PlayState* play);           // 0x2CB410
void func_80B40EE8(EnKgy* self, PlayState* play);           // 0x29D360

#ifdef __cplusplus
}
#endif

#endif
