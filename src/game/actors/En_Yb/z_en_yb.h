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
    /* 0x288 */ char unk_288[0x750];
    /* 0x9D8 */ ColliderCylinder collider;
    /* 0xA30 */ Vec3f shadowPos;
    /* 0xA3C */ char unk_A3C[0x2];
    /* 0xA3E */ s16 animIndex;
    /* 0xA40 */ s16 alpha;
    /* 0xA42 */ s16 csIdList[2];
    /* 0xA46 */ s16 csIdIndex;
    /* 0xA48 */ s16 teachingCutsceneTimer;
    /* 0xA4A */ char unk_A4A[0x2];
    /* 0xA4C */ EnYbActionFunc actionFunc;
    /* 0xA50 */ u8 unk_A50; // MM3D's: Tatl comments once the ocarina ends (EnYb_Update)
} EnYb;

void EnYb_SetupLeaving(EnYb* self, PlayState* play);    // 0x523114
void EnYb_Talk(EnYb* self, PlayState* play);            // 0x584A50
void EnYb_ReceiveMask(EnYb* self, PlayState* play);     // 0x57BCA4
void EnYb_Idle(EnYb* self, PlayState* play);            // 0x587940
void EnYb_Disappear(EnYb* self, PlayState* play);       // 0x283A70
void EnYb_WaitForMidnight(EnYb* self, PlayState* play); // 0x284E0C

#define BOMBERS_NOTEBOOK_EVENT_MET_KAMARO 15
#define BOMBERS_NOTEBOOK_EVENT_RECEIVED_KAMAROS_MASK 62 // MM3D's number

void EnYb_Update(EnYb* self, PlayState* play);              // 0x36B1E4
void EnYb_TeachingDance(EnYb* self, PlayState* play);       // 0x33FE90
void EnYb_TeachingDanceFinish(EnYb* self, PlayState* play); // 0x2852EC
void FUN_002e9648(Actor* thisx, PlayState* play);           // 0x2E9648, mm's EnYb_Destroy

static inline void EnYb_UpdateAnimation(EnYb* self, PlayState* play) {
    SkelAnime_Update(&self->skelAnime);
}

static inline void EnYb_EnableProximityMusic(EnYb* self) {
    Actor_PlaySeq_FlaggedKamaroDance(&self->actor);
}

#ifdef __cplusplus
}
#endif

#endif
