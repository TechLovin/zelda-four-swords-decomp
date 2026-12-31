// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkAnim {
    /* 0x0 */ u8 unk_0x0[0x4];
} UnkAnim;

typedef struct UnkStruct_8011D614 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231[0x3];
    /* 0x234 */ s32 mState;
    /* 0x238 */ f32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x38];
    /* 0x274 */ UnkAnim mAnim;
} UnkStruct_8011D614;

typedef struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ f32 mViewMtx[3][4];
} UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern s32 lbl_8053AA98;
extern s8 lbl_8053AA9C; /* init guard of lbl_8053AA98 */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_8053C860;
extern const f32 lbl_8053C880;
extern const f32 lbl_8053C890;
extern const f32 lbl_8053C894;
extern const f32 lbl_8053C898;
extern const f32 lbl_8053C89C;
extern const f32 lbl_8053C8A0;
extern const f32 lbl_8053C8A4;
extern const f32 lbl_8053C8A8;

void fn_8010DF78(UnkStruct_8011D614* self);
void fn_8011CF48(UnkStruct_8011D614* self);
void fn_8011D1B8(UnkStruct_8011D614* self, u32 state);
s32 fn_801365A8(void);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1C18(UnkAnim* anim);
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);
void fn_8043A208(UnkClass_8053AED0* self, s32 value, f32 x, f32 y, f32 scale, f32 arg5);

void fn_8011D614(UnkStruct_8011D614* self) {
    fn_8010DF78(self);
    fn_8011CF48(self);

    if (!lbl_8053AA9C) {
        lbl_8053AA98 = 0;
        lbl_8053AA9C = 1;
    }

    switch (self->mState) {
        case 0:
            fn_8011D1B8(self, 1);
            break;
        case 1:
        case 2:
            break;
        case 3:
            fn_801CD950(&self->unk_0x238, lbl_8053C8A0, lbl_8053C8A4);
            break;
        case 4:
            break;
        case 5:
            fn_801CD950(&self->unk_0x238, lbl_8053C860, lbl_8053C8A8);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
            break;
    }

    if (self->unk_0x230) {
        UnkCamera* camera = lbl_8053AB10->unk_0x24;
        Vec3f pos;
        Vec3f screenPos;
        f32 scale;

        pos.x = -camera->mViewMtx[0][3];
        pos.y = -camera->mViewMtx[1][3];
        pos.z = lbl_8053C860;
        fn_8030C5F0(camera, &pos, 0, 0, &screenPos);

        switch (fn_801365A8()) {
            case 2:
                scale = lbl_8053C890;
                break;
            default:
                scale = lbl_8053C894;
                break;
        }

        screenPos.x -= scale * lbl_8053C898;
        screenPos.y -= lbl_8053C89C;
        fn_8043A208(lbl_8053AED0, self->unk_0x238, screenPos.x, screenPos.y, scale, lbl_8053C880);
    }

    fn_801D1C18(&self->mAnim);
}
