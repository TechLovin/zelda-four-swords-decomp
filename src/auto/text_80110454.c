// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x238 - 0x30];
    /* 0x238 */ s32 mState;
    /* 0x23C */ u8 unk_0x23C[0x278 - 0x23C];
    /* 0x278 */ f32 unk_0x278; // y offset of the camera range
    /* 0x27C */ u8 unk_0x27C[0x2D0 - 0x27C];
    /* 0x2D0 */ Vec3f unk_0x2D0;
} UnkActor;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x179];
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A;
    /* 0x17B */ u8 unk_0x17B;
    /* 0x17C */ u8 unk_0x17C;
    /* 0x17D */ u8 unk_0x17D;
    /* 0x17E */ u8 unk_0x17E[0x1D4 - 0x17E];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x7F4 - 0x1DC];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ u8 unk_0x7FC[0x808 - 0x7FC];
    /* 0x808 */ f32 unk_0x808;
    /* 0x80C */ f32 unk_0x80C;
    /* 0x810 */ f32 unk_0x810;
    /* 0x814 */ f32 unk_0x814;
    /* 0x818 */ u8 unk_0x818[0x840 - 0x818];
    /* 0x840 */ u8 unk_0x840;
    /* 0x844 */ f32 unk_0x844;
    /* 0x848 */ f32 unk_0x848;
    /* 0x84C */ f32 unk_0x84C;
    /* 0x850 */ f32 unk_0x850;
    /* 0x854 */ f32 unk_0x854;
} UnkStruct_8053AB10_24;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053C550; // 1.0f
extern const f32 lbl_8053C5D0; // -1.0f
extern const f32 lbl_8053C5E0; // 80.0f

s32 fn_801CD950(f32* value, f32 target, f32 step);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x808 = x0;
        camera->unk_0x80C = y0;
        camera->unk_0x810 = x1;
        camera->unk_0x814 = y1;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestUnk17A(UnkStruct_8053AB10_24* camera) {
    if (camera->unk_0x179 == 0) {
        camera->unk_0x17A = 1;
        camera->unk_0x179 = 0;
    }
}

static inline void setCameraRange(UnkStruct_8053AB10_24* camera, f32 x0, f32 y0, f32 x1, f32 y1) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = x0;
        camera->unk_0x848 = y0;
        camera->unk_0x84C = x1;
        camera->unk_0x850 = y1;
        camera->unk_0x854 = lbl_8053C550;
        camera->unk_0x1D4 = lbl_8053C5D0;
        camera->unk_0x1D8 = lbl_8053C5D0;
    }
}

static inline void setCameraFocus(UnkStruct_8053AB10_24* camera, const Vec3f* pos) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844 = camera->unk_0x84C = pos->x;
        camera->unk_0x848 = camera->unk_0x850 = pos->y;
        camera->unk_0x854 = lbl_8053C550;
        camera->unk_0x1D4 = lbl_8053C5D0;
        camera->unk_0x1D8 = lbl_8053C5D0;
    }
}

void fn_80110454(UnkActor* self) {
    switch (self->mState) {
    case 3:
    case 4:
    case 5: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, fn_8023E724(0));
        pos.y += -8.0f;
        setCameraRange(lbl_8053AB10->unk_0x24, pos.x, pos.y - 96.0f, pos.x, 96.0f + pos.y);
        break;
    }
    case 6:
    case 7: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, fn_8023E724(0));
        pos.y += self->unk_0x278;
        requestUnk7F8(lbl_8053AB10->unk_0x24, 5, pos.x, pos.y - 96.0f, pos.x, 96.0f + pos.y);
        break;
    }
    case 8:
    case 9:
    case 10: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, fn_8023E724(0));
        fn_801CD950(&self->unk_0x278, -8.0f, 1.0f);
        pos.y += self->unk_0x278;
        requestUnk7F8(lbl_8053AB10->unk_0x24, 5, pos.x, pos.y - 96.0f, pos.x, 96.0f + pos.y);
        break;
    }
    case 11:
    case 12:
    case 13:
        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        lbl_8053AB10->unk_0x24->unk_0x17D = 1;
        break;
    case 14:
    case 15: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x17C = 1;
        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, &self->unk_0x024);
        pos.y += -40.0f;
        setCameraRange(lbl_8053AB10->unk_0x24, pos.x, pos.y - 180.0f, pos.x, 180.0f + pos.y);
        break;
    }
    case 16:
    case 17:
    case 18:
        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        setCameraRange(lbl_8053AB10->unk_0x24, self->unk_0x024.x, self->unk_0x024.y - lbl_8053C5E0,
                       self->unk_0x024.x, lbl_8053C5E0 + self->unk_0x024.y);
        break;
    case 19:
        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        setCameraRange(lbl_8053AB10->unk_0x24, self->unk_0x2D0.x, self->unk_0x2D0.y - lbl_8053C5E0,
                       self->unk_0x2D0.x, lbl_8053C5E0 + self->unk_0x2D0.y);
        break;
    case 20: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, &self->mPos);
        pos.y += -75.0f;
        setCameraRange(lbl_8053AB10->unk_0x24, pos.x, pos.y - 130.0f, pos.x, 130.0f + pos.y);
        break;
    }
    case 21:
    case 22:
    case 23: {
        Vec3f pos;

        lbl_8053AB10->unk_0x24->unk_0x179 = 1;
        Vec3f_copy(&pos, &self->mPos);
        pos.y += -75.0f;
        requestUnk7F8(lbl_8053AB10->unk_0x24, 5, pos.x, pos.y - 130.0f, pos.x, 130.0f + pos.y);
        break;
    }
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
        requestUnk17A(lbl_8053AB10->unk_0x24);
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        setCameraFocus(lbl_8053AB10->unk_0x24, &self->mPos);
        break;
    }
}
