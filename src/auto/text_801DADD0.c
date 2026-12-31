// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
void fn_801DADD0(s32* actorId) {
    s32 id = *actorId;

    if (id >= 0) {
        void* actor = fn_801F666C(fn_801F856C(), id);

        if (actor != NULL) {
            fn_801F0E34(actor, 0x40005, 0);
        }
    }
}
