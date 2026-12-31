// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStatus {
    /* 0x0 */ u8 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ u8 unk_0x8;
    /* 0x9 */ u8 unk_0x9;
} UnkStatus; // size: 0xC

typedef struct UnkEntry_8021600C {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ UnkStatus status;
} UnkEntry_8021600C; // size: 0x24

typedef struct UnkStruct_8021600C {
    /* 0x0 */ s32 count;
    /* 0x4 */ UnkEntry_8021600C entries[1]; // variable length
} UnkStruct_8021600C;

void fn_801ED798(UnkStatus* status);

void fn_8021600C(UnkStruct_8021600C* self) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        fn_801ED798(&self->entries[i].status);
    }
}
