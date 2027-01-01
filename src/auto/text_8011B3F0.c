// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct CameraRange {
    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
} CameraRange; // size 0x10

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x238 - 0x18];
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ f32 unk_0x244; // speed at which the range grows
    /* 0x248 */ f32 unk_0x248; // y offset of the range
    /* 0x24C */ u8 unk_0x24C[0x250 - 0x24C];
    /* 0x250 */ CameraRange mRange;
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A;
    /* 0x17B */ u8 unk_0x17B[0x1D4 - 0x17B];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x7F4 - 0x1DC];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ f32 unk_0x7FC;
    /* 0x800 */ f32 unk_0x800;
    /* 0x804 */ f32 unk_0x804;
    /* 0x808 */ CameraRange unk_0x808;
    /* 0x818 */ u8 unk_0x818[0x840 - 0x818];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ CameraRange unk_0x844;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ s32 mFrame;
} UnkClass_8011921C;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const s32 lbl_80464AF8[]; // frames at which the states start
extern const f32 lbl_8053C7D8;   // 0.0f
extern const f32 lbl_8053C7DC;   // -0.007f
extern const f32 lbl_8053C7E0;   // 0.1f
extern const f32 lbl_8053C7E4;   // 0.0035f
extern const f32 lbl_8053C7E8;   // 32.0f
extern const f32 lbl_8053C7EC;   // 24.0f
extern const f32 lbl_8053C7F0;   // 64.0f
extern const f32 lbl_8053C7F4;   // 0.8f
extern const f32 lbl_8053C7F8;   // 1.0f
extern const f32 lbl_8053C7FC;   // -1.0f

UnkClass_8011921C* fn_8011921C(void); // returns a lazily constructed singleton
s32 fn_801CD950(f32* value, f32 target, f32 step);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    *(__vec2x32float__*)&dst->x = *(const __vec2x32float__*)&src->x;
    dst->z = src->z;
}

static inline void requestUnk17A(UnkStruct_8053AB10_24* camera) {
    if (camera->unk_0x179 == 0) {
        camera->unk_0x17A = 1;
        camera->unk_0x179 = 0;
    }
}

static inline void requestRange(UnkStruct_8053AB10_24* camera, const CameraRange* range) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = 5;
        camera->unk_0x808.x0 = range->x0;
        camera->unk_0x808.y0 = range->y0;
        camera->unk_0x808.x1 = range->x1;
        camera->unk_0x808.y1 = range->y1;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestPos(UnkStruct_8053AB10_24* camera, const Vec3f* pos) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = 4;
        camera->unk_0x7FC = pos->x;
        camera->unk_0x800 = pos->y;
        camera->unk_0x804 = pos->z;
        camera->unk_0x7F6 = 0;
    }
}

static inline void setCameraPos(UnkStruct_8053AB10_24* camera, const Vec3f* pos) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844.x0 = camera->unk_0x844.x1 = pos->x;
        camera->unk_0x844.y0 = camera->unk_0x844.y1 = pos->y;
        camera->unk_0x854 = lbl_8053C7F8;
        camera->unk_0x1D4 = lbl_8053C7FC;
        camera->unk_0x1D8 = lbl_8053C7FC;
    }
}

static inline void setRange(CameraRange* range, f32 x0, f32 y0, f32 x1, f32 y1) {
    range->x0 = x0;
    range->y0 = y0;
    range->x1 = x1;
    range->y1 = y1;
}

static inline void setRangeCentered(CameraRange* range, f32 x, f32 y, f32 halfWidth, f32 halfHeight) {
    setRange(range, x - halfWidth, y - halfHeight, halfWidth + x, halfHeight + y);
}

static inline s32 getFramesSince(UnkClass_8011921C* demo, s32 start) {
    return demo->mFrame - start;
}

static inline void setRangeAround(CameraRange* range, f32 x, f32 y) {
    range->x0 = x - lbl_8053C7F0;
    range->y0 = y - lbl_8053C7E8;
    range->x1 = lbl_8053C7F0 + x;
    range->y1 = lbl_8053C7E8 + y;
}

void fn_8011B3F0(UnkActor* self) {
    requestUnk17A(lbl_8053AB10->unk_0x24);

    switch (self->mState) {
    case 7: {
        s32 frame = fn_8011921C()->mFrame;

        frame -= lbl_80464AF8[7];
        if (frame < 180) {
            requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        } else {
            if (frame > 410 && frame != 0) {
                fn_801CD950(&self->unk_0x244, lbl_8053C7D8, lbl_8053C7DC);
            } else {
                fn_801CD950(&self->unk_0x244, lbl_8053C7E0, lbl_8053C7E4);
            }
            fn_801CD950(&self->mRange.y0, self->mPos.y - lbl_8053C7E8 - lbl_8053C7EC, -self->unk_0x244);
            fn_801CD950(&self->mRange.y1, lbl_8053C7EC + (lbl_8053C7E8 + self->mPos.y), self->unk_0x244);
            requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
        setRangeAround(&self->mRange, self->mPos.x, self->mPos.y);
        requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        break;
    case 4:
    case 5: {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.y += self->unk_0x248;
        fn_801CD950(&self->unk_0x248, lbl_8053C7E8, lbl_8053C7F4);
        setRangeAround(&self->mRange, pos.x, pos.y);
        requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        break;
    }
    case 6: {
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.y += self->unk_0x248;
        fn_801CD950(&self->unk_0x248, lbl_8053C7D8, lbl_8053C7F4);
        setRangeAround(&self->mRange, pos.x, pos.y);
        requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        break;
    }
    case 8:
        requestPos(lbl_8053AB10->unk_0x24, &self->mPos);
        break;
    case 9:
    case 10:
    case 11:
        setCameraPos(lbl_8053AB10->unk_0x24, &self->mPos);
        break;
    default:
        requestRange(lbl_8053AB10->unk_0x24, &self->mRange);
        break;
    }
}
