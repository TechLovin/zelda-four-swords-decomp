// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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

// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
Vec2f lbl_804D56A8[17];
Vec2f lbl_804D5730[17];
DestructorChain lbl_804D57B8;
DestructorChain lbl_804D57C4;
DestructorChain lbl_804D57D0;
DestructorChain lbl_804D57DC;
DestructorChain lbl_804D57E8;
DestructorChain lbl_804D57F4;
DestructorChain lbl_804D5800;
DestructorChain lbl_804D580C;
DestructorChain lbl_804D5818;
#pragma cplusplus reset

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

static inline void Vec2f_Set(Vec2f* vec, f32 x, f32 y) {
    vec->x = x;
    vec->y = y;
}

void fn_802EAD78(void) {
    Vec2f_Set(&lbl_804D56A8[0], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[1], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[2], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[3], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[4], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[5], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[6], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[7], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[8], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[9], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[10], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[11], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[12], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[13], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[14], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[15], 50.0f, 40.0f);
    Vec2f_Set(&lbl_804D56A8[16], 50.0f, 40.0f);

    Vec2f_Set(&lbl_804D5730[0], 2740.0f, 1726.0f);
    Vec2f_Set(&lbl_804D5730[1], 2000.0f, 100.0f);
    Vec2f_Set(&lbl_804D5730[2], 250.0f, 100.0f);
    Vec2f_Set(&lbl_804D5730[3], 612.0f, 520.0f);
    Vec2f_Set(&lbl_804D5730[4], 330.0f, 3286.0f);
    Vec2f_Set(&lbl_804D5730[5], 1170.0f, 1728.0f);
    Vec2f_Set(&lbl_804D5730[6], 1890.0f, 310.0f);
    Vec2f_Set(&lbl_804D5730[7], 768.0f, 3250.0f);
    Vec2f_Set(&lbl_804D5730[8], 1744.0f, 2520.0f);
    Vec2f_Set(&lbl_804D5730[9], 768.0f, 2850.0f);
    Vec2f_Set(&lbl_804D5730[10], 768.0f, 690.0f);
    Vec2f_Set(&lbl_804D5730[11], 768.0f, 1710.0f);
    Vec2f_Set(&lbl_804D5730[12], 768.0f, 2200.0f);
    Vec2f_Set(&lbl_804D5730[13], 1600.0f, 1344.0f);
    Vec2f_Set(&lbl_804D5730[14], 1280.0f, 3215.0f);
    Vec2f_Set(&lbl_804D5730[15], 768.0f, 3700.0f);
    Vec2f_Set(&lbl_804D5730[16], 664.0f, 3704.0f);

    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804D57B8);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804D57C4);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804D57D0);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804D57DC);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804D57E8);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804D57F4);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804D5800);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804D580C);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804D5818);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_802EAD78_reference)(void) = fn_802EAD78;
