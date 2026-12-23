/* armcc 5.04 b82 matched TU. */
/* FUN_005acd34 (0x5ACD34): hides its marks, and plays its leaving animation once. Written from the game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

struct Unk5ACD34Bits {
    /* 0x0 */ u32 on;
    /* 0x4 */ u32 off;
};

struct Unk5ACD34State {
    /* 0x00 */ char unk_00[0x48];
    /* 0x48 */ Unk5ACD34Bits bits; // as UiWidgetPlace's flags and activeFlags

    void Hide() {
        if (bits.on & UI_WIDGET_VISIBLE) {
            Unk5ACD34Bits next;

            next.on = (bits.on & ~UI_WIDGET_VISIBLE) | UI_WIDGET_VISIBLE_CHANGED;
            next.off = bits.off & ~UI_WIDGET_VISIBLE_CHANGED;
            bits = next;
        }
    }
};

struct Unk5ACD34Mark {
    /* 0x00 */ char unk_00[0x44];
    /* 0x44 */ Unk5ACD34State state;
};

class Unk5ACD34Layout {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual void vfunc_0C();
    virtual void vfunc_10();
    virtual void vfunc_14();
    virtual void vfunc_18();
    virtual void vfunc_1C();
    virtual void vfunc_20();
    virtual void vfunc_24();
    virtual void vfunc_28(s32 arg0, s32 arg1, s32 arg2);
};

struct Unk5ACD34 {
    /* 0x000 */ char unk_000[0x260];
    /* 0x260 */ Unk5ACD34Layout* layout;
    /* 0x264 */ char unk_264[0x14];
    /* 0x278 */ Unk5ACD34Mark* marks[6];
    /* 0x290 */ char unk_290[0xC0];
    /* 0x350 */ Unk5ACD34Mark* mark;
    /* 0x354 */ char unk_354[0x8];
    /* 0x35C */ UiAnimPlayer* player;
    /* 0x360 */ char unk_360[0x1];
    /* 0x361 */ u8 isShown;
};

extern "C" {

s32 FUN_005acd34(Unk5ACD34* self) {
    s32 i = 0;

    while (true) {
        if (!(i < 6)) {
            break;
        }
        self->marks[i]->state.Hide();
        i++;
    }
    UiWidget_SetVisible((UiWidgetPlace*)&self->mark->state, 0);
    self->layout->vfunc_28(2, -1, 1);
    self->layout->vfunc_28(3, -1, 1);
    self->layout->vfunc_28(5, -1, 1);
    if (self->isShown) {
        UiAnimPlayer_Play(self->player, UiLayout_FindAnim(self->layout, D_005B0638), 0, 0.0f);
        self->isShown = false;
    }
    return 0;
}
}
