// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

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
    /* 0xCC */ UnkBox unk_0xCC; /* layers 0-7 */
    /* 0xDC */ UnkBox unk_0xDC; /* layers 8 and up */
} UnkScene;

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos); /* is the position blocked? */

    /* 0x04 */ s32 mLayer;
    /* 0x08 */ u8 unk_0x08[0xC - 0x8];
    /* 0x0C */ Vec3f mPos;
    /* 0x18 */ u8 unk_0x18[0x80 - 0x18];
    /* 0x80 */ UnkBox unk_0x80;
};

extern "C" {
extern const f32 lbl_8053EFC4; // 0.0f
extern const f32 lbl_8053EFDC; // 8.0f
extern const f32 lbl_8053EFE4; // 0.5f
extern const f32 lbl_8053EFF8; // 0.125f

UnkScene* fn_802D6A9C(void);
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline UnkBox* getBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

static inline u8 UnkBox_containsBox(const UnkBox* box, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (left >= box->left && top >= box->top && right < box->right && bottom < box->bottom) {
        result = TRUE;
    }
    return result;
}

extern "C" u8 fn_801CFD68(UnkActor* self, s32 direction, f32 distance) {
    Vec3f pos;
    Vec3f point;
    f32 left;
    f32 right;
    f32 bottom;
    f32 top;
    f32 width;
    f32 height;
    f32 y;
    s32 rows;
    s32 columns;
    s32 i;
    s32 j;
    s32 layer;

    Vec3f_copy(&pos, &self->mPos);
    distance = lbl_8053EFE4 * distance;
    switch (direction) {
    case 0:
        pos.x += distance;
        break;
    case 1:
        pos.x -= distance;
        break;
    case 2:
        pos.y += distance;
        break;
    case 3:
        pos.y -= distance;
        break;
    }

    left = self->unk_0x80.left;
    top = self->unk_0x80.top;
    right = self->unk_0x80.right;
    bottom = self->unk_0x80.bottom;
    switch (direction) {
    case 0:
    case 1:
        right = distance;
        left = -distance;
        break;
    case 2:
    case 3:
        top = -distance;
        bottom = distance;
        break;
    }

    y = pos.y - self->mPos.z;
    left += pos.x;
    right += pos.x;
    top += y;
    bottom += y;
    layer = self->mLayer;
    if (!UnkBox_containsBox(getBox(layer), left, top, right, bottom)) {
        return TRUE;
    }

    width = right - left;
    if (width < lbl_8053EFC4 || (height = bottom - top) < lbl_8053EFC4) {
        return TRUE;
    }

    point.x = left;
    point.y = top;
    point.z = lbl_8053EFC4;
    columns = (s32)(lbl_8053EFF8 * width) + 2;
    rows = (s32)(lbl_8053EFF8 * height) + 2;
    for (i = 0; i < rows; i++) {
        point.x = left;
        if (i == rows - 1) {
            point.y = bottom;
        }
        for (j = 0; j < columns; j++) {
            if (j == columns - 1) {
                point.x = right;
            }
            if (self->unkVirtual_0x4C(layer, &point)) {
                return TRUE;
            }
            point.x += lbl_8053EFDC;
        }
        point.y += lbl_8053EFDC;
    }
    return FALSE;
}

#pragma cplusplus reset
