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

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkPlayer {
    /* 0x000 */ u8 unk_0x000[0xBEC];
    /* 0xBEC */ void* unk_0xBEC;
} UnkPlayer;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_80540034; // 0.0f

u8 fn_8030AF10(void* self, s32 layer, const UnkRect* rect, u8 anyCorner);
u8 fn_8030C2A8(void* self, const Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkRect_set(UnkRect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline u8 testPoint(f32 x, f32 y) {
    Vec3f pos;

    Vec3f_set(&pos, x, y, lbl_80540034);
    return fn_8030C2A8(lbl_8053AB10->unk_0x24, &pos);
}

static inline u8 testRect(UnkPlayer* player, s32 layer, const UnkRect* rect, u8 anyCorner) {
    UnkRect copy;

    UnkRect_set(&copy, rect->left, rect->top, rect->right, rect->bottom);
    return fn_8030AF10(player->unk_0xBEC, layer, &copy, anyCorner);
}

u8 fn_80241BA0(UnkPlayer* player, s32 layer, const UnkRect* rect, u8 anyCorner) {
    if (layer < 8) {
        if (anyCorner == TRUE) {
            if (testPoint(rect->left, rect->top)) {
                return TRUE;
            }
            if (testPoint(rect->left, rect->bottom)) {
                return TRUE;
            }
            if (testPoint(rect->right, rect->top)) {
                return TRUE;
            }
            return testPoint(rect->right, rect->bottom) != FALSE;
        }
        if (!testPoint(rect->left, rect->top)) {
            return FALSE;
        }
        if (!testPoint(rect->left, rect->bottom)) {
            return FALSE;
        }
        if (!testPoint(rect->right, rect->top)) {
            return FALSE;
        }
        return testPoint(rect->right, rect->bottom) != FALSE;
    } else {
        UnkRect copy;

        UnkRect_set(&copy, rect->left, rect->top, rect->right, rect->bottom);
        return fn_8030AF10(player->unk_0xBEC, layer, &copy, anyCorner);
    }
}
