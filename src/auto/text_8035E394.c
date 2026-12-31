// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_8035E394 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x4];
    /* 0x238 */ s32 unk_0x238;
} UnkClass_8035E394;

void fn_8035C1C4(UnkClass_8035E394* self, s32 arg1, s32 arg2);

void fn_8035E394(UnkClass_8035E394* self) {
    if (self->unk_0x238 != 0) {
        self->unk_0x230 = 1;
        fn_8035C1C4(self, 0, 0x274);
        self->unk_0x238 = 0;
    }
}
