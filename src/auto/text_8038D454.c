// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ void* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AD78* lbl_8053AD78;

void fn_80391678(void* self);

void fn_8038D454(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_80391678(lbl_8053AD78->unk_0x114[i]);
    }
}
