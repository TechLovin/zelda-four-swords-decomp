// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80257FF4 {
    /* 0x000 */ u8 unk_0x0[0xB30];
    /* 0xB30 */ s32 unk_0xB30[2]; /* actor ids, -1 = none */
} UnkClass_80257FF4;

void* fn_801F856C(void);              /* actor manager singleton */
void* fn_801F666C(void* self, s32 id); /* finds an actor by id */

void fn_80257FF4(UnkClass_80257FF4* self) {
    s32 id;
    s32 i;

    for (i = 0; i < 2; i++) {
        id = self->unk_0xB30[i];
        if (id >= 0) {
            if (fn_801F666C(fn_801F856C(), id) == NULL) {
                self->unk_0xB30[i] = -1;
            }
        }
    }
}
