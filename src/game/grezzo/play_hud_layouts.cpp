/* armcc 5.04 b82 matched TU. */
/* Slot 7 of five layout classes: each finds its widgets, animations and players by name, and starts them. They share a
 * file because the game keeps their tables of names in one block (0x61F744 to 0x61F86C), and the code of the last class
 * reaches its tables from the block's start. armcc puts a class's tables in the
 * order the classes are declared, so the headers are in the game's order. No assert string names the file, so its name
 * is a placeholder. No zeldaret counterpart. */
#include "grezzo/class_0063c674.h"
#include "grezzo/class_0063c6a4.h"
#include "grezzo/class_0063c568.h"
#include "grezzo/class_0063c38c.h"
#include "grezzo/class_0063c198.h"
#include "grezzo/layout_names.h"
#include "grezzo/ui_layouts.h"

// The names are externs because the game keeps them in another order than the tables (include/grezzo/layout_names.h).

#ifdef NON_MATCHING
// 13 words off: the game copies the table with one register fewer saved, and makes room for it first.
void Unk63C674::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);

    const char* names[6] = { D_0064061C, D_0064060C, D_006405FC, D_006405EC, D_006405D4, D_006405BC };
    FUN_00611c90(this, names, digits, 6, 0);

    void* anim = UiLayout_FindAnim(this, "switch_digit_anim");
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_Play(player, anim, 0, 0.0f);
    FUN_0019294c(player);

    anim = UiLayout_FindAnim(this, "switch_color_anim");
    colorPlayer = UiLayout_FindPlayer(this, "switch_color_anim_player");
    UiAnimPlayer_Play(colorPlayer, anim, 0, 0.0f);
    FUN_0019294c(colorPlayer);
    FUN_0017e5d8(this);
}

// 3 words off: armcc loads the player into r2 and copies it to r0, where the game loads it into r0.
void Unk63C6A4::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);

    const char* names[3] = { D_00640B58, D_00640860, D_0064062C };
    FUN_00159864(this, names, widgets, 3);

    const char* playerNames[3] = { D_0063EA24, D_006408FC, D_00640928 };
    const char* animNames[4] = { D_00640664, D_00640650, D_00640B68, D_0064063C };
    FUN_005fd7c0(this, playerNames, players, 3);
    for (s32 i = 0; i <= 1; i++) {
        UiAnimPlayer_SetAnim(players[i], UiLayout_FindAnim(this, animNames[i]));
        ((UiAnimPlayer*)players[i])->speed = 0.0f;
    }
    ((UiAnimPlayer*)players[2])->speed = 1.0f;
    for (s32 i = 2; i <= 3; i++) {
        textAnims[i - 2] = UiLayout_FindAnim(this, animNames[i]);
    }
    unk_190 = 10;
    FUN_00191df4(&root.place, 0.0f);
    unk_190 = 10;
    unk_192 = 0;
}
#endif

void Unk63C568::vfunc_1C(void* arg) {
    const char* names[] = { D_006406C4, D_00640770, D_006406E4, D_00640764 };
    for (s32 i = 0; i < 4; i++) {
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_Play(player, anims[0], 0, 0.0f);
    FUN_0019294c(player);
}

void Unk63C38C::vfunc_1C(void* arg) {
    const char* names[] = { D_00640560, D_00640554, D_0064056C };
    for (s32 i = 0; i < 3; i++) {
        anims[i] = UiLayout_FindAnim(this, names[i]);
    }
    player = UiLayout_FindPlayer(this, "main");
    UiAnimPlayer_Play(player, anims[0], 0, 0.0f);
    FUN_0019294c(player);
    unk_180 = 0;
}

void Unk63C198::SetupMinigame() {
    Start(&minigamePlayer, "switch_minigame_anim", "switch_minigame_anim_player");
    minigameGroup = (UiWidget*)UiLayout_FindWidget(this, "minigame_g");

    const char* names[4] = { D_00640578, D_00640580, D_00640588, D_00640590 };
    FUN_00611c90(this, names, minigameDigits, 4, 0);
    UiWidget_SetVisible(&minigameGroup->place, false);
}

void Unk63C198::SetupTimers() {
    const char* animNames[17] = { D_006407E4, D_0064071C, D_006406F0, D_0064078C, D_00640734, D_006407B0,
                                  D_0064079C, D_006407F4, D_006407C8, D_0064082C, D_00640810, D_006406A8,
                                  D_0064068C, D_00640848, D_00640750, D_00640678, D_006405A8 };
    const char* playerNames[17] = { D_00640A8C, D_006409BC, D_006409A0, D_00640A18, D_006409D8, D_00640A4C,
                                    D_00640A30, D_00640AA4, D_00640A6C, D_00640AE8, D_00640AC4, D_0064097C,
                                    D_00640958, D_00640B0C, D_006409FC, D_0064093C, D_00640910 };

    for (s32 i = 0; i < 17; i++) {
        void* anim = UiLayout_FindAnim(this, animNames[i]);

        players[i] = (UiAnimPlayer*)UiLayout_FindPlayer(this, playerNames[i]);
        UiAnimPlayer_Play(players[i], anim, 0, 0.0f);
        FUN_0019294c(players[i]);
    }

    void* anim = players[15]->anim;
    unk_210 = anim;
    UiAnimPlayer_SetAnim(players[15], NULL);
    lastTimerGroup = (UiWidget*)UiLayout_FindWidget(this, "last_timer_g");
    gameTimerGroup = (UiWidget*)UiLayout_FindWidget(this, "game_timer_g");
    FUN_00191df4(&lastTimerGroup->place, 0.0f);
    FUN_00191df4(&gameTimerGroup->place, 0.0f);
    UiAnimPlayer_SetFrame(players[3], 0.0f);
}

void Unk63C198::vfunc_1C(void* arg) {
    Unk63C814::vfunc_1C(arg);

    const char* names[6] = { D_00640B4C, D_00640904, D_006408B4, D_00640598, D_00640870, D_00640880 };
    FUN_00159864(this, names, (void**)widgets, 6);

    const char* layoutNames[4] = { D_00640B4C, D_00640904, D_00640870, D_00640880 };
    void** layouts[4] = { &chatAlert, &eventTimer, &aActionIcon, &bActionIcon };
    for (s32 i = 0; i < 4; i++) {
        *layouts[i] = FUN_001598a0(this, layoutNames[i], 0);
    }

    const char* chatNames[3] = { D_0064077C, D_006406D4, D_00640708 };
    chatPlayer = (UiAnimPlayer*)UiLayout_FindPlayer(this, "main");
    for (s32 i = 0; i < 3; i++) {
        chatAnims[i] = UiLayout_FindAnim(this, chatNames[i]);
    }
    UiAnimPlayer_Play(chatPlayer, chatAnims[0], 0, 0.0f);
    FUN_0019294c(chatPlayer);
    unk_19D = 4;

    buttonsPlayer = (UiAnimPlayer*)UiLayout_FindPlayer(this, "btn_ab_pos_anim_player");
    UiAnimPlayer_Play(buttonsPlayer, UiLayout_FindAnim(this, "btn_ab_pos_anim"), 0, 0.0f);
    FUN_0019294c(buttonsPlayer);

    UiWidgetPlace* place = &widgets[2]->place;
    unk_19C = 0;
    UiWidgetPlace_SetAlpha(place, 0.0f);
    unk_22C = 1;
    unk_19E = 0;
    opacity = 1.0f;
    unk_22D = 0;
    SetupTimers();
    SetupMinigame();
}
