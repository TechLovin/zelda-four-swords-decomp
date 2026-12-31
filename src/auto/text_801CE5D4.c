// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

extern const f32 lbl_8053EFC4; /* 0.0f */

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

UnkScene* fn_802D6A9C(void);

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on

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

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x08[0x14 - 0x08];
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x18[0x20 - 0x18];
    /* 0x020 */ f32 unk_0x20;
    /* 0x024 */ u8 unk_0x24[0x44 - 0x24];
    /* 0x044 */ f32 mVelocityZ;
    /* 0x048 */ u8 unk_0x48[0x230 - 0x48];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x23C - 0x234];
    /* 0x23C */ f32 unk_0x23C;
};

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_801CE5D4(UnkActor* self) {
    if (self->unk_0x230 & 7) {
        self->mPosZ = self->unk_0x20;
        self->mVelocityZ = self->unk_0x23C;
        self->unkVirtual_0x84();

        self->mPosZ += self->mVelocityZ;
        if (self->mPosZ <= lbl_8053EFC4) {
            s32 layer = self->mLayer;

            if (UnkScene_getUnk131DF(fn_802D6A9C(), layer) != 0) {
                self->unkVirtual_0x80();
            } else {
                self->mPosZ = lbl_8053EFC4;
                self->mVelocityZ = lbl_8053EFC4;
            }
        }
    }
}
#pragma cplusplus reset
