/* armcc 5.04 b82 matched TU. */
/* FUN_0010fe30 (0x10FE30): z_movie.cpp's setup of the screen that plays the hint movies: its two layouts, the title
 * bar, the message window, the book of pages, the fade and two objects that call back into it. The game stores each new
 * object's pointer before it constructs it (0x11000C, 0x11008C, 0x1100B0), so the allocation and the construction are
 * two statements. Written from the game's code. */
#include <new>
#include "global.h"
#include "unk_10fe30.h"
#include "unk_158448.h"
#include "grezzo/class_0063a7f0.h"
#include "grezzo/class_0063a9f4.h"
#include "grezzo/class_0063c138.h"
#include "grezzo/class_0063c420.h"
#include "grezzo/class_0063c5f4.h"
#include "grezzo/class_0063c7e4.h"
#include "grezzo/ui_layouts.h"
#include "source_locations.h"

extern "C" {

void FUN_0010fe30(Unk10FE30* self) {
    LayoutManager& layoutMgr = LayoutManager::Get();

    self->main = FUN_0011d8bc;
    self->destroy = FUN_0011e364;
    self->unk_168 = -1;
    self->unk_164 = 0;

    layoutMgr.Load(layoutMgr.LoadArchive("Joker.Main.Play.HintMovie.gar"), 0);
    self->movie = layoutMgr.CreateByName("Joker.Main.Play.HintMovie.MenuHintMovie");
    ((Unk63C420*)self->movie)->owner = self;
    self->hint = layoutMgr.CreateByName("Joker.Main.Play.HintMovie.MenuHintMovieHint");
    ((Unk63C5F4*)self->hint)->owner = self;

    self->unk_158 = UiCommonLayouts::Get().GetLayout(3);
    self->message = layoutMgr.CreateByName("Joker.Main.MessageWindow");
    UiWidget_Hide(&self->message->root.place);

    self->titleBar = UiCommonLayouts::Get().GetLayout(6);
    UiTitleBar_SetDay((UiTitleBarLayout*)self->titleBar, gCommonData.save.day);
    UiTitleBar_SetTime(self->titleBar, gCommonData.save.time);
    FUN_00133acc(self->titleBar, 9);

    self->book = (Unk158448*)FUN_001df978(D_0072F7F0, sizeof(Unk158448), LOC_z_movie_cpp_751);
    new (self->book) Unk158448();
    FUN_00125db4(self->book);

    self->fade = layoutMgr.CreateByName("Joker.FadeMask");

    UiAnimPlayer* player = UiLayout_FindPlayer(self->fade, "main");

    UiAnimPlayer_Play(player, FUN_00169cfc(self->fade->layoutClass, "blackIn"), 0, 0.0f);
    player->speed = 3.0f;

    self->unk_170 = (Unk63A9F4*)FUN_001df978(D_0072F7F0, sizeof(Unk63A9F4), LOC_z_movie_cpp_764);
    new (self->unk_170) Unk63A9F4(self);
    self->unk_174 = (Unk63A7F0*)FUN_001df978(D_0072F7F0, sizeof(Unk63A7F0), LOC_z_movie_cpp_769);
    new (self->unk_174) Unk63A7F0(self);

    Unk63C7E4* books = FUN_00169074();

    if (!FUN_00136274(books)) {
        FUN_00126100(books, 1);
    }
    self->unk_13C = 2;
}
}
