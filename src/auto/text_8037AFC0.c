// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[3];
    /* 0x83 */ u8 unk_0x83;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8037AFC0 {
    /* 0x0 */ u8 unk_0x0[4];
    /* 0x4 */ void* unk_0x4;
    /* 0x8 */ void* unk_0x8;
} UnkStruct_8037AFC0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80452350(void* self);
void fn_80454A6C(void* self);

void fn_8037AFC0(UnkStruct_8037AFC0* self) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_80452350(self->unk_0x4);
    } else {
        fn_80454A6C(self->unk_0x8);
    }
}
