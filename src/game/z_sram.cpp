/* armcc 5.04 b82 matched TU. */
/* From zeldaret/mm (https://github.com/zeldaret/mm, CC0-1.0),
 * commit c632c7afa7c1501e44cff42e5f45f8ef14d40b69, src/code/z_sram_NES.c.
 * Sram_IncrementDay. eventDayCount is SaveData.totalDay. The day test is `CURRENT_DAY < 4`, mm's `<= 3`.
 * When either week-event flag is set, MM3D stores 0x27B at D_0068D55C before clearing the flags.
 * SaveFile_StartWrite (0x18D8F4) and SaveFile_StartWriteSlot (0x43E970) are written from the game's code, with no
 * zeldaret counterpart; the location string of the request they make, line 138 in both, names this file. */
#include "global.h"
#include "grezzo/class_00639d78.h"
#include "source_locations.h"
#include <new>

extern "C" {

extern s32 D_0068D55C; // 0x0068D55C

void Sram_IncrementDay(void) {
    if (CURRENT_DAY < 4) {
        gCommonData.save.day++;
        gCommonData.save.totalDay++;
    }

    gCommonData.save.bombersCaughtNum = 0;
    gCommonData.save.bombersCaughtOrder[0] = 0;
    gCommonData.save.bombersCaughtOrder[1] = 0;
    gCommonData.save.bombersCaughtOrder[2] = 0;
    gCommonData.save.bombersCaughtOrder[3] = 0;
    gCommonData.save.bombersCaughtOrder[4] = 0;

    if (CHECK_WEEKEVENTREG(WEEKEVENTREG_73_10) || CHECK_WEEKEVENTREG(WEEKEVENTREG_85_02)) {
        D_0068D55C = 0x27B;
    }
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_73_10);
    CLEAR_WEEKEVENTREG(WEEKEVENTREG_85_02);
}

static inline void SaveFile_FreeJob(SaveWriter* writer) {
    if (writer->job != NULL) {
        FUN_00160e94(writer->job);
        writer->job->~Unk639D78();
        FUN_001dace8(D_0072F7F0, writer->job);
        writer->job = NULL;
    }
}

// Queues the write of the writer's buffer to the file at path.
static inline void SaveFile_StartJob(SaveWriter* writer, const char* path) {
    SaveFile_FreeJob(writer);
    writer->job = new (FUN_001df978(D_0072F7F0, sizeof(Unk63A240), LOC_z_sram_cpp_138)) Unk63A240();
    FUN_00178690(writer->job, writer->buffer, SAVE_FILE_SIZE);
    FUN_003028f8(writer->job, path);
    writer->job->SetUnk1B(1);
    FUN_001f1990(&D_006F8180, writer->job);
    writer->state = SAVE_WRITER_WRITING;
}

void SaveFile_StartWrite(SaveWriter* writer) {
    SaveFile_StartJob(writer, D_006A09A4[gCommonData.fileNum]);
}

void SaveFile_StartWriteSlot(SaveWriter* writer, s32 slot) {
    SaveFile_StartJob(writer, D_006A09A4[slot]);
}
}
