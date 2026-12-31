// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_802BC930 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 pad_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x180];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0xA4];
    /* 0x240 */ s32 mState;
    /* 0x244 */ u8 pad_0x244[0x3C];
    /* 0x280 */ s32 unk_0x280;
} UnkActor_802BC930;

extern const char lbl_8046D430[]; /* "enemy_both2_sob.bin" */
extern const f32 lbl_80540BB8;    /* 1.0f */

void fn_801F06F0(UnkActor_802BC930* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
s32 fn_803075AC(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, u8 arg4, s32 arg5, s32 arg6, u8 arg7, u8 arg8, u8 arg9);

void fn_802BC930(UnkActor_802BC930* self) {
    if (self->mState != 6) {
        s32 layer = self->unk_0x4;

        if (layer >= 8) {
            fn_803075AC(self->unk_0x198, layer, &self->mPos, (self->unk_0x280 >> 1) + 0x109, 0, 2, -1, 0, 0, 0);
        }
    } else {
        fn_801F06F0(self, lbl_8046D430, 0x18E, lbl_80540BB8, lbl_80540BB8, NULL, 0);
        fn_803075AC(self->unk_0x198, self->unk_0x4, &self->mPos, 0x18E, 0, 2, -1, 0, 0, 0);
    }
}
