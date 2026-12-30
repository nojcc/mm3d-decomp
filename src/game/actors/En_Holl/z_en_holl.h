// A room-changing plane. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Holl/z_en_holl.h, as far as EnHoll_RoomTransitionIdle reads it.
#ifndef MM3D_Z_EN_HOLL_H
#define MM3D_Z_EN_HOLL_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHoll;

typedef void (*EnHollActionFunc)(struct EnHoll*, PlayState*);

typedef enum EnHollType {
    /* 0 */ EN_HOLL_TYPE_DEFAULT,
    /* 1 */ EN_HOLL_TYPE_VERTICAL,
    /* 2 */ EN_HOLL_TYPE_TRANSPARENT,
    /* 3 */ EN_HOLL_TYPE_VERTICAL_BG_COVER,
    /* 4 */ EN_HOLL_TYPE_SCENE_CHANGER
} EnHollType;

#define EN_HOLL_GET_TYPE(thisx) (((thisx)->params >> 7) & 7)
// mm's is `(u16)params >> 10`. The game shifts the halfword left 17 then right 27, which drops bit 15.
#define EN_HOLL_GET_ID(thisx) (((u32)(thisx)->params << 17) >> 27)

#define EN_HOLL_RADIUS 120.0f
#define EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL 200.0f
#define EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL 50.0f
#define EN_HOLL_SCALE_BG_COVER_ALPHA(dist)                   \
    ((EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL - (dist)) * \
     (255 / (EN_HOLL_ACTIVATION_PLANE_DISTANCE_VERTICAL - EN_HOLL_LOADING_PLANE_DISTANCE_VERTICAL)))

typedef enum EnHollPlayerSide {
    /* 0 */ EN_HOLL_ABOVE,
    /* 1 */ EN_HOLL_BELOW
} EnHollPlayerSide;

// Transparent halls (mm's; EnHoll_TransparentIdle).
#define EN_HOLL_BOTTOM_DEFAULT -50.0f
#define EN_HOLL_HALFWIDTH_TRANSPARENT 200.0f
#define EN_HOLL_TOP_DEFAULT 200.0f
#define EN_HOLL_TOP_PIRATE 280.0f
#define EN_HOLL_ACTIVATION_PLANE_DISTANCE 100.0f
#define EN_HOLL_LOADING_PLANE_DISTANCE 50.0f

typedef enum EnHollSides {
    /* 0 */ EN_HOLL_BEHIND,
    /* 1 */ EN_HOLL_BEFORE
} EnHollSides;

typedef struct EnHoll {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ s8 type;
    /* 0x1F9 */ u8 alpha;
    /* 0x1FA */ u8 playerSide;
    /* 0x1FB */ u8 bgCoverAlphaActive;
    /* 0x1FC */ EnHollActionFunc actionFunc;
    /* 0x200 */ void* model;
} EnHoll;

extern EnHollActionFunc sEnHollActionFuncs[]; // 0x678FF4, mm's sActionFuncs

void EnHoll_RoomTransitionIdle(EnHoll* self, PlayState* play);  // 0x384EE8
void EnHoll_VerticalBgCoverIdle(EnHoll* self, PlayState* play); // 0x415B0C
void EnHoll_VerticalIdle(EnHoll* self, PlayState* play);        // 0x4915FC
void EnHoll_TransparentIdle(EnHoll* self, PlayState* play);     // 0x3C0168

#ifdef __cplusplus
}
#endif

#endif
