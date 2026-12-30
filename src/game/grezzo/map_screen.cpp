/* armcc 5.04 b82 matched TU. */
/* The Map screen (MapScreen, include/grezzo/class_00639e04.h; MapScreen_Draw, 0x596D90, is its slot 9, and its vtable's
 * slots 7 on are at 0x639E20). No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md).
 * No zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_00639e04.h"
#include "grezzo/class_0063a0dc.h"
#include "grezzo/class_0063c168.h"
#include "grezzo/class_0063c258.h"
#include "grezzo/ui_layouts.h"
#include "source_locations.h"
#include "unk_17f1f4.h"
#include "z3Dmessage.h"
#include <new>

void FUN_00593178(MapScreen* self) {
    void* model = FUN_001df978(DAT_0072f7f0, 0x59C, LOC_MenuMapState_cpp_101);

    if (model != NULL) {
        model = new (model) Unk1D7194();
    }
    self->model = model;
}

void FUN_00599a54(MapScreen* self, UiScreenContext* context) {
    D_00656010 = 0;
    FUN_005a1c88(context->owner);
}

// Slot 11: steps the layouts; done once the three layouts' players and the message window have stopped.
bool FUN_005975cc(MapScreen* self, UiScreenContext* context) {
    UiLayout_CalcIfAny(self->unk_020);
    UiLayout_CalcIfAny(self->info);
    UiLayout_CalcIfAny(self->unk_014);
    UiLayout_CalcIfAny(self->page);
    if (context->owner != NULL) {
        PlayState* play = context->owner->gameState;
        if (play != NULL && play->unk_13D == 4) {
            Play_UiUpdated(play);
            if (!self->unk_78E) {
                FUN_00183634(play);
            }
        }
    }
    self->unk_750--;
    if (self->unk_750 <= 0) {
        self->unk_750 = 0;
    }
    FUN_0059415c(self, context);

    MessageWindow* window = MessageMgr_Get()->window;
    if (!FUN_001df924(window)) {
        FUN_00606b1c(window, 0);
    }
    s32 done = FUN_005f17fc(self->page) ^ 1;
    done &= FUN_005f8934(self->unk_020) ^ 1;
    done &= FUN_005f3894(self->info) ^ 1;
    done &= FUN_001df924(window);
    done &= self->unk_750 <= 0;
    self->unk_754 += done;
    return self->unk_754 >= 1;
}

// Shows each of the four widgets while the map goes on past that side of the screen.
void FUN_00595f38(MapScreen* self) {
    f32 x = FUN_004fd7a0();
    f32 y = FUN_004fd7b0();

    UiWidgetPlace_SetVisible(&self->unk_034->place, FUN_0050ad40() < y);
    UiWidgetPlace_SetVisible(&self->unk_038->place, FUN_0050acb8() > y);
    UiWidgetPlace_SetVisible(&self->unk_03C->place, FUN_0050ac74() > x);
    UiWidgetPlace_SetVisible(&self->unk_040->place, FUN_0050acfc() < x);
}

// Closes what the screen shows and asks for the main screen.
extern "C" void FUN_00593360(MapScreen* self, UiScreenContext* context) {
    self->unk_791 = 1;
    FUN_001e4388(0, 0.0f);
    FUN_001e4518(0, 0.0f);
    FUN_00133b0c(self->unk_020);
    FUN_005f37f0((Unk63C258*)self->info);
    if (self->page != NULL) {
        FUN_005f1378((Unk63C168*)self->page);
    }

    MessageWindow* window = MessageMgr_Get()->window;

    if (FUN_001df924(window) == 0) {
        FUN_00606b1c(window, 0);
    }
    ChangeScreen(context, UiScreenMgr::Get().GetScreen(UI_SCREEN_MAIN));
}

extern "C" {

// Starts the message with this index and asks for its request, or for -1 goes back to the place name.
void FUN_00593450(MapScreen* self, UiScreenContext* context, s32 index) {
    MessageWindow* window = MessageMgr_Get()->window;

    if (index >= 0) {
        FUN_001ccddc(window, D_006207FA[index], FUN_001df924(window));

        s32 request = D_006205FE[index];

        switch (request) {
            case 0:
                break;
            case 0x85:
                switch (self->unk_74E) {
                    case 0:
                        break;
                    case 1:
                        request = 0x86;
                        break;
                    case 2:
                        request = 0x87;
                        break;
                    case 3:
                        request = 0x88;
                        break;
                }
                break;
        }
        FUN_005a1c1c((struct Unk5A1C1C*)context->owner, request);
        FUN_005f35b0(self->info, 0x1A);
        FUN_005f3808((Unk63C258*)self->info, false);
        FUN_005f3b8c((Unk63C258*)self->info, false);
    } else {
        FUN_005a1c1c((struct Unk5A1C1C*)context->owner, 0x76);
        FUN_00606b1c(window, 0);
        self->unk_774 = self->unk_774 > 0 ? self->unk_774 : 0;
        FUN_005f35b0(self->info, (u8)self->unk_774);
        FUN_005f3808((Unk63C258*)self->info, self->unk_78C);
        FUN_005f3b8c((Unk63C258*)self->info, true);
    }
}
}
