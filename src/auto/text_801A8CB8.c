/* Functions from 0x801A8CB8 to 0x801A8E68, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkVec3f_801A8CB8 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f_801A8CB8;

typedef struct UnkRect_801A8CB8 {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect_801A8CB8;

typedef struct UnkActor_801A8CB8 {
    /* 0x000 */ u8 pad_0x0[0xC];
    /* 0x00C */ UnkVec3f_801A8CB8 mPos;
    /* 0x018 */ u8 pad_0x18[0x48];
    /* 0x060 */ UnkRect_801A8CB8 unk_0x60;
    /* 0x070 */ u8 pad_0x70[0x10];
    /* 0x080 */ UnkRect_801A8CB8 unk_0x80;
    /* 0x090 */ u8 pad_0x90[0x78];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x12];
    /* 0x11E */ u8 unk_0x11E;
    /* 0x11F */ u8 pad_0x11F[0x71];
    /* 0x190 */ s32 unk_0x190;
    /* 0x194 */ u8 pad_0x194[0x9C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240[8];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264; // unk_0x108 before it is overwritten
    /* 0x268 */ s16 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ UnkVec3f_801A8CB8 unk_0x27C;
    /* 0x288 */ UnkVec3f_801A8CB8 unk_0x288;
    /* 0x294 */ UnkVec3f_801A8CB8 mPosHistory[40];
} UnkActor_801A8CB8;

extern const f32 lbl_8053E690; // 0.0f
extern const f32 lbl_8053E6C4; // -10.0f
extern const f32 lbl_8053E6C8;
extern const f32 lbl_8053E6D4; // 72.0f
extern const f32 lbl_8053E6D8;
extern const f32 lbl_8053E6DC;

static inline void Rect_set(UnkRect_801A8CB8* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void Vec3f_copy(UnkVec3f_801A8CB8* dst, const UnkVec3f_801A8CB8* src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_801A8CB8(UnkActor_801A8CB8* self) {
    int i;

    Rect_set(&self->unk_0x60, lbl_8053E6C4, lbl_8053E6C4, lbl_8053E6C8, lbl_8053E6C8);
    Rect_set(&self->unk_0x80, lbl_8053E690, lbl_8053E690, lbl_8053E690, lbl_8053E690);
    for (i = 0; i < 8; i++) {
        self->unk_0x240[i] = 0;
    }
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x270 = lbl_8053E6D4;
    self->unk_0x11E = 1;
    self->unk_0x26C = lbl_8053E6D8;
    self->unk_0x274 = lbl_8053E6DC;
    Vec3f_copy(&self->unk_0x27C, &self->mPos);
    Vec3f_copy(&self->unk_0x288, &self->mPos);
    for (i = 0; i < 40; i++) {
        Vec3f_copy(&self->mPosHistory[i], &self->mPos);
    }
    self->unk_0x268 = 0;
    self->unk_0x190 = 0;
    self->unk_0x278 = lbl_8053E690;
    self->unk_0x264 = self->unk_0x108;
    self->unk_0x108 = 10000;
    self->unk_0x260 = 0;
    self->unk_0x230 = 0;
}
