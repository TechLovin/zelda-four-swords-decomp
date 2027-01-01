// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_80119628 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 mAlpha;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
} UnkStruct_80119628;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053C798;
extern const f32 lbl_8053C7A0;
extern const f32 lbl_8053C7B0;

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

// Same code as fn_80119958
static inline void reset(UnkStruct_80119628* self) {
    self->unk_0x00 = 0;
    self->unk_0x01 = 0;
    self->unk_0x02 = 0;
    self->unk_0x04 = 0;
    self->unk_0x08 = 0;
    self->unk_0x0C = 0;
    self->mAlpha = lbl_8053C798;
    self->unk_0x18 = lbl_8053C798;
    self->unk_0x1C = 0;
    self->unk_0x20 = 0;
    self->unk_0x24 = 0;
    self->unk_0x28 = 0;
    self->unk_0x10 = 0;
}
