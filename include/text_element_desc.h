// What FUN_005fdab8 (TextSprite.cpp) makes a text element from. Nothing names it.
#ifndef MM3D_TEXT_ELEMENT_DESC_H
#define MM3D_TEXT_ELEMENT_DESC_H

#include "global.h"
#include "z3Dlayout.h"

typedef struct TextElementDesc {
    /* 0x00 */ Vec3f offset;
    /* 0x0C */ Vec2f box;
    /* 0x14 */ s32 messageId;
    /* 0x18 */ Vec2f shadow;
    /* 0x20 */ u16 alignment : 2;
    u16 unk_20_2 : 2;
    u16 vertical : 3;
    u16 unk_20_7 : 1;
    u16 color : 4;
    /* 0x22 */ u16 glyphRoom;
    /* 0x24 */ s8 spacing;
    /* 0x25 */ s8 unk_25;
    /* 0x26 */ s8 unk_26;
    /* 0x27 */ s8 unk_27;
    /* 0x28 */ void* heap;
    /* 0x2C */ struct Unk199900* texture;
    /* 0x30 */ struct Unk199900* texture2;
    /* 0x34 */ s8 unk_34;
} TextElementDesc;

extern "C" {
void FUN_00196a58(struct Unk196A58* self);                       // 0x196A58
void FUN_005fed60(TextElement* self);                            // 0x5FED60
void FUN_005fe7cc(TextElement* self, const Color_RGBAf* colors); // 0x5FE7CC
extern const Color_RGBAf D_0061EFE8;
extern const Color_RGBAf D_0061EFF8;
}

#endif
