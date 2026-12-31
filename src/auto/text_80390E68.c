// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_80390E68 {
    /* 0x00 */ u8 pad_0x0[0x28];
    /* 0x28 */ u16 unk_0x28;
    /* 0x2A */ u8 pad_0x2A[0x1E];
    /* 0x48 */ void* unk_0x48;
} UnkStruct_80390E68;

#pragma exceptions on
void fn_80394690(void* self);
void fn_8039499C(void* self, u8 arg1);
void fn_80390E68(UnkStruct_80390E68* self) {
    u8 var = FALSE;
    u16 flags = self->unk_0x28;

    if ((flags >> 1) & 1) {
        if (flags & 0x40) {
            fn_80394690(self->unk_0x48);
        } else {
            if (flags & 0x2000) {
                var = TRUE;
            }
            fn_8039499C(self->unk_0x48, var);
        }
    }
}
