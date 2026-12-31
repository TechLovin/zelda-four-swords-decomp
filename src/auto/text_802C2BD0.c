// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkStruct_802C2BD0 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ f32 unk_0x230;
    /* 0x234 */ f32 unk_0x234;
    /* 0x238 */ u32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x74];
    /* 0x2B0 */ u8 unk_0x2B0;
} UnkStruct_802C2BD0;

void* fn_802D6A9C(void);
void fn_802D6C10(void* self, Vec2f pos, u32 id);

void fn_802C2BD0(UnkStruct_802C2BD0* self) {
    Vec2f pos;
    u32 id;

    self->unk_0x2B0 = 1;
    pos.x = self->unk_0x230;
    pos.y = self->unk_0x234;
    id = self->unk_0x238;
    fn_802D6C10(fn_802D6A9C(), pos, id);
}
