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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x48];
    /* 0x060 */ UnkBox unk_0x060; // relative to mPos
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern f32 lbl_8053FC40;

u8 fn_801CD2F8(s32 index);
u8 fn_8022B978(s32 layer, const UnkBox* rect, u8 anyCorner);
u8 fn_8030C2A8(void* self, const Vec3f* pos);

static inline void setVec(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

// Same as fn_8017EB94: both corners are in view
static inline u8 isBoxInView(const UnkBox* box) {
    u8 result = FALSE;
    void* obj = lbl_8053AB10->unk_0x24;
    Vec3f start;
    Vec3f end;

    setVec(&start, box->left, box->top, lbl_8053FC40);
    if (fn_8030C2A8(obj, &start)) {
        setVec(&end, box->right, box->bottom, lbl_8053FC40);
        if (fn_8030C2A8(obj, &end)) {
            result = TRUE;
        }
    }
    return result;
}

u8 fn_80218538(UnkActor* __restrict self) {
    UnkBox box;
    f32 right = self->unk_0x060.right;
    f32 left = self->unk_0x060.left;
    f32 y = self->mPos.y;
    f32 x = self->mPos.x;
    u8 result = FALSE;

    box.top = y;
    box.left = x;
    box.right = x;
    box.bottom = y;
    if (right - left > lbl_8053FC40) {
        box.left = x + left;
        box.right = x + right;
    }
    if (self->unk_0x060.bottom - self->unk_0x060.top > 0.0f) {
        box.top += self->unk_0x060.top;
        box.bottom += self->unk_0x060.bottom;
    }
    if (fn_801CD2F8(self->mLayer)) {
        if (fn_8022B978(self->mLayer, &box, FALSE)) {
            result = TRUE;
        }
    } else if (isBoxInView(&box)) {
        result = TRUE;
    }
    return result;
}
