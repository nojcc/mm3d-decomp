/* FUN_00610a88 (0x610A88): whether an Unk63C030's model info (unk_90's first word) has 0 at +0x20, or bit 0x80 of its
 * unk_248 is set (include/grezzo/class_0063c030.h). Its callers are slot 2 of the visitor vtables at 0x61FD60 and
 * 0x61FD8C (0x6186BC and 0x6186F8, vfunc_08(Unk63C030*)). It follows the class's slots 4 and 6 (0x610A78 and
 * 0x610A80). No assert string names the file, so the name is a placeholder (docs/grezzo_classes.md). No zeldaret
 * counterpart. */
#include "grezzo/class_0063c030.h"

extern "C" bool FUN_00610a88(Unk63C030* self) {
    return (self->unk_90->info->unk_20 == 0) || (self->unk_248 & 0x80);
}
