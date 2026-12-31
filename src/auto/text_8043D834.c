// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8043D834 {
    /* 0x000 */ u8 unk_0x000[0x290];
    /* 0x290 */ void* unk_0x290;
    /* 0x294 */ void* unk_0x294;
} UnkStruct_8043D834;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_8041E58C(void* self);
void fn_80425128(void* self);

void fn_8043D834(UnkStruct_8043D834* self) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_8041E58C(self->unk_0x290);
    } else {
        fn_80425128(self->unk_0x294);
    }
}
