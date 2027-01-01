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

typedef struct UnkActor UnkActor;

extern const f32 lbl_8053F74C;
extern const f32 lbl_8053F7A4;
extern const f32 lbl_8053F7A8;

u8 fn_801F172C(UnkActor* actor, s32 layer, Vec3f* pos, const UnkBox* box, Vec3f* outNormal, s32 arg5);

static inline void Vec3f_set(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_sub(Vec3f* dst, const Vec3f* a, const Vec3f* b) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&a->x - *(const __vec2x32float__*)&b->x;
    dst->z = a->z - b->z;
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

u8 fn_801F23BC(UnkActor* actor, s32 layer, const Vec3f* pos, const Vec3f* prevPos, const UnkBox* box, Vec3f* outPos,
               Vec3f* outNormal, s32 arg7) {
    Vec3f current;
    Vec3f delta;
    u8 isMoving = TRUE;
    u8 result = FALSE;
    f32 width = box->right - box->left;
    f32 height = box->bottom - box->top;

    Vec3f_copy(&current, prevPos);
    if (width > 0.01f && height > 0.01f) {
        f32 targetZ;
        __vec2x32float__ targetXY;
        f32 minStep;
        f32 maxStep;
        f32 size = height;

        if (width < height) {
            size = width;
        }
        maxStep = size;
        if (size > 8.0f) {
            maxStep = 8.0f;
        }
        maxStep -= 0.01f;
        maxStep *= 0.5f;
        minStep = -maxStep;
        targetXY = *(const __vec2x32float__*)&pos->x;
        targetZ = pos->z;
        while (isMoving) {
            u8 isXDone = FALSE;
            u8 isYDone = FALSE;

            *(__vec2x32float__*)&delta.x = targetXY - *(const __vec2x32float__*)&current.x;
            delta.z = targetZ - current.z;
            if (delta.x > maxStep) {
                f32 scale = maxStep / delta.x;
                delta.x = maxStep;
                delta.y *= scale;
            } else if (delta.x < minStep) {
                f32 scale = minStep / delta.x;
                delta.x = minStep;
                delta.y *= scale;
            } else {
                isXDone = TRUE;
            }
            if (delta.y > maxStep) {
                f32 scale = maxStep / delta.y;
                delta.y = maxStep;
                delta.x *= scale;
            } else if (delta.y < minStep) {
                f32 scale = minStep / delta.y;
                delta.y = minStep;
                delta.x *= scale;
            } else {
                isYDone = TRUE;
            }
            if (isXDone && isYDone) {
                isMoving = FALSE;
                Vec3f_set(&current, pos->x, pos->y, pos->z);
            } else {
                Vec3f_add(&current, &delta);
            }
            if (fn_801F172C(actor, layer, &current, box, outNormal, arg7)) {
                result = TRUE;
                isMoving = FALSE;
                if (outPos != NULL) {
                    outPos->x = current.x;
                    outPos->y = current.y;
                    outPos->z = current.z;
                }
            }
        }
    }
    return result;
}
