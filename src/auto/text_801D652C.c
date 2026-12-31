// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

extern void* lbl_8053AF80;

// Passes its second argument through to fn_800256C8.
void fn_80458F9C(void* self, u32 arg1);

void fn_801D652C(void) {
    fn_80458F9C(lbl_8053AF80, 60);
}
