// An Octorok of the Town Shooting Gallery. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Syateki_Okuta/z_en_syateki_okuta.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_SYATEKI_OKUTA_H
#define MM3D_Z_EN_SYATEKI_OKUTA_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnSyatekiOkuta;

typedef void (*EnSyatekiOkutaActionFunc)(struct EnSyatekiOkuta*, PlayState*);

typedef struct EnSyatekiOkuta {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ SkelAnime skelAnime;
    /* 0x280 */ char unk_280[0x4];
    /* 0x284 */ EnSyatekiOkutaActionFunc actionFunc;
} EnSyatekiOkuta;

#define SG_OCTO_ANIM_APPEAR ((struct AnimationHeader*)5) // mm's gOctorokAppearAnim, an index

typedef enum ShootingGalleryOctorokType {
    /* 0 */ SG_OCTO_TYPE_NONE,
    /* 1 */ SG_OCTO_TYPE_RED,
    /* 2 */ SG_OCTO_TYPE_BLUE,
    /* 3 */ SG_OCTO_TYPE_MAX
} ShootingGalleryOctorokType;

typedef enum ShootingGalleryOctorokRow {
    /* 0 */ SG_OCTO_ROW_BACK,
    /* 1 */ SG_OCTO_ROW_CENTER,
    /* 2 */ SG_OCTO_ROW_FRONT,
    /* 3 */ SG_OCTO_ROW_MAX
} ShootingGalleryOctorokRow;

typedef enum ShootingGalleryOctorokColumn {
    /* 0 */ SG_OCTO_COL_LEFT,
    /* 1 */ SG_OCTO_COL_CENTER,
    /* 2 */ SG_OCTO_COL_RIGHT,
    /* 3 */ SG_OCTO_COL_MAX
} ShootingGalleryOctorokColumn;

#define SG_OCTO_GET_INDEX(thisx) ((thisx)->params & 0xF)
#define SG_OCTO_INDEX_FOR_POS(row, column) (((row) * SG_OCTO_COL_MAX) + (column))
#define SG_OCTO_INDEX_DIRECTLY_IN_FRONT(index) ((index) + SG_OCTO_COL_MAX)
#define SG_OCTO_GET_TYPE(octorokFlags, index) (((octorokFlags) >> ((index) * 2)) & SG_OCTO_TYPE_MAX)

// Indices into sEnSyatekiOkutaAnimationInfo.
typedef enum ShootingGalleryOctorokAnimation {
    /* 0 */ SG_OCTO_ANIMINFO_SHOOT,
    /* 1 */ SG_OCTO_ANIMINFO_DIE,
    /* 2 */ SG_OCTO_ANIMINFO_HIDE,
    /* 3 */ SG_OCTO_ANIMINFO_FLOAT,
    /* 4 */ SG_OCTO_ANIMINFO_APPEAR,
    /* 5 */ SG_OCTO_ANIMINFO_HIT
} ShootingGalleryOctorokAnimation;

extern AnimationInfo sEnSyatekiOkutaAnimationInfo[]; // 0x006848C0, mm's sAnimationInfo

void EnSyatekiOkuta_DoNothing(EnSyatekiOkuta* self, PlayState* play); // 0x3EEDB0
void EnSyatekiOkuta_Hide(EnSyatekiOkuta* self, PlayState* play);      // 0x3EECDC
void EnSyatekiOkuta_Float(EnSyatekiOkuta* self, PlayState* play);     // 0x419FA0
void EnSyatekiOkuta_Appear(EnSyatekiOkuta* self, PlayState* play);    // 0x472470

#ifdef __cplusplus
}
#endif

#endif
