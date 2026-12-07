// The Deku Baba. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1, src/overlays/actors/ovl_En_Dekubaba/z_en_dekubaba.h,
// as far as it is used.
#ifndef MM3D_Z_EN_DEKUBABA_H
#define MM3D_Z_EN_DEKUBABA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct EnDekubaba {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x156];
    /* 0x3D6 */ s16 timer;
    /* 0x3D8 */ s16 targetSwayAngle;
    /* 0x3DA */ s16 stemSectionAngle[3];
    /* 0x3E0 */ f32 size;
} EnDekubaba;

void EnDekubaba_Retract(EnDekubaba* self, PlayState* play); // 0x33AFC8
void EnDekubaba_SetupWait(EnDekubaba* self);                // 0x30BFA0

#ifdef __cplusplus
}
#endif

#endif
