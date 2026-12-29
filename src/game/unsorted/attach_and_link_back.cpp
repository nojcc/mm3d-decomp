/* armcc 5.04 b82 matched TU. */
/* FUN_0017bf24 (0x17BF24): refers to an object (include/z3Docarina.h) after letting go of what the object's unk_0C
 * points back to, and points unk_0C back here. FUN_005d0fc0 (0x5D0FC0) does the same with unk_08. Written from the
 * game's code. */
#include "global.h"
#include "sound/player.h"

extern "C" {

void FUN_0017bf24(OcarinaMgrUnk00* self, Unk193F34* owner) {
    self->owner = owner;
    if (FUN_0017c72c(owner)) {
        FUN_0015500c(self->owner);
    }
    self->owner->unk_0C.handle = self;
}

void FUN_005d0fc0(OcarinaMgrUnk00* self, Unk193F34* owner) {
    self->owner = owner;
    if (FUN_005d41dc(owner)) {
        FUN_005d41d0(self->owner);
    }
    self->owner->unk_08.handle = self;
}
}
