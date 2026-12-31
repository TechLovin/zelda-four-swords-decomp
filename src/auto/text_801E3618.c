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
    /* 0xCC */ UnkBox unk_0xCC; // layers 0-7
    /* 0xDC */ UnkBox unk_0xDC; // layers 8 and up
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x5D8 - 0x234];
    /* 0x5D8 */ s32 unk_0x5D8; /* layer */
    /* 0x5DC */ u8 unk_0x5DC[0x5E0 - 0x5DC];
    /* 0x5E0 */ f32 unk_0x5E0; /* left */
    /* 0x5E4 */ f32 unk_0x5E4; /* top */
    /* 0x5E8 */ u8 unk_0x5E8;  /* width, in units of 16 */
    /* 0x5E9 */ u8 unk_0x5E9;  /* height, in units of 16 */
} UnkActor;

u8 fn_801CD2F8(s32 index);
UnkScene* fn_802D6A9C(void);

static inline u8 isInsideArea(const UnkActor* self, const Vec3f* pos, u8 useOwnArea) {
    u8 result = TRUE;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    if (useOwnArea) {
        left = self->unk_0x5E0;
        right = left + self->unk_0x5E8 * 16.0f;
        top = self->unk_0x5E4;
        bottom = top + self->unk_0x5E9 * 16.0f;
    } else {
        s32 index = self->unk_0x5D8;
        UnkScene* scene = fn_802D6A9C();
        const UnkBox* box = index < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;

        if (self->unk_0x230 & 0x2000) {
            left = 160.0f + box->left;
            right = box->right - 160.0f;
            top = 80.0f + box->top;
            bottom = box->bottom - 112.0f;
        } else {
            left = 80.0f + box->left;
            right = box->right - 80.0f;
            top = 128.0f + box->top;
            bottom = box->bottom - 96.0f;
        }
    }
    if (pos->x < left || pos->y < top || pos->x >= right || pos->y >= bottom) {
        result = FALSE;
    }
    return result;
}

u8 fn_801E3618(UnkActor* self, s32 layer, const Vec3f* pos) {
    u8 result = FALSE;
    u8 isInside;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    if (fn_801CD2F8(layer)) {
        isInside = TRUE;
        left = self->unk_0x5E0;
        right = left + self->unk_0x5E8 * 16.0f;
        top = self->unk_0x5E4;
        bottom = top + self->unk_0x5E9 * 16.0f;
    } else {
        s32 index = self->unk_0x5D8;
        UnkScene* scene = fn_802D6A9C();
        const UnkBox* box = index < 8 ? &scene->unk_0xCC : &scene->unk_0xDC;

        isInside = TRUE;
        if (self->unk_0x230 & 0x2000) {
            left = 160.0f + box->left;
            right = box->right - 160.0f;
            top = 80.0f + box->top;
            bottom = box->bottom - 112.0f;
        } else {
            left = 80.0f + box->left;
            right = box->right - 80.0f;
            top = 128.0f + box->top;
            bottom = box->bottom - 96.0f;
        }
    }
    if (pos->x < left || pos->y < top || pos->x >= right || pos->y >= bottom) {
        isInside = FALSE;
    }
    if (!isInside) {
        result = TRUE;
    }
    return result;
}
