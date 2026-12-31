// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804429B4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04;
} UnkStruct_804429B4;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 pad_0x000[0x245];
    /* 0x245 */ u8 unk_0x245;
} UnkStruct_80529DEC;

extern u8 lbl_804B1A38[];
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_804429B4* lbl_8053ADD8;
extern void* lbl_8053AF80;

u32 fn_80044B94(void);
void fn_804594E4(void* arg0, s32 arg1);

UnkStruct_804429B4* fn_804429B4(UnkStruct_804429B4* self) {
    self->vtable = lbl_804B1A38;
    lbl_8053ADD8 = self;
    self->unk_0x04 = 0;
    if (fn_80044B94() == 0) {
        fn_804594E4(lbl_8053AF80, 0);
        lbl_80529DEC.unk_0x245 = 0;
    } else {
        fn_804594E4(lbl_8053AF80, 1);
        lbl_80529DEC.unk_0x245 = 1;
    }
    return self;
}
