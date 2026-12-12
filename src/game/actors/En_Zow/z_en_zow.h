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
    /* 0x1F8 */ char unk_1F8[0xB6A];
    /* 0xD62 */ s16 unk_2CE; // mm's unk_2CE
    /* 0xD64 */ char unk_D64[0x348];
    /* 0x10AC */ EnZowActionFunc actionFunc;
} EnZow;

void func_80BDD79C(EnZow* self, PlayState* play); // 0x589B7C
void func_80BDD6BC(EnZow* self, PlayState* play); // 0x25A25C

#ifdef __cplusplus
}
#endif

#endif
