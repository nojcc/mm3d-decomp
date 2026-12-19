// The zora. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Zow/z_en_zow.h, as far
// as func_80BDD79C reads it.
#ifndef MM3D_Z_EN_ZOW_H
#define MM3D_Z_EN_ZOW_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnZow;

typedef void (*EnZowActionFunc)(struct EnZow*, PlayState*);

typedef struct EnZow {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xAD6];
    /* 0xD5E */ u16 unk_2CA;
    /* 0xD60 */ char unk_D60[0x2];
    /* 0xD62 */ s16 unk_2CE; // mm's unk_2CE
    /* 0xD64 */ char unk_2D0[0x348];
    /* 0x10AC */ EnZowActionFunc actionFunc;
} EnZow;

void func_80BDCDA8(EnZow* self, void* ptr);       // 0x3467C4
void func_80BDD350(EnZow* self, PlayState* play); // 0x577CF8
void func_80BDD79C(EnZow* self, PlayState* play); // 0x589B7C
void func_80BDD6BC(EnZow* self, PlayState* play); // 0x25A25C

#ifdef __cplusplus
}
#endif

#endif
