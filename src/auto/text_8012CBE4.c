// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_8012C334(void);
extern void fn_8012C170(void);
extern void fn_8012C030(void);
extern void fn_8012BE2C(void);
extern void fn_8012BC40(void);
extern void fn_8012B218(void);
extern void fn_8012B0D8(void);
extern void fn_8012B02C(void);
extern void fn_8012AA84(void);
extern void fn_8012A9A0(void);
extern void fn_8012A8C0(void);

// Pointer-to-member constants (one object each), copied into the table at startup.
static MemberFuncPtr lbl_8049E668 = { 0, -1, fn_8012C334 };
static MemberFuncPtr lbl_8049E674 = { 0, -1, fn_8012C170 };
static MemberFuncPtr lbl_8049E680 = { 0, -1, fn_8012C030 };
static MemberFuncPtr lbl_8049E68C = { 0, -1, fn_8012BE2C };
static MemberFuncPtr lbl_8049E698 = { 0, -1, fn_8012BC40 };
static MemberFuncPtr lbl_8049E6A4 = { 0, -1, fn_8012B218 };
static MemberFuncPtr lbl_8049E6B0 = { 0, -1, fn_8012B0D8 };
static MemberFuncPtr lbl_8049E6BC = { 0, -1, fn_8012B02C };
static MemberFuncPtr lbl_8049E6C8 = { 0, -1, fn_8012AA84 };
static MemberFuncPtr lbl_8049E6D4 = { 0, -1, fn_8012A9A0 };
static MemberFuncPtr lbl_8049E6E0 = { 0, -1, fn_8012A8C0 };
static MemberFuncPtr lbl_8049E6EC[11] = { 0 }; // state table of fn_8012C73C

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

// C++ keeps the .bss in this order (C sorts it by first use).
#pragma cplusplus on
static Vec3f lbl_804BD790[4]; // positions set up by fn_8012C334
static u8 lbl_804BD7C0[0x30];
static DestructorChain lbl_804BD7F0;
static DestructorChain lbl_804BD7FC;
static DestructorChain lbl_804BD808;
static DestructorChain lbl_804BD814;
static DestructorChain lbl_804BD820;
static DestructorChain lbl_804BD82C;
static DestructorChain lbl_804BD838;
static DestructorChain lbl_804BD844;
static DestructorChain lbl_804BD850;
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

void fn_8012CBE4(void) {
    lbl_8049E6EC[0] = lbl_8049E668;
    lbl_8049E6EC[1] = lbl_8049E674;
    lbl_8049E6EC[2] = lbl_8049E680;
    lbl_8049E6EC[3] = lbl_8049E68C;
    lbl_8049E6EC[4] = lbl_8049E698;
    lbl_8049E6EC[5] = lbl_8049E6A4;
    lbl_8049E6EC[6] = lbl_8049E6B0;
    lbl_8049E6EC[7] = lbl_8049E6BC;
    lbl_8049E6EC[8] = lbl_8049E6C8;
    lbl_8049E6EC[9] = lbl_8049E6D4;
    lbl_8049E6EC[10] = lbl_8049E6E0;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804BD7F0);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804BD7FC);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804BD808);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804BD814);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804BD820);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804BD82C);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804BD838);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804BD844);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804BD850);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8012CBE4_reference)(void) = fn_8012CBE4;
