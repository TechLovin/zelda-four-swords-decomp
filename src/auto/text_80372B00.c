// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_803717CC(void);
extern void fn_80371284(void);
extern void fn_803711F0(void);
extern void fn_8037100C(void);
extern void fn_80370C84(void);
extern void fn_80370C18(void);
extern void fn_80370A7C(void);
extern void fn_80370764(void);
extern void fn_803706AC(void);
extern void fn_803705A0(void);
extern void fn_80370508(void);
extern void fn_803704E8(void);

// Pointer-to-member constants (one object each), copied into the table at startup.
static MemberFuncPtr lbl_804AE390 = { 0, -1, fn_803717CC };
static MemberFuncPtr lbl_804AE39C = { 0, -1, fn_80371284 };
static MemberFuncPtr lbl_804AE3A8 = { 0, -1, fn_803711F0 };
static MemberFuncPtr lbl_804AE3B4 = { 0, -1, fn_8037100C };
static MemberFuncPtr lbl_804AE3C0 = { 0, -1, fn_80370C84 };
static MemberFuncPtr lbl_804AE3CC = { 0, -1, fn_80370C18 };
static MemberFuncPtr lbl_804AE3D8 = { 0, -1, fn_80370A7C };
static MemberFuncPtr lbl_804AE3E4 = { 0, -1, fn_80370764 };
static MemberFuncPtr lbl_804AE3F0 = { 0, -1, fn_803706AC };
static MemberFuncPtr lbl_804AE3FC = { 0, -1, fn_803705A0 };
static MemberFuncPtr lbl_804AE408 = { 0, -1, fn_80370508 };
static MemberFuncPtr lbl_804AE414 = { 0, -1, fn_803704E8 };
static MemberFuncPtr lbl_804AE420[12] = { 0 }; // state table of text_8037251C.c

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

// This is the static initialiser of the actor in text_8036FDAC.c - text_803727D0.c: its part offset
// tables come first in .bss. C++ keeps the objects in this order (C sorts them by first use).
#pragma cplusplus on
Vec3f lbl_8050C840[4];
Vec3f lbl_8050C870[4];
Vec3f lbl_8050C8A0[4];
Vec3f lbl_8050C8D0[4];
DestructorChain lbl_8050C900;
DestructorChain lbl_8050C90C;
DestructorChain lbl_8050C918;
DestructorChain lbl_8050C924;
DestructorChain lbl_8050C930;
DestructorChain lbl_8050C93C;
DestructorChain lbl_8050C948;
DestructorChain lbl_8050C954;
DestructorChain lbl_8050C960;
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

void fn_80372B00(void) {
    lbl_804AE420[0] = lbl_804AE390;
    lbl_804AE420[1] = lbl_804AE39C;
    lbl_804AE420[2] = lbl_804AE3A8;
    lbl_804AE420[3] = lbl_804AE3B4;
    lbl_804AE420[4] = lbl_804AE3C0;
    lbl_804AE420[5] = lbl_804AE3CC;
    lbl_804AE420[6] = lbl_804AE3D8;
    lbl_804AE420[7] = lbl_804AE3E4;
    lbl_804AE420[8] = lbl_804AE3F0;
    lbl_804AE420[9] = lbl_804AE3FC;
    lbl_804AE420[10] = lbl_804AE408;
    lbl_804AE420[11] = lbl_804AE414;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8050C900);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_8050C90C);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_8050C918);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8050C924);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_8050C930);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_8050C93C);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_8050C948);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8050C954);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_8050C960);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_80372B00_reference)(void) = fn_80372B00;
