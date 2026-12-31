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

void fn_8044CB08(void* self, s32 index);

// The callee reads its index from r4, which this function passes through.
void fn_8037AD00(void* self, s32 index) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_8044CB08(lbl_8053AF40, index);
    }
}
