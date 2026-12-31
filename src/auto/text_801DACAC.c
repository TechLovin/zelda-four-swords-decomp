// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkVec3_801DACAC {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3_801DACAC;

typedef struct UnkTarget_801DACAC {
    /* 0x0 */ u8 pad_0x0[0xC];
    /* 0xC */ UnkVec3_801DACAC mPos;
} UnkTarget_801DACAC;

static inline void Vec3_set(UnkVec3_801DACAC* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

#pragma exceptions on
extern const f32 lbl_8053F2D8;
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
BOOL fn_801DACAC(s32* idPtr, UnkVec3_801DACAC* pos) {
    BOOL result = FALSE;
    s32 id;

    pos->x = lbl_8053F2D8;
    pos->y = lbl_8053F2D8;
    pos->z = lbl_8053F2D8;
    id = *idPtr;
    if (id >= 0) {
        UnkTarget_801DACAC* target = fn_801F666C(fn_801F856C(), id);

        if (target != NULL) {
            pos->x = target->mPos.x;
            pos->y = target->mPos.y;
            pos->z = target->mPos.z;
        }
        result = TRUE;
    }
    return result;
}
