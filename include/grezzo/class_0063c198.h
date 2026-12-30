// The class whose vtable address point is 0x63C198 (header at 0x63C190). No assert string names it.
// It derives from the class at 0x63C814. The top screen's layout, Joker.Main.Play.Hud (PlayHud in z3Dlayout.h).
#ifndef MM3D_CLASS_0063C198_H
#define MM3D_CLASS_0063C198_H

#include "grezzo/class_0063c814.h"

struct Unk63C198 : Unk63C814 {
    Unk63C198();                      // 0x5F30B0
    virtual ~Unk63C198();             // [0] 0x5F3114, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_08(Vec3f v);   // [2] 0x5F2968
    virtual void vfunc_0C();          // [3] 0: --vfe removed it
    virtual void vfunc_1C(void* arg); // [7] 0x5F2D4C

    void SetupTimers();   // 0x5F2C28: the clock's and the countdown's animations
    void SetupMinigame(); // 0x5F2B48: the minigame's counter

    // Finds an animation and its player, by name, and starts it.
    void Start(UiAnimPlayer** player, const char* animName, const char* playerName) {
        UiAnim* anim = UiLayout_FindAnim(this, animName);

        *player = UiLayout_FindPlayer(this, playerName);
        UiAnimPlayer_Play(*player, anim, 0, 0.0f);
        FUN_0019294c(*player);
    }

    /* 0x170 */ UiWidget* widgets[6]; // from the chat alert to the B button, as PlayHud names them
    /* 0x188 */ UiAnim* chatAnims[3]; // appear, idle, vanish
    /* 0x194 */ UiAnimPlayer* chatPlayer;
    /* 0x198 */ UiAnimPlayer* buttonsPlayer;
    /* 0x19C */ u8 unk_19C;
    /* 0x19D */ u8 unk_19D;
    /* 0x19E */ u8 unk_19E;
    /* 0x1A0 */ void* chatAlert; // the layouts of four of the widgets
    /* 0x1A4 */ void* eventTimer;
    /* 0x1A8 */ void* aActionIcon;
    /* 0x1AC */ void* bActionIcon;
    /* 0x1B0 */ UiLayout* countdownLayout; // these four are named as in PlayHud
    /* 0x1B4 */ u16 countdownArchiveId;    // 0xFFFF when not loaded
    /* 0x1B8 */ UiLayout* perfectLayout;
    /* 0x1BC */ u16 perfectArchiveId;
    /* 0x1BE */ char unk_1BE[0x6];
    /* 0x1C4 */ UiAnimPlayer* players[17];
    /* 0x208 */ UiWidget* lastTimerGroup;
    /* 0x20C */ UiWidget* gameTimerGroup;
    /* 0x210 */ void* unk_210; // "song_of_sakasa_anim", taken off its player
    /* 0x214 */ UiAnimPlayer* minigamePlayer;
    /* 0x218 */ void* minigameDigits[4];
    /* 0x228 */ UiWidget* minigameGroup;
    /* 0x22C */ u8 unk_22C;
    /* 0x22D */ u8 unk_22D;
    /* 0x230 */ f32 opacity;
}; // size = 0x234 (at least)

#endif
