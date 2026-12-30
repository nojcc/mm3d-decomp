/* armcc 5.04 b82. LayoutFactory::vfunc_04 is NON_MATCHING: see the comment on it. */
/* The factory of the layouts (LayoutFactory, include/z3Dlayout.h; vtable 0x63CB60). LayoutFactory.cpp is the file
 * that the location record of LayoutFactory_Init (0x145200) names. No zeldaret counterpart; written from the game's
 * code. Slot 0 gives the size of a layout's class and slot 1 makes the layout in memory it is given, both a plain
 * Unk63C814 for a layout with no class. The class's create function is a method: the table at 0x61DD40 holds pointers
 * to members. Each one constructs its class with placement new and returns the memory it was given, not the new
 * expression's value (0x6013BC), as slot 1 of the UiWidget factory does. The two for Pictogram and OcarinaNote clear
 * the memory first (0x601460, 0x601554), as armcc does for new T() of a class with no constructor of its own. Slots 0
 * and 1 keep a pointer to the class's record, whose address the game forms before it reads it (0x6122C4, 0x601288). */
#include "global.h"
#include <new>
#include "grezzo/class_0063c138.h"
#include "grezzo/class_0063c168.h"
#include "grezzo/class_0063c198.h"
#include "grezzo/class_0063c1c8.h"
#include "grezzo/class_0063c1f8.h"
#include "grezzo/class_0063c228.h"
#include "grezzo/class_0063c258.h"
#include "grezzo/class_0063c288.h"
#include "grezzo/class_0063c2b8.h"
#include "grezzo/class_0063c2f0.h"
#include "grezzo/class_0063c328.h"
#include "grezzo/class_0063c35c.h"
#include "grezzo/class_0063c38c.h"
#include "grezzo/class_0063c3bc.h"
#include "grezzo/class_0063c3f0.h"
#include "grezzo/class_0063c470.h"
#include "grezzo/class_0063c4a4.h"
#include "grezzo/class_0063c4d8.h"
#include "grezzo/class_0063c508.h"
#include "grezzo/class_0063c538.h"
#include "grezzo/class_0063c568.h"
#include "grezzo/class_0063c598.h"
#include "grezzo/class_0063c5f4.h"
#include "grezzo/class_0063c644.h"
#include "grezzo/class_0063c6a4.h"
#include "grezzo/class_0063c6d8.h"
#include "grezzo/class_0063c70c.h"
#include "grezzo/class_0063c740.h"
#include "grezzo/class_0063c770.h"
#include "grezzo/class_0063c814.h"
#include "grezzo/class_0063c974.h"
#include "grezzo/class_0063caa0.h"
#include "grezzo/class_0063cc30.h"
#include "grezzo/class_0063cc7c.h"
#include "grezzo/class_0063ccac.h"
#include "grezzo/class_0063cd18.h"
#include "grezzo/class_0063cd78.h"
#include "grezzo/class_0063cdbc.h"
#include "grezzo/class_0063cef8.h"
#include "grezzo/class_0063cf48.h"

u32 LayoutFactory::vfunc_00(s32 index) {
    s32 classIndex = unk_C[index];
    const LayoutClass* layoutClass;

    if (classIndex < 0) {
        return sizeof(Unk63C814);
    }
    layoutClass = &unk_4[classIndex];
    return layoutClass->size;
}

#ifdef NON_MATCHING
// 9 words off and one word longer: the class's address and the adjusted this are in other registers, and this is
// moved to r0 before the call (0x601288 to 0x6012B8).
void* LayoutFactory::vfunc_04(void* memory, u32 capacity, s32 index, void* arg) {
    s32 classIndex;
    const LayoutClass* layoutClass;

    if (memory == NULL || vfunc_00(index) > capacity) {
        return NULL;
    }
    classIndex = unk_C[index];
    if (classIndex < 0) {
        new (memory) Unk63C814;
        return memory;
    }
    layoutClass = &unk_4[classIndex];
    return (this->*layoutClass->create)(memory, arg);
}
#endif

void LayoutFactory::vfunc_08(UiLayout* layout) {
    if (layout != NULL) {
        layout->~UiLayout();
    }
}

extern "C" void FUN_001350c8(LayoutFactory* self) {
    if (self->unk_C != NULL) {
        FUN_001dace8(self->unk_14, self->unk_C);
    }
    self->unk_4 = NULL;
    self->unk_8 = 0;
    self->unk_C = NULL;
    self->unk_10 = 0;
    self->unk_14 = NULL;
}

LayoutFactory::LayoutFactory() : unk_4(NULL), unk_8(0), unk_C(NULL), unk_10(0), unk_14(NULL) {
}

LayoutFactory::~LayoutFactory() {
    FUN_001350c8(this);
}

void* LayoutFactory::FUN_006012d4(void* memory, void* arg) {
    new (memory) Unk63CEF8;
    return memory;
}

void* LayoutFactory::FUN_006012fc(void* memory, void* arg) {
    new (memory) Unk63CF48;
    return memory;
}

