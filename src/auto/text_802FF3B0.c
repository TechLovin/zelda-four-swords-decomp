// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ void* unk_0x04;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_802FF3B0 {
    /* 0x0000 */ u8 unk_0x0000[0xE451];
    /* 0xE451 */ u8 unk_0xE451;
} UnkStruct_802FF3B0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_802FA3FC(UnkStruct_802FF3B0* self);

void fn_802FF3B0(UnkStruct_802FF3B0* self) {
    if (self->unk_0xE451 != 0 && lbl_8053AAF8->unk_0x04 != NULL) {
        fn_802FA3FC(self);
    }
}
