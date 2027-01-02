// Woodfall's scene objects: the temple, the water, the walls and so on. From zeldaret/mm (CC0-1.0), commit
// c632c7afa7c1, src/overlays/actors/ovl_Dm_Char01/z_dm_char01.h, as far as the functions that read it need.
#ifndef MM3D_Z_DM_CHAR01_H
#define MM3D_Z_DM_CHAR01_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct DmChar01;

typedef void (*DmChar01ActionFunc)(struct DmChar01*, PlayState*);

typedef struct DmChar01 {
    /* 0x0000 */ DynaPolyActor dyna;
    /* 0x020C */ char unk_20C[0x1D68];
    /* 0x1F74 */ DmChar01ActionFunc actionFunc;
    /* 0x1F78 */ char unk_1F78[0xE8];
    /* 0x2060 */ f32 unk_2060; // mm's unk_348
    /* 0x2064 */ u8 unk_2064;  // mm's unk_34C
} DmChar01;

void func_80AA90AC(DmChar01* self, PlayState* play); // 0x2CB3E8
void FUN_00288528(DmChar01* self, PlayState* play);  // 0x288528, mm's func_80AA8F2C
void FUN_002ad104(DmChar01* self, PlayState* play);  // 0x2AD104, mm's func_80AA90F4

#ifdef __cplusplus
}
#endif

#endif
