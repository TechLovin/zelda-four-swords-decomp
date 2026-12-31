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

typedef struct UnkStruct_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0x290];
    /* 0x290 */ void* unk_0x290;
    /* 0x294 */ void* unk_0x294;
} UnkStruct_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_8041E708(void* self, s32 arg1, s32 arg2, u8 arg3);
void fn_80425234(void* self, s32 arg1, s32 arg2, u8 arg3);

void fn_8043D874(UnkStruct_8053AED0* self, s32 arg1, s32 arg2, u8 arg3) {
    if (lbl_8053AAF8->unk_0x7F) {
        fn_8041E708(self->unk_0x290, arg1, arg2, arg3);
    } else {
        fn_80425234(self->unk_0x294, arg1, arg2, arg3);
    }
}
