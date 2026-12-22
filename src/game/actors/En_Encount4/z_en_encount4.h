// The Stalchildren spawner beside the captain Keeta. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Encount4/z_en_encount4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_ENCOUNT4_H
#define MM3D_Z_EN_ENCOUNT4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WEEKEVENTREG_85_40 PACK_WEEKEVENTREG_FLAG(85, 0x40)

#define ENCOUNT4_GET_SWITCH_FLAG(thisx) ((thisx)->params & 0x7F)
#define ENCOUNT4_GET_F000(thisx) (((thisx)->params >> 0xC) & 0xF)
#define ENCOUNT4_SWITCH_FLAG_NONE 0x7F

#define ENSKB_PARAM_0 0 // mm's EnSkb params, from ovl_En_Skb/z_en_skb.h

// The captain Keeta (mm's ovl_En_Bsb), as far as func_809C42A8 reads it.
typedef struct EnBsb {
    /* 0x000 */ Actor actor;
} EnBsb;

struct EnEncount4;

typedef void (*EnEncount4ActionFunc)(struct EnEncount4*, PlayState*);

typedef struct EnEncount4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ EnEncount4ActionFunc actionFunc;
    /* 0x1FC */ s16 unk_148;
    /* 0x1FE */ s16 switchFlag;
    /* 0x200 */ s16 unk_14C;
    /* 0x202 */ s16 unk_14E;
    /* 0x204 */ s16 timer;
    /* 0x208 */ EnBsb* captainKeeta;
} EnEncount4;

void func_809C42A8(EnEncount4* self, PlayState* play);
void func_809C464C(EnEncount4* self, PlayState* play); // 0x2F9AB4
void func_809C4078(EnEncount4* self, PlayState* play); // 0x37A394
void func_809C4598(EnEncount4* self, PlayState* play); // 0x56F578

#ifdef __cplusplus
}
#endif

#endif
