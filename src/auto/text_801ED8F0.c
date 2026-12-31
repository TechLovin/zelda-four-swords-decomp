// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern void* lbl_8053AF80;
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_801ED8F0(u16* timer) {
    if (*timer != 0) {
        if (*timer % 60 == 0) {
            fn_80458880(lbl_8053AF80, 63, -1);
        }
        (*timer)--;
    }
}
