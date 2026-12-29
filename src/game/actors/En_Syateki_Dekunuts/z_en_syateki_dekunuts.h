// The Deku Scrubs of the swamp shooting gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Dekunuts/z_en_syateki_dekunuts.h, as far as the functions in this directory read
// it.
#ifndef MM3D_Z_EN_SYATEKI_DEKUNUTS_H
#define MM3D_Z_EN_SYATEKI_DEKUNUTS_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SG_DEKU_GET_TYPE(thisx) ((thisx)->params & 0xF)

typedef enum {
    /* 0 */ SG_DEKU_TYPE_NORMAL, // Worth 30 points
    /* 1 */ SG_DEKU_TYPE_BONUS   // Worth 100 points
} ShootingGalleryDekuScrubType;

typedef enum {
    /* 0 */ SG_DEKU_HEADDRESS_TYPE_NORMAL,
    /* 1 */ SG_DEKU_HEADDRESS_TYPE_FLIPPED_UP
} ShootingGalleryDekuScrubHeaddressType;

typedef enum ShootingGalleryDekuScrubAnimation {
    /* 0 */ SG_DEKU_ANIM_UP,
    /* 1 */ SG_DEKU_ANIM_BURROW,
    /* 2 */ SG_DEKU_ANIM_IDLE, // unused
    /* 3 */ SG_DEKU_ANIM_LOOK_AROUND,
    /* 4 */ SG_DEKU_ANIM_DAMAGE,
    /* 5 */ SG_DEKU_ANIM_DIE,
    /* 6 */ SG_DEKU_ANIM_UNBURROW, // unused
    /* 7 */ SG_DEKU_ANIM_MAX
} ShootingGalleryDekuScrubAnimation;

struct EnSyatekiDekunuts;

typedef void (*EnSyatekiDekunutsActionFunc)(struct EnSyatekiDekunuts*, PlayState*);

typedef struct EnSyatekiDekunuts {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x284 */ char unk_284[0x450];
    /* 0x6D4 */ EnSyatekiDekunutsActionFunc actionFunc;
    /* 0x6D8 */ char unk_6D8[0x58];
    /* 0x730 */ s16 timer;
    /* 0x732 */ s16 waitTimer;
    /* 0x734 */ s16 unk_1DC; // mm's: initialized, but never used
    /* 0x736 */ char unk_736[0x4];
    /* 0x73A */ s16 isAlive;
    /* 0x73C */ Vec3s* flowerPos;
    /* 0x740 */ s16 index;
    /* 0x742 */ s16 flowerCount;
    /* 0x744 */ s16 shouldDrawFlowers;
    /* 0x746 */ s16 timeToBurrow;
    /* 0x748 */ s16 headdressType;
    /* 0x74A */ s16 headdressRotZ;
} EnSyatekiDekunuts;

extern AnimationInfo sEnSyatekiDekunutsAnimationInfo[]; // 0x00684460, mm's sAnimationInfo

void EnSyatekiDekunuts_SetupWaitForSignal(EnSyatekiDekunuts* self);             // 0x4B118C
void EnSyatekiDekunuts_WaitForSignal(EnSyatekiDekunuts* self, PlayState* play); // 0x3EE838
extern struct AnimationHeader* D_006843F8;                                      // mm's gDekuScrubUpAnim, held by handle
void EnSyatekiDekunuts_SetupWaitToEmerge(EnSyatekiDekunuts* self);              // 0x4E0818
void EnSyatekiDekunuts_WaitToEmerge(EnSyatekiDekunuts* self, PlayState* play);  // 0x472410
void EnSyatekiDekunuts_Emerge(EnSyatekiDekunuts* self, PlayState* play);        // 0x472378
void EnSyatekiDekunuts_LookAround(EnSyatekiDekunuts* self, PlayState* play);    // 0x4D4180
void EnSyatekiDekunuts_BonusLookAround(EnSyatekiDekunuts* self, PlayState* play); // 0x4EF85C
void EnSyatekiDekunuts_Burrow(EnSyatekiDekunuts* self, PlayState* play);          // 0x472300
void EnSyatekiDekunuts_GameEnd(EnSyatekiDekunuts* self, PlayState* play);         // 0x3C2D28

static inline void EnSyatekiDekunuts_SetupBurrow(EnSyatekiDekunuts* self) {
    Actor_ChangeAnimationByInfo2(&self->skelAnime, sEnSyatekiDekunutsAnimationInfo, SG_DEKU_ANIM_BURROW);
    self->actionFunc = EnSyatekiDekunuts_Burrow;
}

#ifdef __cplusplus
}
#endif

#endif
