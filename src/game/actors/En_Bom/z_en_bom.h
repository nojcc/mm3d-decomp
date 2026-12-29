// Bombs. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Bom/z_en_bom.h, as far as it is
// used.
#ifndef MM3D_Z_EN_BOM_H
#define MM3D_Z_EN_BOM_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BOMB_TYPE_BODY 0
#define BOMB_EXPLOSIVE_TYPE_BOMB 0

#define ENBOM_GET_1(thisx) ((thisx)->shape.rot.x & 1)
#define ENBOM_GET_80(thisx) ((thisx)->shape.rot.z & 0x80)
#define ENBOM_GET_FF00(thisx) (((thisx)->shape.rot.z & 0xFF00) >> 8)

struct EnBom;

typedef void (*EnBomActionFunc)(struct EnBom*, PlayState*);

// mm's PowderKegFuseSegment; MM3D's has a float at 0x18.
typedef struct PowderKegFuseSegment {
    /* 0x00 */ Vec3f pos;
    /* 0x0C */ Vec3f velocity;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 rotY;
    /* 0x1E */ s16 rotX;
} PowderKegFuseSegment; // size = 0x20

typedef struct EnBom {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ ColliderCylinder collider1;
    /* 0x250 */ ColliderJntSph collider2;
    /* 0x270 */ ColliderJntSphElement collider2Elements[1];
    /* 0x2C0 */ s16 timer;
    /* 0x2C2 */ s16 flashSpeedScale;
    /* 0x2C4 */ f32 unk_1F4;
    /* 0x2C8 */ u8 unk_1F8;
    /* 0x2C9 */ s8 isPowderKeg; // signed: EnBom_Init indexes enBomScales with ldrsb (0x31C728)
    /* 0x2CA */ s16 unk_1FA;
    /* 0x2CC */ u8 unk_1FC;
    /* 0x2D0 */ EnBomActionFunc actionFunc;
    /* 0x2D4 */ struct Model* model;
    /* 0x2D8 */ SkelAnime skelAnime;
    /* 0x364 */ SkelJoint jointTable[17];
    /* 0x6D8 */ SkelJoint morphTable[17];
    /* 0xA4C */ s32 unk_A4C;
    /* 0xA50 */ s32 unk_A50;
    /* 0xA54 */ u8 unk_A54; // 0 at 0x31C4A4, 1 at 0x392CF8; tested at 0x31C830 and 0x392888
    /* 0xA55 */ u8 unk_A55; // tested at 0x257820, cleared at 0x257834
    /* 0xA56 */ s8 unk_A56; // 1 at 0x31C550; tested at 0x31C560, 0x31C824, 0x2578B4 and 0x391C78. Could be a bool, not
                            // a u8: the game loads it again at 0x31C560, right after the store
    /* 0xA57 */ u8 unk_A57; // set at 0x3928CC, tested at 0x3928B8
    /* 0xA58 */ char unk_A58[0x4];
    /* 0xA5C */ s32 unk_A5C; // 6 at 0x257838
    /* 0xA60 */ s32 unk_A60;
} EnBom; // size = 0xA64

extern InitChainEntry D_006716F8[];              // sInitChain
extern f32 D_00671698[];                         // enBomScales
extern ColliderCylinderInit D_006716A0;          // sCylinderInit
extern ColliderJntSphInit D_006716D8;            // sJntSphInit1
extern ColliderJntSphInit D_006716E8;            // sJntSphInit2
extern PowderKegFuseSegment D_00799E18[16];      // sPowderKegFuseSegments
void FUN_002577e0(EnBom* self, PlayState* play); // 0x2577E0: the action while it is held
void FUN_00587ba4(EnBom* self, PlayState* play); // 0x587BA4: mm's EnBom_Move at this call

#ifdef __cplusplus
}
#endif

#endif
