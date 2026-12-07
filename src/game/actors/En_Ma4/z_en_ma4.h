// Romani at the ranch on day one, who teaches Epona's Song. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Ma4/z_en_ma4.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_MA4_H
#define MM3D_Z_EN_MA4_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnMa4;

typedef void (*EnMa4ActionFunc)(struct EnMa4*, PlayState*);

typedef struct EnMa4 {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x284];
    /* 0x47C */ EnMa4ActionFunc actionFunc;
    /* 0x480 */ char unk_480[0xABA];
    /* 0xF3A */ s16 type;
    /* 0xF3C */ char unk_F3C[0xA];
    /* 0xF46 */ u16 textId;
} EnMa4;

#define MA4_TYPE_ALIENS_WON 2

#define ENMA4_ANIM_1 1
#define ENMA4_ANIM_15 15

void EnMa4_ChangeAnim(EnMa4* self, s32 animIndex);        // 0x2A2E50
void EnMa4_DialogueHandler(EnMa4* self, PlayState* play); // 0x2E32B8

#ifdef __cplusplus
}
#endif

#endif
