/* armcc 5.04 b82 matched TU. */
/* What the game does with a file request (include/grezzo/class_00639d78.h). No assert string names the file, so the
 * name is a placeholder. Written from the game's code: no zeldaret counterpart. */
#include "grezzo/class_00639d78.h"
#include <stdlib.h>
#include <string.h>

inline bool Unk6F8180::TryAdd(Unk639D78* request) {
    return FUN_0016bc0c(&queue, (s32)request);
}

inline void Unk6F8180::Add(Unk639D78* request) {
    request->vfunc_0C(this);
    while (!TryAdd(request)) {
        FUN_0014e9d4();
        svcSleepThread(0);
    }
}

extern "C" {

#ifdef NON_MATCHING
// Frees the request's data. The game tests the pointer in r0 and loads it again into r1 for the call; b82 loads it
// once, into r1.
void FUN_0012b214(Unk639D78* self) {
    if ((self->flags & 1) && self->data != NULL) {
        FUN_001dace8(self->mgr->heap, self->data);
        self->data = NULL;
    }
}
#endif

void FUN_00160e94(Unk639D78* self) {
    self->Wait();
}

void FUN_00178690(Unk639D78* self, void* data, u32 size) {
    if (data == NULL || size == 0) {
        self->flags |= 1;
    } else {
        self->flags &= ~1;
    }
    self->size = size;
    self->data = data;
}

s32 FUN_001cdb04(Unk639D78* self) {
    FUN_0014e9d4();
    return self->done;
}

void FUN_001de154(Unk639D78* self) {
    if (self != NULL) {
        self->~Unk639D78();
        FUN_001dace8(D_0072F7F0, self);
    }
}

void FUN_001f1990(Unk6F8180* self, Unk639D78* request) {
    self->Add(request);
}

void FUN_0024115c(Unk639D78* self, s32 on) {
    if (on) {
        self->flags |= 2;
    } else {
        self->flags &= ~2;
    }
}

void FUN_003028f8(Unk639D78* self, const char* path) {
    if (strlen(path) >= sizeof(self->path)) {
        abort();
    }
    strcpy(self->path, path);
}
}
