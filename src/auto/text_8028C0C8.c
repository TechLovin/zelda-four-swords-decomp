// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_80226AE0 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_80226AE0; /* size = 0x8 */

typedef struct UnkStruct_8028C0C8 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ UnkVec2_80226AE0 mPos;
    /* 0x014 */ u8 unk_0x14[0x90 - 0x14];
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
} UnkStruct_8028C0C8;

extern void* lbl_8053AC98;

void fn_8029E928(void* self, const UnkVec2_80226AE0* pos, s32 layer, s32 tile);

void fn_8028C0C8(UnkStruct_8028C0C8* self) {
    self->mPos.x = ((s32)self->mPos.x + 4) / 8 * 8;
    self->mPos.y = ((s32)self->mPos.y + 4) / 8 * 8;
    if ((self->unk_0x90 & 3) == 0) {
        fn_8029E928(lbl_8053AC98, &self->mPos, self->mLayer, 0x20);
    }
    self->unk_0x11C = 0;
}
