/* armcc 5.04 b82 matched TU. */
/* The class at vtable 0x63B408 (include/grezzo/class_0063b408.h): slot 2, its seek. No assert string names the file,
 * so the name is a placeholder (docs/grezzo_classes.md). No zeldaret counterpart. */
#include "grezzo/class_0063b408.h"

void Unk63B408::FUN_005d5650(s32 offset, s32 whence) {
    if (buffer != NULL && bufferSize != 0) {
        switch (whence) {
            case 0:
                pos = offset;
                break;
            case 1:
                pos += offset;
                break;
            case 2:
                pos = GetSize() - offset;
                break;
        }
    } else {
        inner->Seek(offset, whence);
    }
}
