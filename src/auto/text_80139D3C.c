// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80139D3C {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_80139D3C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x39];
    /* 0x39 */ u8 unk_0x39;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

void fn_8016DB60(void* self);

void fn_80139D3C(UnkStruct_80139D3C* self) {
    if (lbl_8053AB10->unk_0x39 == 0) {
        fn_8016DB60(self->unk_0x24);
    }
}
