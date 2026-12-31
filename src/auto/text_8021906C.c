// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2D8 - 0x24C];
    /* 0x2D8 */ f32 unk_0x2D8;
} UnkActor;

typedef struct UnkStruct_8053AB10_2C {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ u8 unk_0x0C;
} UnkStruct_8053AB10_2C;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x2C];
    /* 0x2C */ UnkStruct_8053AB10_2C* unk_0x2C;
} UnkStruct_8053AB10;

extern void* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FC70;
extern const f32 lbl_8053FC74;

s32 fn_80138A30(void* arg0);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801CE0A4(UnkActor* self, s32 arg1);
void fn_8021B548(UnkActor* self);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, u8 arg3, s8 arg4, s8 arg5, u8 arg6);
void fn_80230BF4(s32 index, s32 value);
Vec3f* fn_8023E724(s32 player); /* the player's position */

static inline void setUnk0C(u8 value) {
    lbl_8053AB10->unk_0x2C->unk_0x0C = value;
}

void fn_8021906C(UnkActor* self, s32 arg1) {
    s32 count;
    s32 i;

    if (self->unk_0x230 & 0x10000) {
        if (self->unk_0x230 & 0x10000) {
            switch (self->mState) {
                case 0:
                case 1:
                    break;
                default:
                    if (lbl_8053FC70 != self->unk_0x2D8 &&
                        fn_801CD950(&self->unk_0x2D8, lbl_8053FC70, lbl_8053FC74) == 0) {
                        count = fn_80138A30(lbl_8053AAF8);
                        for (i = 0; i < count; i++) {
                            fn_80230BF4(i, 1);
                            fn_80230498(i, fn_8023E724(i), 0x3D, 0xFF, -0x80, -0x80, 1);
                        }
                    }
                    break;
            }
            setUnk0C(self->unk_0x2D8);
        }
    }
    fn_801CE0A4(self, arg1);
    fn_8021B548(self);
}
