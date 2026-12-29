#ifndef UNK_WEAK_REF_H
#define UNK_WEAK_REF_H

#include "sound/player.h"
#include "z3Daudio.h"

/* A local reference to the player a sound handle holds: the constructor reads the handle and registers itself with the
 * player, the destructor unregisters it (it clears the player's unk_114 if that is still this reference).
 * About twenty functions build one on the stack. The name is a placeholder. */
class UnkWeakRef {
  public:
    UnkWeakRef(SeqPlayerHandle* handle); // 0x17C69C
    ~UnkWeakRef();                       // 0x17C668

    /* 0x00 */ Unk19416C* obj; // NULL when the handle holds no player of that kind
};

extern "C" s32 FUN_0060bbc4(Unk19416C* obj, s32 arg1, s16* out); // 0x60BBC4: always returns true

static inline void Tell(UnkWeakRef* r, s32 a, s32 b) {
    if (r->obj != NULL) {
        r->obj->FUN_0017d170(a, b);
    }
}

#endif
