// Pamela's father. From zeldaret/mm (CC0-1.0), commit c632c7afa7c1,
// src/overlays/actors/ovl_En_Hgo/z_en_hgo.h, as far as the functions in this directory read it.
#ifndef MM3D_Z_EN_HGO_H
#define MM3D_Z_EN_HGO_H

#include "global.h"

#ifdef __cplusplus
extern "C" {
#endif

struct EnHgo;

typedef void (*EnHgoActionFunc)(struct EnHgo*, PlayState*);

// MM3D's offsets.
typedef struct EnHgo {
    /* 0x000 */ Actor actor;
    /* 0x1F8 */ char unk_1F8[0xE4];
    /* 0x2DC */ EnHgoActionFunc actionFunc;
    /* 0x2E0 */ char unk_2E0[0x954];
    /* 0xC34 */ s16 talkFlags;
    /* 0xC36 */ s16 isInCutscene;
    /* 0xC38 */ u16 textId;
    /* 0xC3A */ u16 cueId;
} EnHgo;

#define TALK_FLAG_NONE 0
#define TALK_FLAG_HAS_SPOKEN_WITH_HUMAN (1 << 0)
#define TALK_FLAG_HAS_SPOKEN_WITH_OTHER_MASK_FORM (1 << 1)
#define TALK_FLAG_HAS_SPOKEN_WITH_GIBDO_MASK (1 << 2)

void EnHgo_DefaultDialogueHandler(EnHgo* self, PlayState* play); // 0x2DF7E4
void EnHgo_Talk(EnHgo* self, PlayState* play);                   // 0x39B22C

#ifdef __cplusplus
}
#endif

#endif
