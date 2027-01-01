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

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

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
UnkBox lbl_8050ADF8[4];    // used by fn_803502CC
UnkBox lbl_8050AE38[5][2]; // used by fn_803502CC
Vec2f lbl_8050AED8[4];     // used by text_803506E0.c
DestructorChain lbl_8050AEF8;
DestructorChain lbl_8050AF04;
DestructorChain lbl_8050AF10;
DestructorChain lbl_8050AF1C;
DestructorChain lbl_8050AF28;
DestructorChain lbl_8050AF34;
DestructorChain lbl_8050AF40;
DestructorChain lbl_8050AF4C;
DestructorChain lbl_8050AF58;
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
extern const f32 lbl_805425D8;
extern const f32 lbl_8054261C;
extern const f32 lbl_80542630;
extern const f32 lbl_80542634;
extern const f32 lbl_8054265C;
extern const f32 lbl_80542660;
extern const f32 lbl_80542664;
extern const f32 lbl_80542668;
extern const f32 lbl_8054266C;
extern const f32 lbl_80542670;
extern const f32 lbl_80542674;
extern const f32 lbl_80542678;
extern const f32 lbl_8054267C;

static inline void UnkBox_Set(UnkBox* box, f32 left, f32 top, f32 right, f32 bottom) {
    box->left = left;
    box->top = top;
    box->right = right;
    box->bottom = bottom;
}

void fn_80351B84(void) {
    UnkBox_Set(&lbl_8050ADF8[0], lbl_80542630, lbl_80542630, lbl_80542634, lbl_8054265C);
    UnkBox_Set(&lbl_8050ADF8[1], lbl_80542630, lbl_80542660, lbl_80542634, lbl_80542634);
    UnkBox_Set(&lbl_8050ADF8[2], lbl_80542630, lbl_80542630, lbl_8054265C, lbl_80542634);
    UnkBox_Set(&lbl_8050ADF8[3], lbl_80542660, lbl_80542630, lbl_80542634, lbl_80542660);

    UnkBox_Set(&lbl_8050AE38[0][0], lbl_80542664, lbl_80542668, lbl_805425D8, lbl_8054266C);
    UnkBox_Set(&lbl_8050AE38[0][1], lbl_805425D8, lbl_80542670, lbl_80542674, lbl_80542678);
    UnkBox_Set(&lbl_8050AE38[1][0], lbl_80542664, lbl_80542670, lbl_805425D8, lbl_8054267C);
    UnkBox_Set(&lbl_8050AE38[1][1], lbl_805425D8, lbl_80542670, lbl_80542674, lbl_8054266C);
    UnkBox_Set(&lbl_8050AE38[2][0], lbl_80542670, lbl_80542664, lbl_80542678, lbl_805425D8);
    UnkBox_Set(&lbl_8050AE38[2][1], lbl_80542668, lbl_805425D8, lbl_8054266C, lbl_80542674);
    UnkBox_Set(&lbl_8050AE38[3][0], lbl_80542664, lbl_8054261C, lbl_805425D8, lbl_8054266C);
    UnkBox_Set(&lbl_8050AE38[3][1], lbl_805425D8, lbl_80542670, lbl_80542674, lbl_8054266C);
    UnkBox_Set(&lbl_8050AE38[4][0], lbl_80542664, lbl_80542670, lbl_805425D8, lbl_8054266C);
    UnkBox_Set(&lbl_8050AE38[4][1], lbl_805425D8, lbl_80542670, lbl_80542674, lbl_8054267C);

    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8050AEF8);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_8050AF04);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_8050AF10);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8050AF1C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_8050AF28);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_8050AF34);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_8050AF40);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8050AF4C);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_8050AF58);
        lbl_8053A2B4 = 1;
    }
}

__declspec(section ".ctors") extern void (*const fn_80351B84_reference)(void) = fn_80351B84;
