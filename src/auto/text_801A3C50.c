// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

struct Vec3f {
    f32 x;
    f32 y;
    f32 z;

    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    void copy(const Vec3f& src) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&src.x;
        f32 srcZ = src.z;

        *(__vec2x32float__*)&x = xy;
        z = srcZ;
    }
};

class UnkActor {
public:
    virtual void unkVirtual_0x08();
    virtual void unkVirtual_0x0C();
    virtual void unkVirtual_0x10();
    virtual void unkVirtual_0x14();
    virtual void unkVirtual_0x18();
    virtual void unkVirtual_0x1C();
    virtual void unkVirtual_0x20();
    virtual void unkVirtual_0x24();
    virtual void unkVirtual_0x28();
    virtual void unkVirtual_0x2C();
    virtual void unkVirtual_0x30();
    virtual void unkVirtual_0x34();
    virtual void unkVirtual_0x38();
    virtual void unkVirtual_0x3C();
    virtual void unkVirtual_0x40();
    virtual void unkVirtual_0x44();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x48 - 0x8];
    /* 0x048 */ Vec3f unk_0x048;
    /* 0x054 */ u8 unk_0x054[0xA0 - 0x54];
    /* 0x0A0 */ s32 unk_0x0A0;
    /* 0x0A4 */ s32 unk_0x0A4;
    /* 0x0A8 */ s32 unk_0x0A8;
    /* 0x0AC */ u8 unk_0x0AC[0xD8 - 0xAC];
    /* 0x0D8 */ s32 unk_0x0D8;
    /* 0x0DC */ s32 unk_0x0DC;
    /* 0x0E0 */ u8 unk_0x0E0[0x108 - 0xE0];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ s32 unk_0x10C;
};

extern "C" {
extern s32 lbl_8053A100;
extern const f32 lbl_8053E5C8;
extern const f32 lbl_8053E5CC;

void fn_801F4694(UnkActor* self);
void fn_801A3C50(UnkActor* self, s32 arg1);
}
