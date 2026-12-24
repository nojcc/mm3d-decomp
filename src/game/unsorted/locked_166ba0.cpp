/* armcc 5.04 b82 matched TU. */
/* FUN_00156274 (0x156274): under the object's lock, hands its argument to FUN_00166ba0, then waits for a new command
 * list of the sound thread. No assert string names the file, so the name is a placeholder. Written from the game's
 * code. */
#include "global.h"
#include "grezzo/os_scoped_lock.h"

typedef struct Unk156274 {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ OsCriticalSection lock;
    /* 0x10 */ char unk_10[0x4];
} Unk156274;

extern "C" {

void FUN_00166ba0(void* self, s32 arg1); // 0x166BA0
void* FUN_001665a8(void);                // 0x1665A8: returns a static object
s32 FUN_00166600(void* self, s32 arg1);  // 0x166600
void FUN_00166718(void* self, s32 arg1); // 0x166718: waits for a command list

void FUN_00156274(Unk156274* self, s32 arg1) {
    OsCriticalSection* lock = &self->lock;
    void* lists;

    FUN_00192be0(lock);
    FUN_00166ba0(self->unk_10, arg1);
    lists = FUN_001665a8();
    FUN_00166718(lists, FUN_00166600(lists, 1));
    FUN_00192c40(lock);
}
}
