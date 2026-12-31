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

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AF40;

u8 fn_8044CB00(void* self);

u8 fn_8037ACC4(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return fn_8044CB00(lbl_8053AF40);
    }
    return 0;
}
