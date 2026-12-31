// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_8030FDD8 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 pad_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x180];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x9C];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 pad_0x23C[0x4];
    /* 0x240 */ s32 unk_0x240; /* sprite index */
    /* 0x244 */ u8 pad_0x244[0x44];
    /* 0x288 */ u8 unk_0x288;
} UnkActor_8030FDD8;

extern const char lbl_80471420[];
extern const f32 lbl_8054177C;

void fn_801F06F0(UnkActor_8030FDD8* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);
void fn_80307AC8(s32 arg0, s32 arg1, Vec3f* pos, s32 arg3, s32 arg4, s32 arg5, s32 arg6);

static inline s32 getSpriteIndex(s32 index, s32 offset) {
    index = offset + index;
    return index;
}

void fn_8030FDD8(UnkActor_8030FDD8* self) {
    s32 index;
    s32 offset;

    if (self->unk_0x288) {
        fn_801F06F0(self, lbl_80471420, self->unk_0x240 + 0x12C, lbl_8054177C, lbl_8054177C, NULL, 0);
        fn_80307AC8(self->unk_0x198, self->unk_0x4, &self->mPos, self->unk_0x240 + 0x12C, 0, 0, -1);
    } else {
        offset = self->unk_0x238 * 2;
        index = offset + self->unk_0x240;
        fn_801F06F0(self, lbl_80471420, index + 0xEC, lbl_8054177C, lbl_8054177C, NULL, 0);
        offset = self->unk_0x238 * 2;
        index = offset + self->unk_0x240;
        fn_80307AC8(self->unk_0x198, self->unk_0x4, &self->mPos, index + 0xEC, 0, 0, -1);
    }
}
