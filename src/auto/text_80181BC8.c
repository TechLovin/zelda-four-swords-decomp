// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    f32 x;
    f32 y;
} Vec2f;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma exceptions on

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
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x8];
    /* 0x00C */ Vec3f unk_0x00C;
    /* 0x018 */ u8 unk_0x018[0x78];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x284];
    /* 0x318 */ void* unk_0x318[2];
} UnkActor;

extern u8 lbl_804A1630[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);
void fn_8022ADCC(void);
UnkScene* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);


UnkActor* fn_80181FFC(UnkActor* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A1630;
        if (self->unk_0x090 == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        for (i = 0; i < 2; i++) {
            if (self->unk_0x318[i] != NULL) {
                fn_801EE434(self->unk_0x318[i]);
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80182640(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80182650(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_80182660(UnkActor* self, const Vec3f* pos) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&pos->x;
    f32 z = pos->z;

    *(__vec2x32float__*)&self->unk_0x00C.x = xy;
    self->unk_0x00C.z = z;
}

void fn_80182674(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void fn_80182690(Vec2f* __restrict dst, const Vec2f* __restrict src) {
    dst->x = src->x;
    dst->y = src->y;
}

UnkBox* fn_801826A4(s32 arg0) {
    UnkScene* scene = fn_802D6A9C();

    if (arg0 < 8) {
        return &scene->unk_0xCC;
    }
    return &scene->unk_0xDC;
}

