/* armcc 5.04 b82 matched TU. */
/* The factory at vtable 0x63CC14 (include/grezzo/class_0063cc14.h): slots 1 and 2. Slot 0 is not defined here, so this
 * file does not emit the vtable. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063cc14.h"
#include "grezzo/class_0063c844.h"
#include "grezzo/class_0063c864.h"
#include "grezzo/class_0063ceb8.h"
#include "grezzo/class_0063cf28.h"
#include "grezzo/class_0063cf78.h"
#include "stddef.h"

inline void* operator new(size_t, void* ptr) {
    return ptr;
}

static inline Unk63CEB8* CreatePicture4(void* mem, const void* data) {
    Unk63CEB8* picture = new (mem) Unk63CEB8;

    FUN_006034d0(picture, data, 0);
    return picture;
}

static inline Unk63CEB8* CreatePicture5(void* mem, const void* data) {
    Unk63CEB8* picture = new (mem) Unk63CEB8;

    FUN_0060360c(picture, data, 0);
    return picture;
}

static inline Unk63CEB8* CreatePicture6(void* mem, const void* data, Unk6036B0Source* source) {
    Unk63CEB8* picture = new (mem) Unk63CEB8;

    FUN_00603438(picture, (const Unk63CEB8Data6*)data, source, 0);
    return picture;
}

static inline Unk63CEB8* CreatePicture7(void* mem, const void* data, Unk6036B0Source* source) {
    Unk63CEB8* picture = new (mem) Unk63CEB8;

    FUN_00603574(picture, (const Unk63CEB8Data7*)data, source, 0);
    return picture;
}

#ifdef NON_MATCHING
// 4 words off. It matches with the position set through a setter that nothing shows the game has, which is steering
// (CONTRIBUTING section 6).
void* Unk63CC14::vfunc_04(void* mem, u32 size, Unk6036B0Source* source, s32 type, const void* data, const void* arg6) {
    if (mem == NULL) {
        return NULL;
    }
    if (vfunc_00(source, type, data, arg6) > size) {
        return NULL;
    }
    switch (type) {
        case UI_ELEMENT_POINT: {
            Unk63CF78* point = new (mem) Unk63CF78;

            point->pos = ((const Unk63CF78Data*)data)->pos;
            return point;
        }

        case UI_ELEMENT_CIRCLE: {
            Unk63C844* circle = new (mem) Unk63C844;

            circle->Set((const Unk63C844Data*)data);
            return circle;
        }

        case UI_ELEMENT_RECT: {
            Unk63CF28* rect = new (mem) Unk63CF28;

            rect->Set((const Unk63CF28Data*)data);
            return rect;
        }

        case UI_ELEMENT_TEXT: {
            Unk63C864* text = (Unk63C864*)mem;

            FUN_005fedf0(text);
            FUN_005fdc60(text, data, &D_0072F7F0);
            return text;
        }

        case UI_ELEMENT_PICTURE:
            return CreatePicture4(mem, data);

        case UI_ELEMENT_PICTURE_4_COLORS:
            return CreatePicture5(mem, data);

        case UI_ELEMENT_TEXTURE_PICTURE:
            return CreatePicture6(mem, data, source);

        case UI_ELEMENT_TEXTURE_PICTURE_COLORS:
            return CreatePicture7(mem, data, source);
    }
    return NULL;
}
#endif

void Unk63CC14::vfunc_08(Unk63CC14Obj* obj) {
    if (obj != NULL) {
        obj->~Unk63CC14Obj();
    }
}
