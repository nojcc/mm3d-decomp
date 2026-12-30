// The class whose vtable address point is 0x63C258 (header at 0x63C250). No assert string names it.
// It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063C258_H
#define MM3D_CLASS_0063C258_H

#include "grezzo/class_0063c814.h"

struct Unk63C258 : Unk63C814 {
    Unk63C258();                      // 0x5F3C90
    virtual ~Unk63C258();             // [0] 0x5F3CA8, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F34B4
    virtual void vfunc_0C();          // [3] 0x5F3C8C
    virtual void vfunc_1C(void* arg); // [7] 0x5F38C0
    virtual void vfunc_20();          // [8] 0x5F37D4

    /* 0x170 */ s8 unk_170;
    /* 0x171 */ u8 unk_171; // set by vfunc_1C; FUN_005f3808 stores what it is given
    /* 0x174 */ UiWidget* texts[2];
    /* 0x17C */ UiWidget* placeNamePane;
    /* 0x180 */ UiWidget* mulPlaceNamePane;
    /* 0x184 */ UiWidget* placeNameG;
    /* 0x188 */ UiWidget* placeNameBase;
    /* 0x18C */ UiWidget* warpSelect;
    /* 0x190 */ UiWidget* blackboard;
    /* 0x194 */ void* placeNameData; // the layout "place_name_data_pane" stands for
    /* 0x198 */ UiAnimPlayer* player;
    /* 0x19C */ UiAnimPlayer* inOutPlayer;
    /* 0x1A0 */ UiAnimPlayer* blackPlayer;
    /* 0x1A4 */ UiAnim* inAnim;
    /* 0x1A8 */ UiAnim* outAnim;
    /* 0x1AC */ UiAnim* detailMaskAnim;
    /* 0x1B0 */ UiAnim* wholeMaskAnim;
    /* 0x1B4 */ UiAnim* inBlackboardAnim;
    /* 0x1B8 */ UiAnim* outBlackboardAnim;
};

extern "C" {
f32 FUN_001c6674(Unk63C258* self);               // 0x1C6674: its player's animation's last frame, or 0
f32 FUN_005f3bdc(Unk63C258* self);               // 0x5F3BDC: its player's frame
void FUN_005f37d8(Unk63C258* self);              // 0x5F37D8: plays inAnim on inOutPlayer
void FUN_005f37f0(Unk63C258* self);              // 0x5F37F0: plays outAnim on inOutPlayer
void FUN_005f3808(Unk63C258* self, s32 visible); // 0x5F3808: shows texts, or hides both
s32 FUN_005f3b8c(Unk63C258* self, s32 visible);  // 0x5F3B8C: shows or hides placeNameG and placeNameBase
void FUN_005f3be8(Unk63C258* self);              // 0x5F3BE8: plays inBlackboardAnim on blackPlayer
void FUN_005f3c1c(Unk63C258* self);              // 0x5F3C1C: plays outBlackboardAnim on blackPlayer
bool FUN_005f3c34(Unk63C258* self);              // 0x5F3C34: whether blackPlayer is playing inBlackboardAnim
}

#endif
