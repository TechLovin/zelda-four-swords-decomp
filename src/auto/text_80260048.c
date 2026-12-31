// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80260048 {
    /* 0x000 */ u8 unk_0x0[0xD70];
    /* 0xD70 */ s32 unk_0xD70;
} UnkClass_80260048;

u8 fn_80270A8C(UnkClass_80260048* self);
void fn_80248FF0(UnkClass_80260048* self);

BOOL fn_80260048(UnkClass_80260048* self, s32 arg1) {
    if (!fn_80270A8C(self)) {
        return FALSE;
    }
    self->unk_0xD70 = arg1;
    fn_80248FF0(self);
    return TRUE;
}
