/* armcc 5.04 b82 matched TU. */
/* FUN_0013ba44 (0x13BA44): loads the schedule's file and finds its three tables. Written from the game's code. */
#include "global.h"
#include "z3Dschedule.h"
#include "grezzo/class_0063c104.h"

typedef struct Unk13BA44File {
    /* 0x00 */ char unk_00[0x14];
    /* 0x14 */ u8* data;
} Unk13BA44File;

typedef struct ScheduleFileHeader {
    /* 0x0 */ u8 magic[4];
    /* 0x4 */ u8 counts[4]; // events, steps, people
    /* 0x8 */ ScheduleEvent events[1];
} ScheduleFileHeader;

extern "C" {

void FUN_0013ba44(ScheduleData* self) {
    if (self->file != NULL && FUN_001cdb04(self->file)) {
        self->header = ((Unk13BA44File*)self->file)->data;
        self->events = ((ScheduleFileHeader*)self->header)->events;
        self->steps = (ScheduleStep*)(self->events + self->header[4]);
        self->people = (SchedulePerson*)(self->steps + self->header[5]);
        ScheduleData_Link(self);
        FUN_001de154(self->file);
        self->file = NULL;
    }
}
}
