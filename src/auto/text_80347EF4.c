// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80347EF4 UnkStruct_80347EF4;

typedef struct UnkVtable_80347EF4 {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u8 (*unk_0x34)(UnkStruct_80347EF4* self);
} UnkVtable_80347EF4;

struct UnkStruct_80347EF4 {
    /* 0x000 */ UnkVtable_80347EF4* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ s32 mState;
};

void* fn_802D6A9C(void);
u8 fn_802DCD0C(void* scene);
void fn_8022ADE4(void);
void fn_8022ADCC(void);
void fn_801F3668(UnkStruct_80347EF4* self);
