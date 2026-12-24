/* armcc 5.04 b82 matched TU. */
/* FUN_006150cc (0x6150CC): slot 0 of the button's handler: starts the window's sound when it is the current
 * window. Written from the game's code. */
#include "global.h"
#include "grezzo/class_0063a0dc.h"

struct Unk6150CCWindow {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10(s32 arg0);
};
struct Unk6150CCBase {
    char unk_00[0x24];
};
struct Unk6150CCHandler {
    u32 unk_00;
};
struct Unk6150CC : Unk6150CCBase, Unk6150CCHandler {};

extern "C" {

static inline s32 Press(Unk6150CCHandler& handler, void* current, Unk6150CCWindow* window, s32 pressed) {
    if (FUN_005bc0fc(&static_cast<Unk6150CC&>(handler), window, NULL, NULL) == 0 && pressed != 0 && current == window) {
        window->v10(2);
        return 1;
    }
    return 0;
}

s32 FUN_006150cc(Unk6150CCHandler& handler, Unk6150CCWindow* window, s32 pressed) {
    return Press(handler, D_00656010, window, pressed);
}
}
