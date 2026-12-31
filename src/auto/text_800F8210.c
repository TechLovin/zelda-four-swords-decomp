// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkClass_800F8210 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x0D */ u8 mType;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s16 unk_0x14;
    /* 0x16 */ u8 unk_0x16;
} UnkClass_800F8210;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053BFAC;
extern const f32 lbl_8053BFC0; /* 0.3f */
extern const f32 lbl_8053BFC4;
extern const f32 lbl_8053BFC8;
extern const f32 lbl_8053BFCC;

void fn_802F601C(void* self, Vec3f* pos, s32 type, Vec3f* direction, f32 arg4, f32 arg5);

void fn_800F8210(UnkClass_800F8210* __restrict self, s32 layer, const Vec3f* __restrict pos, u8 type) {
    f32 strength;

    self->mPos.x = pos->x;
    self->mPos.y = pos->y;
    self->mPos.z = pos->z;
    self->unk_0x0C = 1;
    self->unk_0x10 = lbl_8053BFAC;
    self->unk_0x14 = 0;
    self->unk_0x16 = 0;
    self->mType = type;

    switch (self->mType) {
        case 0:
            strength = lbl_8053BFC0;
            break;
        case 1:
            strength = lbl_8053BFC4;
            break;
        case 2:
            strength = lbl_8053BFC8;
            break;
        default:
            strength = lbl_8053BFC0;
            break;
    }
    if (layer < 8) {
        fn_802F601C(lbl_8053AB10->unk_0x20, &self->mPos, 2, 0, strength, lbl_8053BFCC);
    }
}
#pragma cplusplus reset
