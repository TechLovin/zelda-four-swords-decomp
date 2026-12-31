// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8025AA8C {
    /* 0x0000 */ u8 unk_0x0[0x11F8];
    /* 0x11F8 */ s32 unk_0x11F8; /* -1 when unset */
} UnkStruct_8025AA8C;

u8 fn_80251AEC(UnkStruct_8025AA8C* self, s32 arg1);

BOOL fn_8025AA8C(UnkStruct_8025AA8C* self, s32 arg1) {
    if (self->unk_0x11F8 >= 0) {
        return FALSE;
    }
    if (fn_80251AEC(self, 0x42)) {
        self->unk_0x11F8 = arg1;
        return TRUE;
    }
    return FALSE;
}
