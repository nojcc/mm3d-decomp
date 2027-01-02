/* armcc 5.04 b82 matched TU. */
/* A book's pages on the screens (include/unk_158448.h): its constructor (0x12601C), a page's (0x134144), its draw
 * (0x133C68), the buttons while a page is up (0x143AB8), freeing the book (0x143D14) and taking its pages from the file
 * (0x143DF0). Slots 0 and 1 (0x5F8CDC, 0x5F8AF0) take the touches; slot 1 reads the held button before it tests arg3
 * (0x5F8B44). show_two_by_index.cpp has two more, apart because armcc would inline them here. No assert string names
 * the file, so the name is a placeholder. Written from the game's code: no zeldaret counterpart. */
#include "unk_158448.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063cedc.h"

static inline void ClearTexture(Unk63CEB8* view) {
    if (view != NULL) {
        view->texture = NULL;
    }
}

static inline s32 ReadPages(Unk158448Page* pages, Unk158448Book* book) {
    if (book == NULL) {
        return 0;
    }

    s32 count = book->count;
    u32* cur = book->pages;

    for (s32 i = 0; i < count; i++) {
        u32 size = *cur++;

        pages[i].data = cur;
        pages[i].size = size;
        Texture_Load(&pages[i].texture, cur);
        cur = (u32*)((u8*)cur + size);
    }
    return count;
}

// 0x134144: the pictures' array is built with it (0x126054-0x126064).
Unk158448Page::Unk158448Page() : data(NULL), size(0) {
}

Unk158448::Unk158448()
    : state(0), gameState(NULL), id(0), page(NULL), controls(NULL), previous(NULL), next(NULL), request(NULL),
      book(NULL), bookSize(0) {
    s32 i;

    count = 0;
    index = 0;
    timer = 0;
    pagePlayer = NULL;
    arrowPlayer = NULL;
    inAnim = NULL;
    outAnim = NULL;
    nextAnim = NULL;
    previousAnim = NULL;
    arrowInAnim = NULL;
    arrowOutAnim = NULL;
    for (i = 0; i < 2; i++) {
        buttons[i] = NULL;
    }
    for (i = 0; i < 6; i++) {
        views[i] = NULL;
    }
    for (i = 0; i < 8; i++) {
        pages[i].data = NULL;
        pages[i].size = 0;
    }
}

extern "C" {

void FUN_00133c68(Unk158448* self) {
    LayoutDrawManager* mgr = LayoutDrawManager_Get();

    if (self->page == NULL || self->gameState == NULL) {
        return;
    }

    bool hidden = !FUN_0014649c(FUN_00169074(), self->id);

    if (!hidden && self->state != 2) {
        LayoutDrawManager_Draw(mgr, self->page, 2, 6);
    }
    LayoutDrawManager_Draw(mgr, self->controls, 5, 6);
}

void FUN_00143ab8(Unk158448* self) {
    GameState* gameState = self->gameState;
    u32 pressed = gameState->input[0].buttonsPressed;
    u32 held = gameState->input[0].buttonsHeld;

    if (TouchInput_GetHeld(&gameState->touch) != 0 || TouchInput_GetReleased(&gameState->touch) != 0) {
        return;
    }
    for (s32 i = 0; i < 2; i++) {
        self->buttons[i]->SetState(0);
    }
    if (held & 1) {
        self->buttons[1]->SetState(2);
    }
    if (pressed & 0x20000220) {
        if (self->index > 0) {
            self->Previous();
        }
    } else if (pressed & 0x10000110) {
        if (self->index + 1 < self->count) {
            self->Next();
        }
    } else if (pressed & 1) {
        if (self->index + 1 >= self->count) {
            Audio_PlaySfx(0x1000774);
            FUN_001584f8(self);
        } else {
            self->Next();
        }
    } else if (pressed & 2) {
        Audio_PlaySfx(0x1000776);
        self->buttons[0]->SetState(2);
        self->timer = 12;
        self->state = 8;
    }
}

#ifdef NON_MATCHING
// About 12 words off. It matches with the texture set through a setter that nothing shows the game has, which is
// steering (CONTRIBUTING section 6).
void FUN_00143d14(Unk158448* self) {
    if (self->request != NULL) {
        FUN_001de154(self->request);
        self->request = NULL;
    }
    ClearTexture(self->views[0]);
    ClearTexture(self->views[1]);
    ClearTexture(self->views[2]);
    ClearTexture(self->views[3]);
    ClearTexture(self->views[4]);
    ClearTexture(self->views[5]);
    for (s32 i = 0; i < self->count; i++) {
        self->pages[i].data = NULL;
        self->pages[i].size = 0;
        FUN_001562f0(&self->pages[i].texture);
    }
    FUN_001dace8(D_0072F7F0, self->book);
    self->book = NULL;
    self->bookSize = 0;
    self->count = 0;
    self->index = 0;
}
#endif

void FUN_00143df0(Unk158448* self) {
    if (self->request != NULL) {
        if (!FUN_001cdb04(self->request)) {
            return;
        }
        if (self->request != NULL) {
            self->book = (Unk158448Book*)self->request->GetData();
            self->bookSize = self->request->GetSize();
            FUN_001de154(self->request);
            self->request = NULL;
        }
    }
    self->index = 0;
    self->count = ReadPages(self->pages, self->book);
    FUN_0015839c(self);
    UiAnimPlayer_Play(self->pagePlayer, self->inAnim, 0, 0.0f);
    if (self->index + 1 < self->count) {
        UiAnimPlayer_Play(self->arrowPlayer, self->arrowInAnim, 0, 0.0f);
    }
    self->state = 3;
}
}

bool Unk158448::vfunc_00(UiStateLayout* button, f32 x, f32 y, UiScreenContext* context) {
    if (FUN_0015aa60(FUN_00169074()) || gameState == NULL || button->state == 1 || (state != 1 && state != 4) ||
        !IsPadIdle(gameState)) {
        return false;
    }
    if (GetHeldButton() != NULL) {
        GetHeldButton()->SetState(0);
    }
    D_00656010 = button;
    button->SetState(2);
    return true;
}

bool Unk158448::vfunc_04(UiStateLayout* button, f32 x, f32 y, bool arg3, UiScreenContext* context) {
    if (FUN_0015aa60(FUN_00169074()) || !IsPadIdle(gameState) || (state != 1 && state != 4)) {
        return false;
    }
    // Read before arg3 is tested (0x5F8B44).
    UiStateLayout* held = GetHeldButton();
    if (arg3 && held == button && gameState != NULL) {
        button->SetState(2);
        return true;
    }
    return false;
}
