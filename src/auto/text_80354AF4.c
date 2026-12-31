// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80354AF4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ s32 unk_0x230; // frame counter
} UnkStruct_80354AF4;

void fn_801F3668(UnkStruct_80354AF4* self);

void fn_80354AF4(UnkStruct_80354AF4* self) {
    if (self->unk_0x230 >= 50) {
        fn_801F3668(self);
    } else {
        self->unk_0x230++;
    }
}
