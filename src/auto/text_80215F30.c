// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus; // size: 0xC

typedef struct UnkEntry_80215F30 {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ UnkStatus status;
} UnkEntry_80215F30; // size: 0x24

typedef struct UnkStruct_80215F30 {
    /* 0x00 */ s32 count;
    /* 0x04 */ UnkEntry_80215F30 entries[4];
    /* 0x94 */ u8 unk_0x94[0xC];
    /* 0xA0 */ u8 unk_0xA0;
} UnkStruct_80215F30;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801ED458(UnkStatus* status, u8 arg1);

void fn_80215F30(UnkStruct_80215F30* self) {
    s32 i;

    if (lbl_8053AAF8->unk_0x4C != 9 && lbl_8053AAF8->unk_0x4C != 11) {
        self->unk_0xA0 = fn_801CD664(10);
    }

    for (i = 0; i < self->count; i++) {
        fn_801ED458(&self->entries[i].status, self->unk_0xA0);
    }
}
