/* Functions from 0x801DD1AC to 0x801DD28C, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct UnkActor_801DD1AC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x8];
    /* 0x00C */ Vec3f mPosition;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x018];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x264 - 0x24C];
    /* 0x264 */ Vec3f mHitNormal;
    /* 0x270 */ u8 unk_0x270[0x2D0 - 0x270];
    /* 0x2D0 */ f32 mMaxY;
    /* 0x2D4 */ f32 mMinX;
    /* 0x2D8 */ f32 mMinY;
    /* 0x2DC */ u8 unk_0x2DC[0x2EC - 0x2DC];
    /* 0x2EC */ f32 mMaxX;
} UnkActor_801DD1AC;

extern const f32 lbl_8053F388; /* 1.0f */
extern const f32 lbl_8053F38C; /* 0.0f */
extern const f32 lbl_8053F390; /* -1.0f */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

s32 fn_801DD1AC(UnkActor_801DD1AC* self) {
    s32 hit = 0;

    if (!(self->mFlags & 0x1000)) {
        if (self->mPosition.x < self->mMinX) {
            self->mPosition.x = self->mMinX;
            Vec3f_set(&self->mHitNormal, lbl_8053F388, lbl_8053F38C, lbl_8053F38C);
            hit = 1;
        } else if (self->mMaxX < self->mPosition.x) {
            self->mPosition.x = self->mMaxX;
            Vec3f_set(&self->mHitNormal, lbl_8053F390, lbl_8053F38C, lbl_8053F38C);
            hit = 1;
        }

        if (self->mPosition.y > self->mMaxY) {
            self->mPosition.y = self->mMaxY;
            Vec3f_set(&self->mHitNormal, lbl_8053F38C, lbl_8053F390, lbl_8053F38C);
            hit = 1;
        } else {
            switch (self->mState) {
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                    if (self->mPosition.y < self->mMinY) {
                        self->mPosition.y = self->mMinY;
                        Vec3f_set(&self->mHitNormal, lbl_8053F38C, lbl_8053F388, lbl_8053F38C);
                        hit = 1;
                    }
                    break;
            }
        }
    }
    return hit;
}
