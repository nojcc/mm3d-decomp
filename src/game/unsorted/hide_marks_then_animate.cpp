/* armcc 5.04 b82 NON_MATCHING. */
/* FUN_005acd34 (0x5ACD34): hides its marks, and plays its leaving animation once. Written from the game's code. */
#include "global.h"
#include "grezzo/ui_layouts.h"

struct Unk5ACD34Layout : Unk63C814 {
    virtual void vfunc_28(s32 arg0, s32 arg1, s32 arg2); // [10]
};

struct Unk5ACD34 {
    /* 0x000 */ char unk_000[0x260];
    /* 0x260 */ Unk5ACD34Layout* layout;
    /* 0x264 */ char unk_264[0x14];
    /* 0x278 */ UiLayout* marks[6];
    /* 0x290 */ char unk_290[0xC0];
    /* 0x350 */ UiLayout* mark;
    /* 0x354 */ char unk_354[0x8];
    /* 0x35C */ UiAnimPlayer* player;
    /* 0x360 */ char unk_360[0x1];
    /* 0x361 */ u8 isShown;
};

#ifdef NON_MATCHING
// 5 words off: the game stores a mark's flags and activeFlags with one strd (0x5ACD68), armcc with two stores.
extern "C" {

s32 FUN_005acd34(Unk5ACD34* self) {
    for (s32 i = 0; i < 6; i++) {
        UiWidget_Hide(&self->marks[i]->root.place);
    }
    UiWidget_SetVisible(&self->mark->root.place, 0);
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
#endif
