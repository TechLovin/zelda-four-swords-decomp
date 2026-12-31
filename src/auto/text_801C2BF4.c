// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

#pragma cplusplus on

class UnkActorBase {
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
    /* 0x54 */ virtual void unkVirtual_0x54();
    /* 0x58 */ virtual void unkVirtual_0x58();
    /* 0x5C */ virtual void unkVirtual_0x5C();
    /* 0x60 */ virtual void unkVirtual_0x60();
    /* 0x64 */ virtual void unkVirtual_0x64();
    /* 0x68 */ virtual void unkVirtual_0x68();
    /* 0x6C */ virtual void unkVirtual_0x6C();
    /* 0x70 */ virtual void unkVirtual_0x70();
    /* 0x74 */ virtual void unkVirtual_0x74();
    /* 0x78 */ virtual void unkVirtual_0x78();
    /* 0x7C */ virtual void unkVirtual_0x7C();
    /* 0x80 */ virtual void unkVirtual_0x80();
    /* 0x84 */ virtual void unkVirtual_0x84();
};

class Actor801C2BF4 : public UnkActorBase {
public:
    /* 0x004 */ u8 unk_0x004[0x10];
    /* 0x014 */ f32 unk_0x014;
    /* 0x018 */ u8 unk_0x018[0x24];
    /* 0x03C */ f32 mVelocityX;
    /* 0x040 */ f32 mVelocityY;
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x048[0x200];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x8];
    /* 0x254 */ f32 mSpeed;
    /* 0x258 */ u8 unk_0x258[0xE4];
    /* 0x33C */ s16 mAngle;
    /* 0x33E */ u8 unk_0x33E[0xF];
    /* 0x34D */ u8 unk_0x34D;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053EE08;
extern const f32 lbl_8053EE0C;
extern const f32 lbl_8053EE10;
extern const f32 lbl_8053EFB8;

void fn_801C2BF4(Actor801C2BF4* self);
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

void fn_801C2BF4(Actor801C2BF4* self) {
    f32 cos;
    f32 sin;
    f32 speed;
    s32 state = self->mState;

    switch (state) {
    case 6:
    case 20:
    case 30:
        self->mVelocityZ += lbl_8053EFB8;
        return;
    }

    speed = self->mSpeed;
    switch (state) {
    case 32:
        if (self->unk_0x014 <= lbl_8053EE08) {
            self->mVelocityX *= lbl_8053EE0C;
            self->mVelocityY *= lbl_8053EE0C;
        }
        break;
    case 17:
        sin = sinShort(self->mAngle);
        cos = cosShort(self->mAngle);
        self->mVelocityX = sin * self->mSpeed;
        self->mVelocityY = cos * self->mSpeed;
        break;
    default:
        if (state == 28) {
            switch (self->unk_0x34D) {
            case 0:
            case 8:
                speed = lbl_8053EE08;
                break;
            default:
                speed = lbl_8053EE10;
                break;
            }
        }
        sin = sinShort(self->mAngle);
        cos = cosShort(self->mAngle);
        self->mVelocityX = sin * speed;
        self->mVelocityY = cos * speed;
        break;
    }
    self->unkVirtual_0x84();
}
