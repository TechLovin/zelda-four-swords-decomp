// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma pack(4)
typedef struct UnkStruct_80105654 {
    u8 unk_0x000[0x4];
    s32 unk_0x004;
    u8 unk_0x008[0x4];
    union {
        Vec3f mPos; // 0x00C
        __vec2x32float__ mPosXY;
    };
    u8 unk_0x018[0x2E0];
    void* mTextures[4]; // 0x2F8, count unknown
    u8 unk_0x308[0x1D];
    s8 unk_0x325;
    u8 unk_0x326[0x46];
    s32 unk_0x36C;
    u8 unk_0x370[0x20];
    s32 mTextureIndex; // 0x390
} UnkStruct_80105654;

typedef struct UnkStruct_8053AB10 {
    u8 unk_0x00[0x20];
    void* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

static inline void Vec3f_Copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

extern const f32 lbl_8053C23C; /* 4.0f */
void fn_801F5778(void);
void fn_802F745C(void* arg0, Vec3f* pos, void* timg, void* arg3); /* draws a texture at pos */
void fn_80105654(UnkStruct_80105654* self) {
    Vec3f pos;
    s32 index;
    void* texture;

    fn_801F5778();
    self->unk_0x325 = -1;
    index = self->mTextureIndex;
    Vec3f_Copy(&pos, &self->mPos);
    if (self->unk_0x36C == 2) {
        pos.y -= lbl_8053C23C;
    }
    texture = self->mTextures[index];
    if (self->unk_0x004 < 8) {
        fn_802F745C(lbl_8053AB10->unk_0x20, &pos, texture, self->unk_0x308);
    }
}
