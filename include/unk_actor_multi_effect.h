// ActorMultiEffect.cpp's pools of effects (FUN_005efd54, FUN_005efe88). No assert string names the classes and no
// zeldaret counterpart, so the names are placeholders.
#ifndef MM3D_UNK_ACTOR_MULTI_EFFECT_H
#define MM3D_UNK_ACTOR_MULTI_EFFECT_H

#include "global.h"
#include "unk_79cec0.h"

// An effect of a pool; FUN_0021acb4 or FUN_0021ae2c sets it up.
typedef struct Unk21ACB4 {
#ifdef __cplusplus
    Unk21ACB4()
        : unk_00(NULL), unk_04(NULL), unk_08(NULL), unk_0C(0), unk_1C(1.0f), unk_20(1.0f), unk_24(1), unk_26(1),
          unk_27(0), unk_28(1), unk_29(1), unk_2A(0), unk_2B(0) {
    }
#endif
    /* 0x00 */ void* unk_00;
    /* 0x04 */ class Unk79CEC0* unk_04;
    /* 0x08 */ struct Unk1F202C* unk_08;
    /* 0x0C */ s32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ f32 unk_20;
    /* 0x24 */ u16 unk_24;
    /* 0x26 */ u8 unk_26;
    /* 0x27 */ u8 unk_27; // set up
    /* 0x28 */ u8 unk_28;
    /* 0x29 */ u8 unk_29;
    /* 0x2A */ u8 unk_2A;
    /* 0x2B */ u8 unk_2B;
} Unk21ACB4; // size = 0x2C

typedef struct Unk5EFD54Node {
    /* 0x00 */ Unk21ACB4* effect;
    /* 0x04 */ u16 unk_04;
    /* 0x06 */ u16 unk_06;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ struct Unk5EFD54Node* prev;
    /* 0x10 */ struct Unk5EFD54Node* next;
} Unk5EFD54Node; // size = 0x14

typedef struct Unk5EFD54 {
#ifdef __cplusplus
    // The first free node, unlinked, or NULL.
    Unk5EFD54Node* PopFree() {
        Unk5EFD54Node* node = free.next;

        if (node == &free) {
            return NULL;
        }
        node->next->prev = node->prev;
        node->prev->next = node->next;
        return node;
    }
    void PushUsed(Unk5EFD54Node* node) {
        node->next = &used;
        node->prev = used.prev;
        used.prev->next = node;
        used.prev = node;
    }
#endif
    /* 0x00 */ char unk_00[0x4];
    /* 0x04 */ Unk5EFD54Node used;
    /* 0x18 */ Unk5EFD54Node free;
} Unk5EFD54; // size = 0x2C (at least)

extern "C" {
bool FUN_0021acb4(Unk21ACB4* self, struct PlayState* play, s32 arg2, s16 objectId, s32 textureIndex,
                  const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, void* arg7); // 0x21ACB4
bool FUN_0021ae2c(Unk21ACB4* self, struct PlayState* play, s32 arg2, s32 objectId, s32 textureIndex,
                  const Unk79CEC0Desc* desc, Unk1F1EBCDesc* samplerDesc, void* arg7); // 0x21AE2C
}

#endif
