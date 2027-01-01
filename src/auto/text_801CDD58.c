// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern const f32 lbl_8053EFC4; /* 0.0f */

#pragma cplusplus on
/* The actor base class of text_801CE32C.c */
class UnkActor {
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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54(); /* first update */
    /* 0x58 */ virtual void unkVirtual_0x58(); /* before the update */
    /* 0x5C */ virtual bool unkVirtual_0x5C();
    /* 0x60 */ virtual bool unkVirtual_0x60();
    /* 0x64 */ virtual bool unkVirtual_0x64();
    /* 0x68 */ virtual bool unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C(); /* unkVirtual_0x5C returned true */
    /* 0x70 */ virtual void unkVirtual_0x70(); /* unkVirtual_0x60 returned true */
    /* 0x74 */ virtual void unkVirtual_0x74(); /* unk_0xD8 reached 0 */
    /* 0x78 */ virtual void unkVirtual_0x78(); /* health reached 0 */
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
    /* 0x88 */ virtual void unkVirtual_0x88();
    /* 0x8C */ virtual void unkVirtual_0x8C();
    /* 0x90 */ virtual void unkVirtual_0x90(s32 arg0);
    /* 0x94 */ virtual void unkVirtual_0x94();
    /* 0x98 */ virtual void unkVirtual_0x98();
    /* 0x9C */ virtual void unkVirtual_0x9C(bool arg0);
    /* 0xA0 */ virtual void unkVirtual_0xA0();

    bool isBusy() const { return (mFlags & 7) != 0; }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0xD8 - 0x48];
    /* 0x0D8 */ s32 unk_0x0D8; /* timer */
    /* 0x0DC */ u8 unk_0x0DC[0xF8 - 0xDC];
    /* 0x0F8 */ s32 unk_0x0F8;
    /* 0x0FC */ u8 unk_0x0FC[0x108 - 0xFC];
    /* 0x108 */ s32 mHealth;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ Vec3f mPrevVelocity;
    /* 0x240 */ bool unk_0x240; /* result of unkVirtual_0x68 */
    /* 0x241 */ u8 unk_0x241[0x3];
    /* 0x244 */ s32 mFixedHealth; /* with flag 0x200 */
};

extern "C" {
u8 fn_801CD2F8(s32 layer);
s32 fn_801F3D94(UnkActor* self, bool arg1);
}
#pragma cplusplus reset
