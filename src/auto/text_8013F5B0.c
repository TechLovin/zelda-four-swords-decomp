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
    __vec2x32float__ row0xy = *(const __vec2x32float__*)&src[0][0];
    __vec2x32float__ row0zw = *(const __vec2x32float__*)&src[0][2];
    __vec2x32float__ row1xy = *(const __vec2x32float__*)&src[1][0];
    __vec2x32float__ row1zw = *(const __vec2x32float__*)&src[1][2];
    __vec2x32float__ row2xy = *(const __vec2x32float__*)&src[2][0];
    __vec2x32float__ row2zw = *(const __vec2x32float__*)&src[2][2];

    *(__vec2x32float__*)&dst[0][0] = row0xy;
    *(__vec2x32float__*)&dst[0][2] = row0zw;
    *(__vec2x32float__*)&dst[1][0] = row1xy;
    *(__vec2x32float__*)&dst[1][2] = row1zw;
    *(__vec2x32float__*)&dst[2][0] = row2xy;
    *(__vec2x32float__*)&dst[2][2] = row2zw;
}

static inline void Vec3f_copy(const Vec3f* src, Vec3f* dst) {
    f32 x = src->x;
    f32 y = src->y;
    f32 z = src->z;

    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline void Vec3f_scale(Vec3f* v, f32 scale) {
    *(__vec2x32float__*)&v->x = *(__vec2x32float__*)&v->x * scale;
    v->z *= scale;
}

static inline UnkStruct_8013F5B0_0x20* getModel(void) {
    return lbl_8053AB10->unk_0x28->unk_0x0C->unk_0x20;
}

static inline UnkStruct_8053AB10_0x24* getView(void) {
    return lbl_8053AB10->unk_0x24;
}

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80028974(GlobalObject* object);

extern void* fn_80021D0C(GlobalObject* object, s16 flag);
extern void* fn_80021CB8(GlobalObject* object, s16 flag);
extern void* fn_80021C64(GlobalObject* object, s16 flag);
extern void* fn_80021C10(GlobalObject* object, s16 flag);
extern void* fn_80021BBC(GlobalObject* object, s16 flag);
extern void* fn_80021B68(GlobalObject* object, s16 flag);
extern void* fn_80021B14(GlobalObject* object, s16 flag);
extern void* fn_80021AC0(GlobalObject* object, s16 flag);
extern void* fn_80021A6C(GlobalObject* object, s16 flag);

extern GlobalObject lbl_804B21AC;
extern GlobalObject lbl_804B21BC;
extern GlobalObject lbl_804B21CC;
extern GlobalObject lbl_804B21DC;
extern GlobalObject lbl_804B21EC;
extern GlobalObject lbl_804B21FC;
extern GlobalObject lbl_804B220C;
extern GlobalObject lbl_804B221C;
extern GlobalObject lbl_804B222C;

extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A2AF;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A2B1;
extern s8 lbl_8053A2B2;
extern s8 lbl_8053A2B3;
extern s8 lbl_8053A2B4;

extern void* lbl_8053AB18;
extern u8 lbl_80498978[];

// C++ globals stay in declaration order in .bss.
#pragma cplusplus on
extern "C" {
DestructorChain lbl_804BEC38;
Vec3f lbl_804BEC44; // not used by any function of this file; type unknown, 0xC bytes
DestructorChain lbl_804BEC50;
DestructorChain lbl_804BEC5C;
DestructorChain lbl_804BEC68;
DestructorChain lbl_804BEC74;
DestructorChain lbl_804BEC80;
DestructorChain lbl_804BEC8C;
DestructorChain lbl_804BEC98;
DestructorChain lbl_804BECA4;
DestructorChain lbl_804BECB0;
}
#pragma cplusplus reset

extern void* lbl_8049F184[];
void* fn_800EB208(void* self, s16 flag);
void dtor_80084580(void* ptr);
void fn_8013F5B0(void* unused, UnkStruct_8013F5B0* arg1) {
    UnkStruct_8013F5B0_0x20* model = getModel();
    Mtx mtx;
    Mtx tmp;
    Vec3f pos;

    Mtx_copy(model->unk_0x184, mtx);
    fn_80046D7C(tmp, lbl_8053CE04, lbl_8053CE20, lbl_8053CE20);
    fn_800468F8(mtx, tmp, mtx);
    pos = arg1->unk_0xA4;
    Vec3f_scale(&pos, lbl_8053CE24);
    pos.x = lbl_8053CE00;
    fn_80046CFC(tmp, pos.x, pos.y, pos.z);
    fn_800468F8(mtx, tmp, mtx);
    fn_800468C4(mtx, model->unk_0x184);
}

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

void fn_8013F758(void) {
    lbl_8053AB18 = lbl_80498978;
    lbl_8053AB18 = lbl_8049F184;
    __register_global_object(&lbl_8053AB18, fn_8013F6F8, &lbl_804BEC38);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804BEC50);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804BEC5C);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804BEC68);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804BEC74);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804BEC80);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804BEC8C);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804BEC98);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804BECA4);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804BECB0);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8013F758_reference)(void) = fn_8013F758;

