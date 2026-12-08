// Kamaro, the dancing ghost. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Yb/z_en_yb.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_YB_H
#define MM3D_Z_EN_YB_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnYb;

typedef void (*EnYbActionFunc)(struct EnYb*, PlayState*);

typedef struct EnYb {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0x4];
    /* 0x1FC */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x7AC];
    /* 0xA30 */ Vec3f shadowPos;
    /* 0xA3C */ char unk_A3C[0x2];
    /* 0xA3E */ s16 animIndex;
    /* 0xA40 */ s16 alpha;
    /* 0xA42 */ char unk_A42[0xA];
    /* 0xA4C */ EnYbActionFunc actionFunc;
} EnYb;

void EnYb_SetupLeaving(EnYb* self, PlayState* play); // 0x523114
void EnYb_Talk(EnYb* self, PlayState* play);         // 0x584A50
void EnYb_ReceiveMask(EnYb* self, PlayState* play);  // 0x57BCA4
void EnYb_Idle(EnYb* self, PlayState* play);         // 0x587940
void EnYb_Disappear(EnYb* self, PlayState* play);    // 0x283A70

#define BOMBERS_NOTEBOOK_EVENT_MET_KAMARO 15
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK 62 // MM3D's number

#ifdef __cplusplus
}
#endif

#endif
