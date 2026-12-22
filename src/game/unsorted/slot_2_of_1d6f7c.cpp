/* armcc 5.04 b82 matched TU. */
/* FUN_001159dc (0x1159DC): hands its argument to slot 2 of the object FUN_001d6f7c returns. Written from the game's
 * code. */
#include "global.h"

class Unk1159DC {
  public:
    virtual void vfunc_00();
    virtual void vfunc_04();
    virtual void vfunc_08(void* p);
};

extern "C" {

Unk1159DC* FUN_001d6f7c(void); // 0x1D6F7C

void FUN_001159dc(void* p) {
    FUN_001d6f7c()->vfunc_08(p);
}
}
