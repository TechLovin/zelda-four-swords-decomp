// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
extern const f32 lbl_8053F044;
extern BOOL fn_800C3638(void* self, f32 frame);
BOOL fn_801D217C(void* self) {
    BOOL result = FALSE;
    if (*((u8*)self + 0x28) == 2 && fn_800C3638((u8*)self + 0x24, (f32)*(s32*)((u8*)self + 0xC) - lbl_8053F044)) {
        result = TRUE;
    }
    return result;
}
