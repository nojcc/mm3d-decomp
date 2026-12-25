/* armcc 5.04 b82 matched TU. */
/* ScheduleData_Load (0x5B4E24): starts reading the schedule's file, and unless the caller will not wait, waits for it
 * and finds its three tables. FUN_0013ba44 (0x13BA44): finds the tables once the file is there. Written from the game's
 * code. */
#include "global.h"
#include "z3Dschedule.h"
#include "grezzo/class_00639d78.h"

typedef struct ScheduleFileHeader {
    /* 0x0 */ u8 magic[4];
    /* 0x4 */ u8 counts[4]; // events, steps, people
    /* 0x8 */ ScheduleEvent events[1];
} ScheduleFileHeader;

extern "C" {

void ScheduleData_Load(ScheduleData* self, const char* path, s32 async) {
    self->header = NULL;
    self->events = NULL;
    self->steps = NULL;
    self->people = NULL;

    Unk639D78* request = FUN_0020a9dc(path);

    FUN_001f1990(&D_006F8180, request);
    if (async) {
        self->file = request;
    } else {
        self->file = NULL;
        FUN_00160e94(request);
        Sdk_PanicIfFailed(request->GetResult());
        self->header = (u8*)request->GetData();
        self->events = ((ScheduleFileHeader*)self->header)->events;
        self->steps = (ScheduleStep*)(self->events + self->header[4]);
        self->people = (SchedulePerson*)(self->steps + self->header[5]);
        FUN_001de154(request);
        ScheduleData_Link(self);
    }
}

void FUN_0013ba44(ScheduleData* self) {
    if (self->file != NULL && FUN_001cdb04(self->file)) {
        self->header = (u8*)self->file->data;
        self->events = ((ScheduleFileHeader*)self->header)->events;
        self->steps = (ScheduleStep*)(self->events + self->header[4]);
        self->people = (SchedulePerson*)(self->steps + self->header[5]);
        ScheduleData_Link(self);
        FUN_001de154(self->file);
        self->file = NULL;
    }
}
}
