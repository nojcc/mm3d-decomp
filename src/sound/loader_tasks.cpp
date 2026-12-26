/* RVCT 4.1 b1049 matched TU. */
/* What the loading thread does for a stream (include/sound/loader.h): waiting for the tasks and closing the file, and
 * the two tasks, which read and then tell the sound thread with a command whether they could. The names are
 * placeholders. Written from the game's code. */
#include "sound/loader.h"

static inline void Free(Unk63B6C0FreeList* freeList, Unk5D69CCTask* task) {
    if (task != NULL) {
        task->vfunc_00();
        freeList->Push(task);
    }
}

#ifdef NON_MATCHING
// 2 words off: the game takes the list's address before the node's for the Remove. The same with the task's node taken
// from the position, and with the position stepped by itself.
void Unk5D6350::FUN_005d69cc() {
    typedef SoundList<Unk5D69CCTask, 0x48>::Iterator Iterator;

    FUN_0017a82c(&event);
    for (Iterator it = tasks.list.head.next; it != Iterator(&tasks.list.head);) {
        Iterator cur = it++;
        Unk5D69CCTask* task = cur.Get();

        FUN_0017a82c(&task->event);
        tasks.Remove(task);
        Free(&freeList, task);
    }
    if (file != NULL) {
        file->vfunc_38();
        file = NULL;
    }
}
#endif

void Unk63B4F8::vfunc_08() {
    Unk5D6350* loader = this->loader;
    Unk5D6BF8Args args;

    args.unk_0 = unk_1C;
    args.unk_4 = unk_3C;
    args.unk_8 = unk_40;
    if (!loader->unk_55) {
        SoundCommandList* list = FUN_0017d1e0();
        SoundCommand42* command = NewSoundCommand<SoundCommand42>(list);
        bool ok;

        command->id = 42;
        switch (loader->kind) {
            case 0:
                ok = loader->FUN_005d6bf8(command, args);
                break;
            case 1:
                ok = loader->FUN_005d7370(command, args);
                break;
            default:
                ok = false;
                break;
        }
        command->ok = ok;
        command->unk_10 = loader->unk_10;
        FUN_0017d1bc(list, command);
        FUN_00166600(list, 1);
    }
}

void Unk63B50C::vfunc_08() {
    Unk5D6350* loader = this->loader;
    SoundCommandList* list = FUN_0017d1e0();
    SoundCommand41* command = NewSoundCommand<SoundCommand41>(list);
    bool ok;

    command->id = 41;
    switch (loader->kind) {
        case 0:
            ok = loader->FUN_005d6350(command);
            break;
        case 1:
            ok = loader->FUN_005d674c(command);
            break;
        default:
            ok = false;
            break;
    }
    command->ok = ok;
    FUN_0017d1bc(list, command);
    FUN_00166600(list, 1);
}
