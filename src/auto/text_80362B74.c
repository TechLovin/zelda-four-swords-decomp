// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80362B74 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24C];
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ u8 unk_0x268[0x4];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ u8 unk_0x270[0xC];
    /* 0x27C */ Vec3f unk_0x27C[3];
    /* 0x2A0 */ u8 unk_0x2A0[0x48];
    /* 0x2E8 */ s32 unk_0x2E8[3];
} UnkActor_80362B74;

extern const char lbl_80474BFC[];
extern f32 lbl_80542B10;

void fn_801F06F0(UnkActor_80362B74* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma push
#pragma optimization_level 2
void fn_80362B74(UnkActor_80362B74* self) {
    Vec3f pos;
    s32 i;

    fn_801F06F0(self, lbl_80474BFC, self->unk_0x26C + self->unk_0x264, lbl_80542B10, lbl_80542B10, NULL, 7);
    Vec3f_copy(&pos, &self->mPos);
    for (i = 0; i < 3; i++) {
        Vec3f_copy(&self->mPos, &self->unk_0x27C[i]);
        fn_801F06F0(self, lbl_80474BFC, self->unk_0x2E8[i] + self->unk_0x264, lbl_80542B10, lbl_80542B10, NULL, 7);
    }
    Vec3f_copy(&self->mPos, &pos);
}
#pragma pop
