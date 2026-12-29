// The class whose vtable address point is 0x63D0F4 (header at 0x63D0EC): the message window, Joker.Main.MessageWindow.
// z3Dmessage.h's MessageWindow is the same object, by the state mm keeps in msgCtx; this one has its layout's parts. No
// assert string names it. It derives from the class at 0x63C814.
#ifndef MM3D_CLASS_0063D0F4_H
#define MM3D_CLASS_0063D0F4_H

#include "grezzo/class_0063c814.h"
#include "z3Dmessage.h"
#include "grezzo/class_0063d570.h"
#include "z3Dlayout.h"

// What its text printer asks it (vtable address point 0x63D14C, at +0x170).
struct Unk63D0F4Listener {
    virtual bool vfunc_00();
    virtual void Listener_vfunc_04();
    virtual bool Listener_vfunc_08(); // MessagePrinter_Update prints the rest at once
    virtual bool Listener_vfunc_0C(); // it goes on from the wait at the end
    virtual bool Listener_vfunc_10();
};

struct Unk63D0F4 : Unk63C814, Unk63D0F4Listener {
    virtual ~Unk63D0F4();                                                     // [0] 0x607574, [1] 0
    virtual void vfunc_08(Vec3f v);                                           // [2] 0x60409C
    virtual void vfunc_0C();                                                  // [3] 0x607250
    virtual void vfunc_10(void* a, void* b, void* c, float speed, s32 extra); // [4] 0x606BEC
    virtual void vfunc_1C(void* arg);                                         // [7] 0x606620
    virtual void vfunc_24(void* arg);                                         // [9] 0x606AA0

    // Whether a waiting message goes on: the player pressed for it.
    virtual bool vfunc_00(); // [0] of the second vtable: 0x615018

    s32 SetText(s32 textId, s32 box); // 0x1D0FC4

    /* 0x174 */ char unk_174[0x174];
    /* 0x2E8 */ struct UiLayout* noteLayouts[8];
    /* 0x308 */ void* plate;
    /* 0x30C */ char unk_30C[0x4];
    /* 0x310 */ void* waitIcon;
    /* 0x314 */ void* itemIcon;
    /* 0x318 */ void* branchArrow;
    /* 0x31C */ void* digits[5];
    /* 0x330 */ void* digitsBase;
    /* 0x334 */ char unk_334[0x4];
    /* 0x338 */ void* notes;
    /* 0x33C */ void* noteWidgets[8];
    /* 0x35C */ struct UiLayout* text;
    /* 0x360 */ struct UiLayout* mainPlate;
    /* 0x364 */ TextElement* element; // the text shown
    /* 0x368 */ MessagePrinter printer;
    /* 0x3C4 */ Unk63D570 page; // the elements of the box shown
    /* 0x3DC */ s32 state;      // MessageWindow's msgLength
    /* 0x3E0 */ char unk_3E0[0x10];
    /* 0x3F0 */ s32 unk_3F0;
    /* 0x3F4 */ s32 textId;
    /* 0x3F8 */ char unk_3F8[0x18];
    /* 0x410 */ s32 unk_410;
    /* 0x414 */ u32 itemId; // the item whose icon the box shows, below 219
    /* 0x418 */ s32 unk_418;
    /* 0x41C */ char unk_41C[0x14];
    /* 0x430 */ s32 choiceIndex;
    /* 0x434 */ char unk_434[0x8];
    /* 0x43C */ s32 unk_43C;
    /* 0x440 */ char unk_440[0x4];
    /* 0x444 */ struct PlayState* play;
    /* 0x448 */ void* players[6]; // main, sub, the plate's switch, the ocarina, the plate's language, the plate's alpha
    // open, close, the map's name appearing and vanishing, the time's, waiting for a key, for a choice, the text
    // appearing and vanishing, failure, the number to enter, the language's plate
    /* 0x460 */ void* anims[13];
}; // size = 0x494 (at least)

extern "C" {
extern Color_RGBAf D_0061FA38;                      // white
extern Color_RGB8 D_0063DCA8[5];                    // the stray fairy icon's colour: in no temple, then by temple
void FUN_001d746c(ItemIcon* self, s32 item);        // 0x1D746C
void FUN_001d7540(Unk63D0F4* window, f32 step);     // 0x1D7540
void MessageWindow_StartPrinter(Unk63D0F4* window); // 0x1D1B6C
}

#endif
