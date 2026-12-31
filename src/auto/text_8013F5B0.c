// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef f32 Mtx[3][4];

typedef struct UnkStruct_8053AB10_0x24 {
    /* 0x00 */ u8 pad_0x00[0xE4];
    /* 0xE4 */ Mtx unk_0xE4;
} UnkStruct_8053AB10_0x24;

typedef struct UnkStruct_8013F5B0_0x20 {
    /* 0x000 */ u8 pad_0x000[0x184];
    /* 0x184 */ Mtx unk_0x184;
} UnkStruct_8013F5B0_0x20;

typedef struct UnkStruct_8013F5B0_0xC {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8013F5B0_0x20* unk_0x20;
} UnkStruct_8013F5B0_0xC;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 pad_0x00[0xC];
    /* 0x0C */ UnkStruct_8013F5B0_0xC* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_0x24* unk_0x24;
    /* 0x28 */ UnkStruct_8053AB10_0x28* unk_0x28;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8013F5B0 {
    /* 0x00 */ u8 pad_0x00[0xA4];
    /* 0xA4 */ Vec3f unk_0xA4;
} UnkStruct_8013F5B0;

/* A Mtx seen as six pairs of floats. */
typedef struct MtxPairs {
    /* 0x00 */ __vec2x32float__ pairs[6];
} MtxPairs;

extern const f32 lbl_8053CE00; /* 0.0f */
extern const f32 lbl_8053CE04;
extern const f32 lbl_8053CE20;
extern const f32 lbl_8053CE24;

void fn_800468C4(const Mtx src, Mtx dst);               /* PSMTXCopy */
void fn_800468F8(const Mtx a, const Mtx b, Mtx ab);     /* PSMTXConcat */
void fn_80046CFC(Mtx m, f32 x, f32 y, f32 z);           /* PSMTXTrans */
void fn_80046D7C(Mtx m, f32 x, f32 y, f32 z);           /* PSMTXScale */

static inline void Mtx_copy(const Mtx src, Mtx dst) {
    *(MtxPairs*)dst = *(const MtxPairs*)src;
}

static inline void Vec3f_scale(Vec3f* v, f32 scale) {
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline UnkStruct_8013F5B0_0x20* getModel(void) {
    return lbl_8053AB10->unk_0x28->unk_0x0C->unk_0x20;
}

static inline UnkStruct_8053AB10_0x24* getView(void) {
    return lbl_8053AB10->unk_0x24;
}

extern void* lbl_8049F184[];
void* fn_800EB208(void* self, s16 flag);
void dtor_80084580(void* ptr);
void fn_8013F6BC(void) {
    UnkStruct_8013F5B0_0x20* model = getModel();

    fn_800468C4(getView()->unk_0xE4, model->unk_0x184);
}

void* fn_8013F6F8(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_8049F184;
        fn_800EB208(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
