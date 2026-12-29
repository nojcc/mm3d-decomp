// A part an enemy leaves behind. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Part/z_en_part.h, as far as EnPart_Destroy and func_80865390 read it. The fields after the
// actor are MM3D's.
#ifndef MM3D_Z_EN_PART_H
#define MM3D_Z_EN_PART_H

#include "global.h"

typedef enum EnPartParam {
    /* 0x0 */ ENPART_TYPE_0,
    /* 0x1 */ ENPART_TYPE_1,
    /* 0x4 */ ENPART_TYPE_4 = 4,
    /* 0xF */ ENPART_TYPE_15 = 15
} EnPartParam;

// One of the actor's pieces (0x38 bytes, FUN_003d3ce4's stride). MM3D's; the names are those of mm's fields (EnPart's
// and its Actor's) that the code puts to the same use.
typedef struct EnPartPiece {
    /* 0x00 */ char unk_00[0xE];
    /* 0x0E */ s16 rotY; // mm's actor.world.rot.y
    /* 0x10 */ char unk_10[0x2];
    /* 0x12 */ s16 params;
    /* 0x14 */ char unk_14[0x4];
    /* 0x18 */ f32 velocityY;
    /* 0x1C */ char unk_1C[0x4];
    /* 0x20 */ f32 gravity;
    /* 0x24 */ f32 speed;
    /* 0x28 */ f32 unk14C;
    /* 0x2C */ char unk_2C[0x8];
    /* 0x34 */ s16 actionFuncIndex;
    /* 0x36 */ s16 unk146;
} EnPartPiece; // size = 0x38

typedef struct EnPart {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnPartPiece* unk_1F8; // the pieces, freed with the actor
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ s32 unk_288;  // how many pieces (0x3D3CFC)
    /* 0x28C */ s32* unk_28C; // only a word store through it is seen
    /* 0x290 */ u8 unk_290;   // an actor category, as FUN_0023a764 takes it
} EnPart;

#endif
