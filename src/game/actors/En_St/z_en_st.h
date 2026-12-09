// The Skulltula. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_St/z_en_st.h, as far as
// the functions in this directory read it.
#ifndef MM3D_Z_EN_ST_H
#define MM3D_Z_EN_ST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENST_BODYPART_MAX 12

typedef struct EnSt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x50E];
    /* 0x706 */ u8 drawDmgEffType;
    /* 0x707 */ char unk_707[0x17D];
    /* 0x884 */ f32 drawDmgEffFrozenSteamScales[ENST_BODYPART_MAX];
    /* 0x8B4 */ char unk_8B4[0xE];
    /* 0x8C2 */ s16 unk_31A; // mm's names, after their offsets there
    /* 0x8C4 */ s16 unk_31C[ENST_BODYPART_MAX];
    /* 0x8DC */ s16 unk_334[ENST_BODYPART_MAX];
    /* 0x8F4 */ char unk_8F4[0xC];
    /* 0x900 */ Vec3f bodyPartsPos[ENST_BODYPART_MAX];
} EnSt;

s32 func_808A576C(EnSt* self); // 0x2F4AA0

#ifdef __cplusplus
}
#endif

#endif
