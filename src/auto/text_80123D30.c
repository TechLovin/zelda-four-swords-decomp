// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80123D30 {
    /* 0x000 */ u8 pad_0x0[0x108];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x360 - 0x10C];
    /* 0x360 */ s32 unk_0x360;
} UnkStruct_80123D30;

typedef struct UnkStruct_8053AAF8 UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

extern s32 fn_80138A30(UnkStruct_8053AAF8* arg0);

void fn_80123D30(UnkStruct_80123D30* self) {
    if (fn_80138A30(lbl_8053AAF8) == 1) {
        self->unk_0x360 = 1;
    } else {
        self->unk_0x360 = 4;
    }
    self->unk_0x108 = self->unk_0x360 * 4;
}
