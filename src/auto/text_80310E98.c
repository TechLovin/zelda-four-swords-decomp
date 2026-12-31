// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_80310E98 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x230 - 0x18];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x4];
    /* 0x248 */ Vec3f unk_0x248;
    /* 0x254 */ u8 unk_0x254;
} UnkStruct_80310E98;

extern void* lbl_8053AC98;

void fn_802A3948(void* self, Vec3f* pos, s32 arg2, s32 arg3, u16 arg4);
void fn_801F0E34(void* actor, u32 soundId, s32 arg2);
void fn_8023061C(s32 arg0, s32 arg1);

void fn_80310E98(UnkStruct_80310E98* self) {
    if (self->unk_0x230 == 1) {
        fn_802A3948(lbl_8053AC98, &self->mPos, 0, self->unk_0x4, 0x10);
        fn_801F0E34(self, 0x30076, 0);
        self->unk_0x248.x = self->mPos.x;
        self->unk_0x248.y = self->mPos.y;
        self->unk_0x248.z = self->mPos.z;
        self->unk_0x254 = 0;
        self->unk_0x240 = 90;
        self->unk_0x230 = 2;
    } else if (self->unk_0x230 == 3) {
        fn_8023061C(self->unk_0x234, 0);
        self->unk_0x234 = -1;
        self->unk_0x230 = 0;
    }
}
