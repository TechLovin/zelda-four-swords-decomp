// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ u8 unk_0x24C[0x2B4 - 0x24C];
    /* 0x2B4 */ s32 unk_0x2B4;
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x17D];
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E[0x7F4 - 0x17E];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053FC58; /* 0.05f */
extern const f32 lbl_8053FC5C; /* 0.0f */
extern const f32 lbl_8053FC60; /* 0.001f */
extern const f32 lbl_8053FC64; /* 24.0f */

UnkScene* fn_802D6A9C(void);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

#pragma gen_fsel on

static inline f32 maxf(f32 a, f32 b) {
    return b >= a ? b : a;
}

static inline f32 minf(f32 a, f32 b) {
    return a <= b ? a : b;
}

#define MAX(a, b) ((a) >= (b) ? (a) : (b))
#define MIN(a, b) ((a) <= (b) ? (a) : (b))

static inline void clampToBox(Vec3f* pos, const UnkBox* box) {
    pos->y = MAX(lbl_8053FC60 + box->top, pos->y);
    pos->x = MAX(lbl_8053FC60 + box->left, pos->x);
    pos->x = MIN(pos->x, box->right - lbl_8053FC60);
}

static inline u8 isInBox(const UnkBox* box, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= box->left && pos->y >= box->top && pos->x < box->right && pos->y < box->bottom) {
        result = TRUE;
    }
    return result;
}

static inline void setUnk28C(UnkStruct_8053AB10_30* obj, f32 value) {
    if (obj->unk_0x284 == 0) {
        obj->unk_0x284 = 1;
        obj->unk_0x28C = value;
    }
}

static inline void requestUnk7FC(UnkStruct_8053AB10_24* camera, const Vec3f* pos) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = 4;
        camera->unk_0x7FC.x = pos->x;
        camera->unk_0x7FC.y = pos->y;
        camera->unk_0x7FC.z = pos->z;
        camera->unk_0x7F6 = 0;
    }
}

void fn_80218CF4(UnkActor* self) {
    if (self->unk_0x2B4 == 0 || self->unk_0x2B4 == 3) {
        switch (self->mState) {
        case 4:
        case 5:
        case 8:
        case 9:
            setUnk28C(lbl_8053AB10->unk_0x30, lbl_8053FC58);
            break;
        }
    }

    if (self->mFlags & 0x10000) {
        switch (self->mState) {
        case 0:
        case 1:
            lbl_8053AB10->unk_0x24->unk_0x17D = 1;
            break;
        }
    } else if (self->unk_0x2B4 == 0 || self->unk_0x2B4 == 1) {
        switch (self->mState) {
        case 4:
        case 5:
        case 8:
        case 9: {
            Vec3f pos;
            s32 layer = self->mLayer;
            UnkScene* scene = fn_802D6A9C();
            const UnkBox* box;
            f32 y;

            if (layer < 8) {
                box = &scene->unk_0xCC;
            } else {
                box = &scene->unk_0xDC;
            }
            y = self->mPos.y - self->mPos.z;
            pos.x = self->mPos.x;
            pos.y = y;
            pos.z = lbl_8053FC5C;
            clampToBox(&pos, box);

            if (isInBox(box, &pos)) {
                if (self->unk_0x2B4 == 0 && (self->mState == 4 || self->mState == 5)) {
                    requestUnk7FC(lbl_8053AB10->unk_0x24, &pos);
                } else {
                    fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
                    switch (self->mState) {
                    case 8:
                    case 9:
                        pos.y = maxf(pos.y - lbl_8053FC64, lbl_8053FC60 + box->top);
                        fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
                        break;
                    }
                }
            }
            break;
        }
        }
    }
}
