// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor_801D3CBC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x198 - 0x9C];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248; /* state */
    /* 0x24C */ u8 unk_0x24C[0x348 - 0x24C];
    /* 0x348 */ s32 unk_0x348; /* sprite frame */
    /* 0x34C */ u8 unk_0x34C[0x524 - 0x34C];
    /* 0x524 */ u32 unk_0x524;
} UnkActor_801D3CBC;

void fn_801CD150(const Vec3f* src, Vec3f* dst);
u8 fn_801CD2F8(s32 index);
void fn_801D3DAC(UnkActor_801D3CBC* self, s32 frame);
void fn_801D41B8(UnkActor_801D3CBC* self);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

void fn_801D3CBC(UnkActor_801D3CBC* self) {
    s32 frame;

    switch (self->unk_0x248) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 13:
            return;
        case 23:
            if (self->unk_0x524 & 0x200) {
                fn_801D41B8(self);
            }
            return;
    }

    frame = self->unk_0x348;
    switch (self->unk_0x248) {
        case 24:
        case 25:
        case 26:
            frame = self->unk_0x098 + 0x3C;
            break;
    }
    fn_801D3DAC(self, frame);

    if ((self->unk_0x230 & 0x10000) && !fn_801CD2F8(self->unk_0x004)) {
        Vec3f pos;
        fn_801CD150(&self->mPos, &pos);
        fn_803075AC(self->unk_0x198, 8, &pos, 0x176, 0, 2, -1, 0, 0, 0);
    }
}
