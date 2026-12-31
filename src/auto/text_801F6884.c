// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F6884 {
    /* 0x0000 */ u8 pad_0x0[0x3041];
    /* 0x3041 */ u8 unk_0x3041;
} UnkStruct_801F6884;

extern void* lbl_8053AD70;

s32 fn_80230224(s32 index, s32 arg1);
void fn_8037AE30(void* self);

void fn_801F6884(UnkStruct_801F6884* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_80230224(i, 0);
    }
    self->unk_0x3041 = 0;
    fn_8037AE30(lbl_8053AD70);
}
