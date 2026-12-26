/* RVCT 4.1 b1049 matched TU. */
/* FUN_00161f78 (0x161F78): a file's size through its slot 3, or 0xE0E046BC without a file or somewhere to put it (the
 * callers 0x126DD4, 0x17A738 and 0x192A2C). No assert string names its class. Written from the game's code. */
#include "sdk/result.h"

struct Unk161F78File {
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08();
    virtual SdkResult vfunc_0C(s64* size);
};

extern "C" SdkResult FUN_00161f78(s64* size, Unk161F78File* file) {
    if (size == NULL || file == NULL) {
        return 0xE0E046BC;
    }
    return file->vfunc_0C(size);
}