void* LayoutFactory::FUN_00601324(void* memory, void* arg) {
    new (memory) Unk63C138;
    return memory;
}

void* LayoutFactory::FUN_0060134c(void* memory, void* arg) {
    new (memory) Unk63C974;
    return memory;
}

void* LayoutFactory::FUN_006013a4(void* memory, void* arg) {
    new (memory) Unk63CAA0;
    return memory;
}

void* LayoutFactory::FUN_006013bc(void* memory, void* arg) {
    new (memory) Unk63C168;
    return memory;
}

void* LayoutFactory::FUN_006013d4(void* memory, void* arg) {
    new (memory) Unk63C198;
    return memory;
}

void* LayoutFactory::FUN_00601404(void* memory, void* arg) {
    new (memory) Unk63CC30;
    return memory;
}

void* LayoutFactory::FUN_0060141c(void* memory, void* arg) {
    new (memory) Unk63C814;
    return memory;
}

void* LayoutFactory::FUN_00601434(void* memory, void* arg) {
    new (memory) Unk63C1C8;
    return memory;
}

void* LayoutFactory::FUN_0060144c(void* memory, void* arg) {
    new (memory) Unk63CC7C();
    return memory;
}

void* LayoutFactory::FUN_00601480(void* memory, void* arg) {
    new (memory) Unk63CCAC;
    return memory;
}

void* LayoutFactory::FUN_00601498(void* memory, void* arg) {
    new (memory) Unk63C228;
    return memory;
}

void* LayoutFactory::FUN_006014b0(void* memory, void* arg) {
    new (memory) Unk63C258;
    return memory;
}

void* LayoutFactory::FUN_006014c8(void* memory, void* arg) {
    new (memory) Unk63C288;
    return memory;
}

void* LayoutFactory::FUN_006014e0(void* memory, void* arg) {
    new (memory) Unk63C2B8;
    return memory;
}

void* LayoutFactory::FUN_006014f8(void* memory, void* arg) {
    new (memory) Unk63C2F0;
    return memory;
}

void* LayoutFactory::FUN_00601510(void* memory, void* arg) {
    new (memory) Unk63C328;
    return memory;
}

void* LayoutFactory::FUN_00601528(void* memory, void* arg) {
    new (memory) Unk63C35C;
    return memory;
}

void* LayoutFactory::FUN_00601540(void* memory, void* arg) {
    new (memory) Unk63CD18();
    return memory;
}

void* LayoutFactory::FUN_00601574(void* memory, void* arg) {
    new (memory) Unk63C38C;
    return memory;
}

void* LayoutFactory::FUN_0060158c(void* memory, void* arg) {
    new (memory) Unk63C3BC;
    return memory;
}

void* LayoutFactory::FUN_006015a4(void* memory, void* arg) {
    new (memory) Unk63C3F0;
    return memory;
}

void* LayoutFactory::FUN_006015bc(void* memory, void* arg) {
    new (memory) Unk63CD78;
    return memory;
}

void* LayoutFactory::FUN_006015ec(void* memory, void* arg) {
    new (memory) Unk63C470;
    return memory;
}

void* LayoutFactory::FUN_00601604(void* memory, void* arg) {
    new (memory) Unk63C4A4;
    return memory;
}

void* LayoutFactory::FUN_0060161c(void* memory, void* arg) {
    new (memory) Unk63C4D8;
    return memory;
}

void* LayoutFactory::FUN_00601634(void* memory, void* arg) {
    new (memory) Unk63C508;
    return memory;
}

void* LayoutFactory::FUN_0060164c(void* memory, void* arg) {
    new (memory) Unk63C538;
    return memory;
}

void* LayoutFactory::FUN_00601664(void* memory, void* arg) {
    new (memory) Unk63C568;
    return memory;
}

void* LayoutFactory::FUN_0060167c(void* memory, void* arg) {
    new (memory) Unk63C598;
    return memory;
}

void* LayoutFactory::FUN_00601694(void* memory, void* arg) {
    new (memory) Unk63CDBC;
    return memory;
}

void* LayoutFactory::FUN_006016ac(void* memory, void* arg) {
    new (memory) Unk63C5F4;
    return memory;
}

void* LayoutFactory::FUN_006016c4(void* memory, void* arg) {
    new (memory) Unk63C644;
    return memory;
}

void* LayoutFactory::FUN_006016dc(void* memory, void* arg) {
    new (memory) Unk63C1F8;
    return memory;
}

void* LayoutFactory::FUN_0060170c(void* memory, void* arg) {
    new (memory) Unk63C6A4;
    return memory;
}

void* LayoutFactory::FUN_00601724(void* memory, void* arg) {
    new (memory) Unk63C6D8;
    return memory;
}

void* LayoutFactory::FUN_0060173c(void* memory, void* arg) {
    new (memory) Unk63C70C;
    return memory;
}

void* LayoutFactory::FUN_00601754(void* memory, void* arg) {
    new (memory) Unk63C740;
    return memory;
}

void* LayoutFactory::FUN_0060176c(void* memory, void* arg) {
    new (memory) Unk63C770;
    return memory;
}
