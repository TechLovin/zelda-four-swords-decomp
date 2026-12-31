// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x230 - 0x80];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x2BC - 0x254];
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s32 unk_0x2C0;
} UnkActor;

extern const f32 lbl_8053FE18; /* 0.0f */
extern const f32 lbl_8053FE1C; /* 48.0f */
extern const f32 lbl_8053FE20; /* 1.0f */
extern const f32 lbl_8053FE24; /* -1.0f */
extern const f32 lbl_8053FE70; /* 2.5f */

s32 fn_801D05F8(UnkActor* actor, Vec3f* pos, f32 range);
void fn_801F3668(UnkActor* self);
void fn_8022089C(UnkActor* self, s32 state);
void fn_802212AC(UnkActor* self);
void fn_80221334(UnkActor* self);
void fn_80221408(UnkActor* self);
void fn_8022149C(UnkActor* self, s32 state);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkRect_copy(UnkRect* dst, const UnkRect* src) {
    dst->left = src->left;
    dst->top = src->top;
    dst->right = src->right;
    dst->bottom = src->bottom;
}

void fn_802206FC(UnkActor* self) {
    switch (self->mState) {
        case 0:
            fn_80221408(self);
            break;
        case 1:
            fn_80221334(self);
            break;
        case 2:
            fn_802212AC(self);
            break;
        case 3:
            if (self->mFlags & 0x4000) {
                if (self->mPos.z <= lbl_8053FE18) {
                    fn_8022089C(self, 4);
                }
            } else if (fn_801D05F8(self, &self->mPos, lbl_8053FE1C) >= 0) {
                self->mFlags |= 0x4000;
                UnkRect_set(&self->unk_0x060, lbl_8053FE20, lbl_8053FE20, lbl_8053FE24, lbl_8053FE24);
                UnkRect_copy(&self->unk_0x070, &self->unk_0x060);
                if (self->mPos.z <= lbl_8053FE18) {
                    fn_8022089C(self, 4);
                }
            } else if (self->mPos.z <= lbl_8053FE18) {
                self->mVelocity.z = lbl_8053FE70;
            }
            break;
        case 4:
            if (self->mPos.z <= lbl_8053FE18) {
                self->unk_0x2BC++;
                fn_8022089C(self, 5);
            }
            break;
        case 5:
            if (self->mTimer >= self->unk_0x250) {
                if (self->unk_0x2BC >= self->unk_0x2C0) {
                    fn_8022149C(self, 1);
                } else {
                    fn_8022089C(self, 3);
                }
            }
            break;
        case 6:
            if (self->mTimer >= 120) {
                fn_801F3668(self);
            }
            break;
    }
}
