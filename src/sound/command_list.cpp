/* RVCT 4.1 b1049 matched TU. */
/* The sound library's command lists (include/sound/command.h): taking words from the ring, adding a command to the
 * batch and waiting for one. The names are placeholders. Written from the game's code. */
#include "sound/command.h"

extern "C" {

s32 FUN_0017d1bc(SoundCommandList* self, SoundCommand* command) {
    if (self->last == NULL) {
        self->first = command;
    } else {
        self->last->next = command;
    }
    self->last = command;
    command->next = NULL;
    return self->batch;
}

u32* FUN_00155bf8(SoundCommandList* self, u32 wordCount) {
    u32* words = NULL;

    if (self->full) {
        return NULL;
    }
    if (self->readPos > self->writePos) {
        if (self->writePos + wordCount <= self->readPos) {
            words = &self->words[self->writePos];
            self->writePos += wordCount;
        }
    } else if (self->wordCount >= self->writePos + wordCount) {
        words = &self->words[self->writePos];
        self->writePos += wordCount;
    } else if (self->readPos >= wordCount) {
        self->writePos = wordCount;
        words = self->words;
    }
    if (words != NULL && self->writePos == self->readPos) {
        self->full = true;
    }
    return words;
}

void FUN_00166718(SoundCommandList* self, s32 batch) {
    SoundCommand* first;

    do {
        first = FUN_0015ccb4(self->unk_0B4);

        SoundCommand* command = first;

        self->doneBatch = first->batch;
        // The ring is free up to where the batch's last command ends.
        while (command != NULL) {
            if (command->next == NULL) {
                self->readPos = command->end;
                self->full = false;
                if (self->writePos == self->readPos) {
                    self->readPos = 0;
                    self->writePos = 0;
                }
                break;
            }
            command = command->next;
        }
    } while (first->batch != batch);
}
}
