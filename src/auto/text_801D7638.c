// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801D7638 {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor_801D7638;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);

void fn_801D7638(s32* ids) {
    s32 id;
    s32 i;

    for (i = 0; i < 16; i++) {
        id = ids[i];
        if (id >= 0) {
            UnkActor_801D7638* actor = fn_801F666C(fn_801F856C(), id);

            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
        }
    }
}
