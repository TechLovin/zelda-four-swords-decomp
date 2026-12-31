// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkStruct_80391678 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ u8* unk_0x04;
} UnkStruct_80391678;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ u8* unk_0x08;
    /* 0x00C */ u8 unk_0x0C[0xD8];
    /* 0x0E4 */ u8 unk_0xE4;
    /* 0x0E5 */ u8 unk_0xE5[0xB];
    /* 0x0F0 */ s16 unk_0xF0[4];
    /* 0x0F8 */ s32 unk_0xF8;
    /* 0x0FC */ s32 unk_0xFC[4];
    /* 0x10C */ u8 unk_0x10C[0x8];
    /* 0x114 */ UnkStruct_80391678* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AD78* lbl_8053AD78;

void fn_80391678(UnkStruct_80391678* self);

void fn_8038D870(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_80391678(lbl_8053AD78->unk_0x114[i]);
        lbl_8053AD78->unk_0x114[i]->unk_0x04 = lbl_8053AD78->unk_0x08;
        lbl_8053AD78->unk_0xFC[i] = -1;
        lbl_8053AD78->unk_0xF0[i] = 0;
    }
    lbl_8053AD78->unk_0xF8 = 0;
    lbl_8053AD78->unk_0xE4 = 0;
}
