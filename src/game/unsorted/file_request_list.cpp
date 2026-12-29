/* armcc 5.04 b82 matched TU. */
/* FUN_00157d20 (0x157D20): waits for every file request in the list, hands its data to its callback and frees it.
 * FUN_00167c8c (0x167C8C): does so for the requests that are done. Written from the game's code. */
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "unk_157d20.h"

extern "C" {
void FUN_00157d20(Unk157D20* self) {
    if (self->count > 0) {
        for (s32 i = 0; i < 32; i++) {
            Unk157D20Entry* entry = &self->entries[i];

            if (entry->request != NULL) {
                FUN_00160e94(entry->request);
                Sdk_PanicIfFailed(entry->request->GetResult());
                if (entry->callback != NULL) {
                    entry->callback(entry->request->GetData(), entry->request->GetSize(), entry->arg);
                }
                FUN_001de154(entry->request);
                entry->request = NULL;
                entry->callback = NULL;
                entry->arg = NULL;
            }
        }
        self->count = 0;
    }
}

void FUN_00167c8c(Unk157D20* self) {
    if (self->count <= 0) {
        return;
    }

    s32 found = 0;
    s32 removed = 0;

    for (s32 i = 0; i < 32; i++) {
        Unk157D20Entry* entry = &self->entries[i];

        if (entry->request == NULL) {
            continue;
        }
        if (FUN_001cdb04(entry->request)) {
            Sdk_PanicIfFailed(entry->request->GetResult());
            if (entry->callback != NULL) {
                entry->callback(entry->request->GetData(), entry->request->GetSize(), entry->arg);
            }
            FUN_001de154(entry->request);
            entry->request = NULL;
            entry->callback = NULL;
            entry->arg = NULL;
            removed++;
        }
        if (++found >= self->count) {
            break;
        }
    }
    self->count -= removed;
}
}
