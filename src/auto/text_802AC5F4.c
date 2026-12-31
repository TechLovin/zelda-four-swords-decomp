// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x00000[0x131F6];
    /* 0x131F6 */ u8 unk_0x131F6;
    /* 0x131F7 */ u8 unk_0x131F7[0x2];
    /* 0x131F9 */ u8 unk_0x131F9;
} UnkScene;

typedef struct UnkStruct_802AC5F4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f pos;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 params;
    /* 0x094 */ u8 unk_0x094[0x88];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x117];
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_802AC5F4;

extern const s32 lbl_8046C890[4];

UnkScene* fn_802D6A9C(void);
void fn_8023F1D4(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, u8 arg4);

void fn_802AC5F4(UnkStruct_802AC5F4* self) {
    self->unk_0x234 = (self->params >> 8) & 0xF;
    if (fn_802D6A9C()->unk_0x131F6 == 0 || fn_802D6A9C()->unk_0x131F9 == 2) {
        self->unk_0x234 = 0;
    }
    fn_8023F1D4(self->params & 0xF, &self->pos, lbl_8046C890[(self->params >> 4) & 3], self->unk_0x234,
                (self->params >> 12) & 1);
    self->unk_0x11C = 0;
}
