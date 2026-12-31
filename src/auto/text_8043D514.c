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

typedef struct UnkStruct_8043D514 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ void* unk_0x04;
} UnkStruct_8043D514;

typedef struct UnkStruct_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0x64];
    /* 0x064 */ UnkStruct_8043D514* unk_0x064;
    /* 0x068 */ u8 unk_0x068[0xA3];
    /* 0x10B */ u8 unk_0x10B;
    /* 0x10C */ u8 unk_0x10C;
} UnkStruct_8053AED0;

extern const f32 lbl_80543C88;
extern const f32 lbl_80543CC4;
extern const f32 lbl_80543CC8;
extern const f32 lbl_80543CE8;
extern const f32 lbl_80543CEC;

UnkStruct_80536C40* fn_80095FB4(void*);

f32 fn_8043D514(UnkStruct_8053AED0* self) {
    f32 result = lbl_80543C88;

    if (self->unk_0x10B && self->unk_0x10C == 1) {
        UnkStruct_80536C40* bounds = fn_80095FB4(self->unk_0x064->unk_0x04);
        result = lbl_80543CE8 * (lbl_80543CEC - (bounds->unk_0x04 - lbl_80543CC8)) / lbl_80543CC4;
    }
    return result;
}
