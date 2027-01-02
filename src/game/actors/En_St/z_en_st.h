// The Skulltula. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_St/z_en_st.h, as far as
// the functions in this directory read it.
#ifndef MM3D_Z_EN_ST_H
#define MM3D_Z_EN_ST_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define ENST_BODYPART_MAX 12

struct EnSt;

typedef void (*EnStActionFunc)(struct EnSt*, PlayState*);

typedef struct EnSt {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x47C];
    /* 0x700 */ EnStActionFunc actionFunc;
    /* 0x704 */ u16 unk_18C; // mm's name
    /* 0x706 */ u8 drawDmgEffType;
    /* 0x707 */ char unk_707[0x161];
    /* 0x868 */ s8 objectSlot;
    /* 0x869 */ char unk_869[0x1B];
    /* 0x884 */ f32 drawDmgEffFrozenSteamScales[ENST_BODYPART_MAX];
    /* 0x8B4 */ char unk_8B4[0x2];
    /* 0x8B6 */ s16 unk_30E; // mm's name
    /* 0x8B8 */ s16 unk_310; // mm's name
    /* 0x8BA */ char unk_8BA[0x6];
    /* 0x8C0 */ s16 unk_318; // mm's name, after its offset there
    /* 0x8C2 */ s16 unk_31A; // mm's names, after their offsets there
    /* 0x8C4 */ s16 unk_31C[ENST_BODYPART_MAX];
    /* 0x8DC */ s16 unk_334[ENST_BODYPART_MAX];
    /* 0x8F4 */ char unk_8F4[0xC];
    /* 0x900 */ Vec3f bodyPartsPos[ENST_BODYPART_MAX];
} EnSt;

s32 func_808A576C(EnSt* self);                   // 0x2F4AA0
void func_808A5CCC(EnSt* self);                  // 0x260A88
void func_808A52A8(EnSt* self, PlayState* play); // 0x2659AC
void EnSt_Init(Actor* thisx, PlayState* play);   // 0x2E81FC
void func_808A6A78(EnSt* self, PlayState* play); // 0x51EBEC
void func_808A701C(EnSt* self, PlayState* play); // 0x51E3DC

extern Color_RGBA8 D_808A6E5C; // 0x0068426C: func_808A52A8's sPrimColor
extern Color_RGBA8 D_808A6E60; // 0x00684270: func_808A52A8's sEnvColor

#ifdef __cplusplus
}
#endif

#endif
