// The Stalchild that gives hints. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hint_Skb/z_en_hint_skb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HINT_SKB_H
#define MM3D_Z_EN_HINT_SKB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnHintSkb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xDE4];
    /* 0xFDC */ u8 unk_FDC; // mm's unk_3E8
} EnHintSkb;

#ifdef __cplusplus
}
#endif

#endif
