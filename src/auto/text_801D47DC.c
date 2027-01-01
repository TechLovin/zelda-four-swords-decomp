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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 mState;
} UnkActor;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ u8 unk_0x216;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x178];
    /* 0x178 */ u8 unk_0x178;
    /* 0x179 */ u8 unk_0x179;
    /* 0x17A */ u8 unk_0x17A[0x1D4 - 0x17A];
    /* 0x1D4 */ f32 unk_0x1D4;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC[0x7F4 - 0x1DC];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ Vec3f unk_0x7FC;
    /* 0x808 */ u8 unk_0x808[0x840 - 0x808];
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
    /* 0x00 */ u8 unk_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053F0C8; /* 0.0f */
extern const f32 lbl_8053F0CC; /* 0.001f */
extern const f32 lbl_8053F0D0; /* 32.0f */
extern const f32 lbl_8053F0D4; /* 0.05f */
extern const f32 lbl_8053F0D8; /* 1.0f */
extern const f32 lbl_8053F0DC; /* -1.0f */

UnkScene* fn_802D6A9C(void);
u8 fn_8030C210(void* self, Vec3f* pos);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

#pragma gen_fsel on

static inline f32 maxf(f32 a, f32 b) {
    return a >= b ? a : b;
}

static inline const UnkBox* getLayerBox(s32 layer) {
    UnkScene* scene = fn_802D6A9C();

    if (layer < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

/* Same code as fn_801CE010, inlined here */
static inline void getScreenPos(UnkActor* self, const UnkBox* box, Vec3f* result) {
    Vec3f_set(result, self->mPos.x, self->mPos.y - self->mPos.z, lbl_8053F0C8);
    result->y = maxf(lbl_8053F0CC + box->top, result->y);
}

static inline void addCameraPoint(f32 x, f32 y) {
    Vec3f point;

    Vec3f_set(&point, x, y, lbl_8053F0C8);
    fn_8030C210(lbl_8053AB10->unk_0x24, &point);
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7F6 = 0;
    }
}

static inline void requestUnk7F8Pos(UnkStruct_8053AB10_24* camera, s32 value, const Vec3f* pos) {
    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7FC.x = pos->x;
        camera->unk_0x7FC.y = pos->y;
        camera->unk_0x7FC.z = pos->z;
        camera->unk_0x7F6 = 0;
    }
}

static inline void setCameraFocus(UnkStruct_8053AB10_24* camera, const Vec2f* pos, f32 arg2) {
    if (camera->unk_0x840 == 0) {
        camera->unk_0x840 = 1;
        camera->unk_0x844.x = camera->unk_0x84C.x = pos->x;
        camera->unk_0x844.y = camera->unk_0x84C.y = pos->y;
        camera->unk_0x854 = arg2;
        camera->unk_0x1D8 = camera->unk_0x1D4 = lbl_8053F0DC;
    }
}

static inline void setUnk28C(UnkStruct_8053AB10_30* self, f32 value) {
    if (self->unk_0x284 == 0) {
        self->unk_0x284 = 1;
        self->unk_0x28C = value;
    }
}

void fn_801D47DC(UnkActor* self) {
    Vec3f pos;
    s32 layer = self->mLayer;
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    Vec3f_set(&pos, self->mPos.x, self->mPos.y - self->mPos.z, lbl_8053F0C8);
    pos.y = maxf(lbl_8053F0CC + box->top, pos.y);

    switch (self->mState) {
    case 0:
    case 23:
        break;
    case 1:
        addCameraPoint(lbl_8053F0D0 + box->left, lbl_8053F0D0 + box->top);
        addCameraPoint(box->right - lbl_8053F0D0, lbl_8053F0D0 + box->top);
        addCameraPoint(lbl_8053F0D0 + box->left, box->bottom - lbl_8053F0D0);
        addCameraPoint(box->right - lbl_8053F0D0, box->bottom - lbl_8053F0D0);
        break;
    case 2:
    case 3:
        setUnk28C(lbl_8053AB10->unk_0x30, lbl_8053F0D4);
        requestUnk7F8Pos(lbl_8053AB10->unk_0x24, 4, &pos);
        break;
    case 24:
    case 25:
        setCameraFocus(lbl_8053AB10->unk_0x24, (Vec2f*)&pos, lbl_8053F0D8);
        lbl_8053AB10->unk_0x20->unk_0x216 = 1;
        break;
    case 26:
        requestUnk7F8(lbl_8053AB10->unk_0x24, -1);
        lbl_8053AB10->unk_0x20->unk_0x216 = 1;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    default:
        fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
        if (lbl_8053AB10->unk_0x24->unk_0x179 == 0) {
            lbl_8053AB10->unk_0x24->unk_0x178 = 1;
        }
        break;
    }
}
