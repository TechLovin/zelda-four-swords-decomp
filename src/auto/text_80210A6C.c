// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80210A6C {
    /* 0x000 */ u8 unk_0x0[0x2A8];
    /* 0x2A8 */ u8 unk_0x2A8[4]; // size unknown
} UnkStruct_80210A6C;

extern const f32 lbl_8053FAE8; // 128.0f
extern const f32 lbl_8053FAEC;

extern s32 fn_801CD950(void* arg0, f32 arg1, f32 arg2);

BOOL fn_80210A6C(UnkStruct_80210A6C* self) {
    BOOL result = FALSE;

    if (fn_801CD950(self->unk_0x2A8, lbl_8053FAE8, lbl_8053FAEC) == 0) {
        result = TRUE;
    }
    return result;
}
