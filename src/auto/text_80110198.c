// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80110198 {
    /* 0x000 */ u8 pad_0x0[0x230];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 pad_0x231[0x2FC - 0x231];
    /* 0x2FC */ s32 unk_0x2FC;
} UnkStruct_80110198;

void fn_8010DF58(UnkStruct_80110198* self);
void fn_8010F7EC(UnkStruct_80110198* self, s32 arg1);
void fn_80110198(UnkStruct_80110198* self) {
    fn_8010DF58(self);
    if (self->unk_0x230 == 0) {
        if (self->unk_0x2FC >= 0x13) {
            fn_8010F7EC(self, 0x21B);
        } else if (self->unk_0x2FC >= 0xF) {
            fn_8010F7EC(self, 0x274);
        } else {
            fn_8010F7EC(self, 0x9B);
        }
    }
}
