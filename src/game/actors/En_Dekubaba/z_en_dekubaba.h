// The Deku Baba. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.h,
// as far as it is used.
#ifndef MM3D_Z_EN_DEKUBABA_H
#define MM3D_Z_EN_DEKUBABA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnDekubaba;

typedef void (*EnDekubabaActionFunc)(struct EnDekubaba*, PlayState*);

#define DEKUBABA_HIT_STUN_NUT 2
#define DEKUBABA_HIT_STUN_ELECTRIC 3

typedef struct EnDekubaba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x150];
    /* 0x3D0 */ EnDekubabaActionFunc actionFunc;
    /* 0x3D4 */ u8 drawDmgEffType;
    /* 0x3D6 */ s16 timer;
    /* 0x3D8 */ s16 targetSwayAngle;
    /* 0x3DA */ s16 stemSectionAngle[3];
    /* 0x3E0 */ f32 size;
    /* 0x3E4 */ f32 drawDmgEffAlpha;
    /* 0x3E8 */ f32 drawDmgEffScale;
    /* 0x3EC */ char unk_3EC[0x38];
    /* 0x424 */ ColliderJntSph collider;
} EnDekubaba;

extern struct AnimationHeader* gDekuBabaPauseChompAnim; // 0x0067309C, a handle

void EnDekubaba_Retract(EnDekubaba* self, PlayState* play); // 0x33AFC8
void EnDekubaba_SetupWait(EnDekubaba* self);                // 0x30BFA0
void EnDekubaba_Hit(EnDekubaba* self, PlayState* play);     // 0x279940
void EnDekubaba_SetupHit(EnDekubaba* self, s32 hitType);    // 0x37B5F0
void EnDekubaba_Lunge(EnDekubaba* self, PlayState* play);   // 0x273D60
void EnDekubaba_UpdateHeadPosition(EnDekubaba* self);       // 0x46ABB0

#ifdef __cplusplus
}
#endif

#endif
