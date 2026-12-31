// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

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
    /* 0x30 */ virtual void unkVirtual_0x30(s32 arg0, s32 arg1);

    /* 0x004 */ u8 unk_0x4[0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x90 - 0x18];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mFlag; /* flag that has to be set first, 0 for none */
    /* 0x238 */ u8 unk_0x238[0x23C - 0x238];
    /* 0x23C */ s32 mDuration;
    /* 0x240 */ s32 mTimer;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
};

extern "C" {
void* fn_802D6A9C(void);
u8 fn_802D800C(void* self, s32 flag);
u8 fn_8030C210(void* self, const Vec3f* pos);
u8 fn_8030C2A8(void* self, const Vec3f* pos);

extern UnkStruct_8053AB10* lbl_8053AB10;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802C9558(UnkActor* self) {
    switch (self->mState) {
    case 0: {
        s32 flag = self->mFlag;
        if (flag == 0 || fn_802D800C(fn_802D6A9C(), flag)) {
            fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
            if (fn_8030C2A8(lbl_8053AB10->unk_0x24, &self->mPos) == 1) {
                if (self->mParams >> 27 != 0) {
                    self->unkVirtual_0x30(0xFF, 1);
                }
                self->mState = 1;
                self->mTimer = self->mDuration;
            }
        }
        break;
    }
    case 1:
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        if (self->mTimer == 0) {
            self->unk_0x11C = 0;
        } else {
            self->mTimer--;
        }
        break;
    case 2: {
        s32 flag = self->mFlag;
        if (flag == 0 || fn_802D800C(fn_802D6A9C(), flag)) {
            fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
            if (fn_8030C2A8(lbl_8053AB10->unk_0x24, &self->mPos) == 1) {
                if (self->mParams >> 27 != 0) {
                    self->unkVirtual_0x30(0xFF, 1);
                }
            }
        }
        break;
    }
    }
}
#pragma cplusplus reset
