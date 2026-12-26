// The class whose vtable address point is 0x63CEF8 (header at 0x63CEF0). No assert string names it.
// It derives from the class at 0x63C814 and keeps all its slots but 7. A text with an outline: four copies of it, each
// a pixel off.
#ifndef MM3D_CLASS_0063CEF8_H
#define MM3D_CLASS_0063CEF8_H

#include "grezzo/class_0063c814.h"

extern "C" {
extern const Vec3f D_0063DCBC[4];                                        // 0x0063DCBC: the edges' places
bool FUN_001b83b8(TextElement* self, s32 messageId, s32 arg2, s32 arg3); // 0x1B83B8: sets a text; whether it did
}

struct Unk63CEF8 : Unk63C814 {
    virtual ~Unk63CEF8();             // [0] 0x603B98, [1] 0 (--vfe removed the deleting one)
    virtual void vfunc_1C(void* arg); // [7] 0x603A48

    // Copies the text to the edges and places them: FUN_00603958's body, which SetMessage also inlines.
    void UpdateEdges() {
        for (s32 i = 0; i < 4; i++) {
            FUN_0016929c((TextElement*)edges[i]->element, text);
            UiWidget_SetTranslate(edges[i], D_0063DCBC[i]);
        }
    }

    bool SetMessage(s32 messageId, s32 arg1 = -1, s32 arg2 = 0) {
        if (!FUN_001b83b8(text, messageId, arg1, arg2)) {
            return false;
        }
        UpdateEdges();
        return true;
    }

    /* 0x170 */ TextElement* text;
    /* 0x174 */ UiWidget* edges[4];
};

#endif
