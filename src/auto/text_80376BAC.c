// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
#pragma exceptions on

typedef struct UnkRect {
    /* 0x00 */ f32 left;
    /* 0x04 */ f32 top;
    /* 0x08 */ f32 right;
    /* 0x0C */ f32 bottom;
} UnkRect; // size: 0x10

class UnkActor_80376BAC {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 unkVirtual_0x34();

    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 unk_0x230;
};

extern "C" {
void fn_80239914(UnkRect* rect, s32 arg1, s32 arg2);
}

extern "C" void fn_80376BAC(UnkActor_80376BAC* self) {
    UnkRect rect;

    if (self->unk_0x230 == 0 || self->unkVirtual_0x34()) {
        rect.left = self->unk_0x060.left;
        rect.top = self->unk_0x060.top;
        rect.right = self->unk_0x060.right;
        rect.bottom = self->unk_0x060.bottom;
        rect.left += self->mPosX;
        rect.top += self->mPosY;
        rect.right += self->mPosX;
        rect.bottom += self->mPosY;
        fn_80239914(&rect, self->unk_0x004, self->unk_0x198);
    }
}
