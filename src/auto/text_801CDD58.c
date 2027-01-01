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
    /* 0x5C */ virtual u8 unkVirtual_0x5C();
    /* 0x60 */ virtual u8 unkVirtual_0x60();
    /* 0x64 */ virtual u8 unkVirtual_0x64();
    /* 0x68 */ virtual u8 unkVirtual_0x68();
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
    /* 0x9C */ virtual void unkVirtual_0x9C(s32 arg0);
    /* 0xA0 */ virtual void unkVirtual_0xA0();

    BOOL isBusy() const { return (mFlags & 7) ? TRUE : FALSE; }
    BOOL isFlag(u32 flag) const { return (mFlags & flag) != 0; }
    void onFlag(u32 flag) { mFlags |= flag; }

    u8 isMovable() const {
        u8 result = TRUE;
        if (isFlag(0x80)) {
            result = FALSE;
        }
        return result;
    }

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
    /* 0x240 */ u8 unk_0x240; /* result of unkVirtual_0x68 */
    /* 0x241 */ u8 unk_0x241[0x3];
    /* 0x244 */ s32 mFixedHealth; /* with flag 0x200 */
};

extern "C" {
u8 fn_801CD2F8(s32 layer);
s32 fn_801F3D94(UnkActor* self, s32 arg1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801CDD58(UnkActor* self) {
    s32 prevTimer;
    u8 result;
    u8 isMovable;

    if (!self->isFlag(0x400)) {
        self->onFlag(0x400);
        self->unkVirtual_0x54();
    }

    isMovable = TRUE;
    self->mFlags &= ~0x1F;
    self->unk_0x240 = FALSE;
    if (self->isFlag(0x80)) {
        isMovable = FALSE;
    }
    self->mPrevVelocity.x = self->mVelocity.x;
    self->mPrevVelocity.y = self->mVelocity.y;
    self->mPrevVelocity.z = self->mVelocity.z;
    if (self->isFlag(0x200)) {
        self->mHealth = self->mFixedHealth;
    }
    self->unkVirtual_0x58();

    prevTimer = self->unk_0x0D8;
    if (fn_801F3D94(self, isMovable)) {
        self->onFlag(1);
    } else if (self->unkVirtual_0x5C()) {
        self->onFlag(2);
        self->unkVirtual_0x6C();
    } else if (self->unkVirtual_0x60()) {
        self->onFlag(4);
        self->unkVirtual_0x70();
    }

    if (!isMovable && self->unk_0x0D8 > 0 && self->unk_0x0F8 == 2 && self->mVelocity.z > 0.0f) {
        self->mVelocity.z = 0.0f;
    }
    if (self->isFlag(0x200)) {
        self->mHealth = self->mFixedHealth;
    }
    if (prevTimer == 1 && self->unk_0x0D8 == 0) {
        self->unkVirtual_0x74();
    }
    if (!self->isFlag(0x800) && self->mHealth <= 0) {
        self->onFlag(0x800);
        self->unkVirtual_0x78();
    }
    self->unkVirtual_0x98();

    result = self->unkVirtual_0x64();
    if (self->isBusy() == false && !self->isFlag(0x100)) {
        self->unk_0x240 = self->unkVirtual_0x68();
    }
    self->unkVirtual_0x9C(result);
    if (!fn_801CD2F8(self->mLayer)) {
        self->unkVirtual_0xA0();
    }
}
#pragma cplusplus reset
