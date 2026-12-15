/* armcc 5.04 b82 matched TU. */
/* Grezzo's class at vtable 0x63C1C8. No assert string names the file, so the name is a placeholder
 * (docs/grezzo_classes.md). No zeldaret counterpart. The destructor is not defined here, so this
 * file does not emit the vtable. */
#include "grezzo/class_0063c1c8.h"

// armcc keeps the strings in the function's symbol, up to the last one's terminating zero byte (116 bytes).
void Unk63C1C8::vfunc_1C() {
    FUN_005fd750(this);
    unk_170 = FUN_001598a0(this, "btn_file_plate", 1);
    unk_174 = UiLayout_FindPlayer(this, "disable_player");
    unk_178 = UiLayout_FindAnim(this, "disabled_ani");
}
