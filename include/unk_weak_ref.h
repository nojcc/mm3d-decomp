#ifndef UNK_WEAK_REF_H
#define UNK_WEAK_REF_H

#include "types.h"

/* A local reference to the object a pointer field points to: the constructor reads the field and registers itself
 * with that object, the destructor unregisters it (it clears the object's +0x114 if that is still this reference).
 * About twenty functions build one on the stack. The name is a placeholder. */
struct UnkWeakRefTarget;

class UnkWeakRef {
  public:
    UnkWeakRef(void** field); // 0x17C69C
    ~UnkWeakRef();            // 0x17C668

    /* 0x00 */ UnkWeakRefTarget* obj; // NULL when the field was NULL
};

// The object a UnkWeakRef refers to, as far as the reference reads it.
struct UnkWeakRefTarget {
    /* 0x000 */ char unk_000[0x114];
    /* 0x114 */ UnkWeakRef* ref; // the reference registered with it
};

extern "C" {
void FUN_0017d170(void* obj, s32 arg1, s32 arg2); // 0x17D170: called on a UnkWeakRef's object
s32 FUN_0060bbc4(void* obj, s32 arg1, s16* out);  // 0x60BBC4: likewise; always returns true
}

#endif
