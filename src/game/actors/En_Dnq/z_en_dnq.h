// The Deku King in his palace. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Dnq/z_en_dnq.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_DNQ_H
#define MM3D_Z_EN_DNQ_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDnq;

typedef void (*EnDnqActionFunc)(struct EnDnq*, PlayState*);

typedef struct EnDnq {
    /* 0x000 */ Actor actor; // mm's picto.actor; PictoActor starts at the actor here
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x288 */ char unk_288[0xC98];
    /* 0xF20 */ EnDnqActionFunc actionFunc;
    /* 0xF24 */ ColliderCylinder collider;
    /* 0xF7C */ char unk_F7C[0x4];
    /* 0xF80 */ s32 msgScriptPos;
    /* 0xF84 */ char unk_F84[0xC];
    /* 0xF90 */ u16 unk_37C; // mm's name, after its offset there
    /* 0xF92 */ char unk_F92[0x2];
    /* 0xF94 */ MsgScript* msgScript;
    /* 0xF98 */ char unk_F98[0x2];
    /* 0xF9A */ s16 unk_386; // mm's name, after its offset there
} EnDnq;

void func_80A52DC8(EnDnq* self, PlayState* play); // 0x52C4C0
void FUN_0031ed60(Actor* thisx, PlayState* play); // 0x31ED60, mm's EnDnq_Destroy

#ifdef __cplusplus
}
#endif

#endif
