// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013BB18 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x4];
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ u8 unk_0x30[0x9];
    /* 0x39 */ u8 unk_0x39;
} UnkStruct_8013BB18;

void fn_802FF3F0(void* self);
// The callee ignores its argument, but it is passed here.
void fn_8030E150(void* self);
void fn_80158E88(void* self);

void fn_8013BB18(UnkStruct_8013BB18* self) {
    if (self->unk_0x39 == 0) {
        fn_802FF3F0(self->unk_0x20);
        fn_8030E150(self->unk_0x24);
    }
    fn_80158E88(self->unk_0x2C);
}
