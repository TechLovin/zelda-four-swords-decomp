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
    /* 0xCC */ UnkBox unk_0xCC;
    /* 0xDC */ UnkBox unk_0xDC;
} UnkScene;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230];
    /* 0x248 */ s32 unk_0x248;
} UnkActor;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_8053F9C4; /* 0.0f */
extern const f32 lbl_8053F9D0; /* 0.001f */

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

/* Same code as fn_801CE010, inlined here */
static inline void getScreenPos(UnkActor* self, Vec3f* result) {
    s32 layer = self->mLayer;
    UnkScene* scene = fn_802D6A9C();
    const UnkBox* box;

    if (layer < 8) {
        box = &scene->unk_0xCC;
    } else {
        box = &scene->unk_0xDC;
    }
    Vec3f_set(result, self->mPos.x, self->mPos.y - self->mPos.z, lbl_8053F9C4);
    result->y = maxf(lbl_8053F9D0 + box->top, result->y);
}

void fn_8020B798(UnkActor* self) {
    if (self->unk_0x248 != 0) {
        Vec3f pos;

        getScreenPos(self, &pos);
        fn_8030C210(lbl_8053AB10->unk_0x24, &pos);
    }
}
