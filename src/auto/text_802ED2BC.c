// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_802ED2BC {
    /* 0x000 */ u8 pad_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 pad_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
} UnkStruct_802ED2BC;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF80;

void fn_80134FBC(void* arg0, s8 arg1);
void fn_80458658(void* self, u8 arg1);

void fn_802ED2BC(UnkStruct_802ED2BC* self) {
    if (lbl_8053AAF8->unk_0x7E == 0) {
        self->unk_0x230 = 100;
        fn_80134FBC(lbl_8053AAF8, 1);
        fn_80458658(lbl_8053AF80, 1);
    } else {
        self->unk_0x11C = 0;
    }
}
