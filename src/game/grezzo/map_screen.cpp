/* armcc 5.04 b82 matched TU. */
/* The Map screen (MapScreen, include/z3Dui.h; MapScreen_Draw, 0x596D90, is its slot 9, and its vtable's slots 7 on
 * are at 0x639E20). No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No
 * zeldaret counterpart. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"
#include "source_locations.h"
#include "unk_17f1f4.h"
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
