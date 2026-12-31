// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
    /* 0x08 */ f32 z;
} Vec3f;

typedef struct UnkEmitter {
    /* 0x00 */ u8 pad_0x00[0xA4];
    /* 0xA4 */ Vec3f mPos;
} UnkEmitter;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053CE00;

f32 fn_802F5E9C(void* self, Vec3f* pos);
