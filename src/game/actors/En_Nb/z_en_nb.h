// Anju's grandmother. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Nb/z_en_nb.h, as
// far as the functions in this directory read it.
#ifndef MM3D_Z_EN_NB_H
#define MM3D_Z_EN_NB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

// MM3D's values of mm's flags (func_80BC0800).
#define EN_NB_FLAG_20 0x20
#define EN_NB_FLAG_100 0x80
#define EN_NB_FLAG_400 0x200

// MM3D's offsets.
typedef struct EnNb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x998];
    /* 0xB90 */ Actor* unk_1E8;
    /* 0xB94 */ char unk_B94[0x2C];
    /* 0xBC0 */ u16 stateFlags;
    /* 0xBC2 */ char unk_BC2[0x16];
    /* 0xBD8 */ s16 headRotZ;
    /* 0xBDA */ s16 headRotY;
    /* 0xBDC */ s16 timePathTimeSpeed;
    /* 0xBDE */ s16 unk_282;
} EnNb;

void func_80BC0800(EnNb* self); // 0x2D3324

#ifdef __cplusplus
}
#endif

#endif
