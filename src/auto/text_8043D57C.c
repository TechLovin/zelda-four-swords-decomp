// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80536C40 {
    /* 0x00 */ f32 unk_0x00;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
} UnkStruct_80536C40;

typedef struct UnkStruct_8043D57C {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ void* unk_0x04;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 unk_0x0C;
} UnkStruct_8043D57C;

typedef struct UnkStruct_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0x40];
    /* 0x040 */ UnkStruct_8043D57C* unk_0x040;
    /* 0x044 */ u8 unk_0x044[0xC7];
    /* 0x10B */ u8 unk_0x10B;
    /* 0x10C */ u8 unk_0x10C;
} UnkStruct_8053AED0;

extern const f32 lbl_80543C88;
extern const f32 lbl_80543CC4;
extern const f32 lbl_80543CE8;

UnkStruct_80536C40* fn_80095FB4(void*);
