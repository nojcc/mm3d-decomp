// The fence Epona jumps. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_Bg_Umajump/z_bg_umajump.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_BG_UMAJUMP_H
#define MM3D_Z_BG_UMAJUMP_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct BgUmajump;

typedef void (*BgUmajumpActionFunc)(struct BgUmajump*, PlayState*);

typedef enum BgUmaJumpType {
    /* 1 */ BG_UMAJUMP_TYPE_1 = 1,
    /* 2 */ BG_UMAJUMP_TYPE_2,
    /* 3 */ BG_UMAJUMP_TYPE_3,
    /* 4 */ BG_UMAJUMP_TYPE_4,
    /* 5 */ BG_UMAJUMP_TYPE_5,
    /* 6 */ BG_UMAJUMP_TYPE_6
} BgUmaJumpType;

typedef struct BgUmajump {
    /* 0x000 */ DynaPolyActor dyna;
    /* 0x20C */ BgUmajumpActionFunc actionFunc;
    /* 0x210 */ union { // mm's also holds pathIndex
        s32 objectSlot;
        s32 rotationTimer;
    };
    /* 0x214 */ s32 hasSoundPlayed;
    /* 0x218 */ Actor* horse;
    /* 0x21C */ void* model; // MM3D's: func_003B9C2C's
} BgUmajump;                 // size = 0x220

void BgUmajump_PlayCutscene(BgUmajump* self, PlayState* play); // 0x370A98
void func_80919F30(BgUmajump* self, PlayState* play);          // 0x389D68
void BgUmajump_Update(Actor* thisx, PlayState* play);          // 0x4C8470
void func_8091A5A0(Actor* thisx, PlayState* play);             // 0x44E1D8
void BgUmajump_Draw(Actor* thisx, PlayState* play);            // 0x44E19C

#ifdef __cplusplus
}
#endif

#endif
