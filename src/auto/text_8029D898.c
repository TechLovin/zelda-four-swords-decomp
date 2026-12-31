// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_802D6A9C {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ s32 unk_0x34;
} UnkStruct_802D6A9C;

extern void* lbl_8053AAF8;

UnkStruct_802D6A9C* fn_802D6A9C(void);
void fn_802D7970(UnkStruct_802D6A9C* self, s32 arg1);
void fn_80138B7C(void* arg0);

void fn_8029D898(void* self, s32 arg1) {
    s32 previous = fn_802D6A9C()->unk_0x34;

    fn_802D7970(fn_802D6A9C(), arg1);
    fn_80138B7C(lbl_8053AAF8);
    fn_802D7970(fn_802D6A9C(), previous);
}
