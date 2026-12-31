// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_803B89D8 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x234 - 0x94];
    /* 0x234 */ u32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C;
} UnkActor_803B89D8;

#pragma cplusplus on

/* JUtility::TColor */
struct GXColor {
    /* 0x00 */ u8 r;
    /* 0x01 */ u8 g;
    /* 0x02 */ u8 b;
    /* 0x03 */ u8 a;
};

struct JUTColor : public GXColor {
    JUTColor() { set(0xFFFFFFFF); }
    JUTColor(u32 color) { set(color); }

    void set(u32 color) { *(u32*)&r = color; }
};

extern "C" s32 fn_8037F2FC(u32 arg0, s32 arg1, u8 arg2, JUTColor color, f32 x, f32 y, f32 scaleX, f32 scaleY);

extern "C" void fn_803B89D8(UnkActor_803B89D8* self) {
    self->unk_0x234 = self->mParams & 0xFFFF;
    self->unk_0x23C = self->mParams >> 28;
    self->unk_0x238 = (self->mParams >> 16) & 0xFFF;
    fn_8037F2FC(self->unk_0x234, self->unk_0x238, self->unk_0x23C, JUTColor(0xFF0000FF), self->mPos.x, self->mPos.y, self->mPos.z,
                self->mPos.z);
}

#pragma cplusplus reset
