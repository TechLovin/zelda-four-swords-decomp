// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 mState;
    /* 0x238 */ u8 unk_0x238[0x240 - 0x238];
    /* 0x240 */ f32 unk_0x240; // y offset of the camera focus
} UnkActor;

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ s32 unk_0x8; // frame
} UnkClass_8011921C;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x1D4];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x840 - 0x1DC];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ Vec2f unk_0x844;
    /* 0x84C */ Vec2f unk_0x84C;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x28C - 0x285];
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8053AB10_30;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053C748;
extern const f32 lbl_8053C74C;
extern const f32 lbl_8053C750;
extern const f32 lbl_8053C754; /* 1.0f */
extern const f32 lbl_8053C758;

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
s32 fn_801CD950(f32* value, f32 target, f32 step);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

/* fn_8017EC70 */
static inline BOOL setCameraFocus(const Vec2f* pos, f32 arg1) {
    UnkStruct_8053AB10_24* camera = lbl_8053AB10->unk_0x24;
    u8 result = FALSE;

    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = result = TRUE;
        camera->unk_0x844.x = camera->unk_0x84C.x = pos->x;
        camera->unk_0x844.y = camera->unk_0x84C.y = pos->y;
        camera->unk_0x854 = arg1;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053C758;
    }
    return result;
}

static inline BOOL setUnk28C(f32 value) {
    UnkStruct_8053AB10_30* self = lbl_8053AB10->unk_0x30;
    u8 result = FALSE;

    if (self->unk_0x284 == 0) {
        self->unk_0x284 = result = TRUE;
        self->unk_0x28C = value;
    }
    return result;
}

void fn_80116E8C(UnkActor* self) {
    if (self->mState >= 2 && self->mState <= 11 && fn_8011921C()->unk_0x8 >= 50) {
        setUnk28C(lbl_8053C748);
    }

    switch (self->mState) {
    case 0:
    case 1:
    case 2:
    case 12:
        break;
    case 9: {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.y += self->unk_0x240;
        fn_801CD950(&self->unk_0x240, lbl_8053C74C + self->mPos.y, lbl_8053C750);
        setCameraFocus((Vec2f*)&pos, lbl_8053C754);
        break;
    }
    case 10:
    case 11: {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.y += self->unk_0x240;
        setCameraFocus((Vec2f*)&pos, lbl_8053C754);
        break;
    }
    default:
        setCameraFocus((Vec2f*)&self->mPos, lbl_8053C754);
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        break;
    }
}
