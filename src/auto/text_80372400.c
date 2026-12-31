// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor_80372400 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x294 - 0x18];
    /* 0x294 */ Vec3f unk_0x294[4];
    /* 0x2C4 */ u8 unk_0x2C4[0x324 - 0x2C4];
    /* 0x324 */ Vec3f unk_0x324;
    /* 0x330 */ u8 unk_0x330[0x350 - 0x330];
    /* 0x350 */ s32 unk_0x350[4];
    /* 0x360 */ u8 unk_0x360[0x364 - 0x360];
    /* 0x364 */ s32 unk_0x364;
    /* 0x368 */ s32 unk_0x368;
    /* 0x36C */ u8 unk_0x36C[0x370 - 0x36C];
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ u8 unk_0x374[0x399 - 0x374];
    /* 0x399 */ u8 unk_0x399;
} UnkActor_80372400;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

/* The original file's .rodata, addressed from its start. */
typedef struct UnkRodata_80474ED0 {
    /* 0x00 */ s32 unk_0x00[4];
    /* 0x10 */ u8 unk_0x10[0x9C - 0x10];
    /* 0x9C */ char unk_0x9C[0xB0 - 0x9C];
    /* 0xB0 */ char unk_0xB0[1];
} UnkRodata_80474ED0;

extern const UnkRodata_80474ED0 lbl_80474ED0;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern f32 lbl_80542E38; /* 1.0f */

void fn_801F06F0(UnkActor_80372400* self, const char* fileName, s32 index, f32 scaleX, f32 scaleY, void* params, s32 arg6);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma push
#pragma optimize_for_size on
void fn_80372400(UnkActor_80372400* self) {
    Vec3f pos;
    s32 i;

    if (lbl_8053AAF8->unk_0x7E == 0) {
        Vec3f_copy(&pos, &self->mPos);
        for (i = 0; i < 4; i++) {
            Vec3f_copy(&self->mPos, &self->unk_0x294[i]);
            fn_801F06F0(self, lbl_80474ED0.unk_0x9C, self->unk_0x350[i] + lbl_80474ED0.unk_0x00[self->unk_0x364], lbl_80542E38, lbl_80542E38, NULL, 7);
        }
        if (self->unk_0x399 == 0) {
            Vec3f_copy(&self->mPos, &pos);
            return;
        }
        Vec3f_copy(&self->mPos, &self->unk_0x324);
        fn_801F06F0(self, lbl_80474ED0.unk_0xB0, self->unk_0x368 + self->unk_0x370, lbl_80542E38, lbl_80542E38, NULL, 7);
        Vec3f_copy(&self->mPos, &pos);
    }
}
