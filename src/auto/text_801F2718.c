// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F2718 {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkStruct_801F2718;

extern const f32 lbl_8053F748;

s32 fn_801F8108(UnkStruct_801F2718* self, f32 arg1, u32 arg2, s32 arg3);

s32 fn_801F2718(UnkStruct_801F2718* self, u32 arg1) {
    return fn_801F8108(self, lbl_8053F748, arg1, self->unk_0x198);
}
