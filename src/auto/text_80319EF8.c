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

// Pointer to member function, as the compiler lays it out.
typedef struct MemberFuncPtr {
    s32 thisDelta;
    s32 vtblOffset;
    void* func;
} MemberFuncPtr;

extern void fn_80319658(void);
extern void fn_803190E0(void);
extern void fn_80318D74(void);
extern void fn_80318B84(void);
extern void fn_803187F4(void);
extern void fn_803185A8(void);
extern void fn_8031825C(void);
extern void fn_80317F18(void);
extern void fn_803193B4(void);

// Pointer-to-member constants (one object each), copied into the table at startup.
static MemberFuncPtr lbl_804AAE68 = { 0, -1, fn_80319658 };
static MemberFuncPtr lbl_804AAE74 = { 0, -1, fn_803190E0 };
static MemberFuncPtr lbl_804AAE80 = { 0, -1, fn_80318D74 };
static MemberFuncPtr lbl_804AAE8C = { 0, -1, fn_80318B84 };
static MemberFuncPtr lbl_804AAE98 = { 0, -1, fn_803187F4 };
static MemberFuncPtr lbl_804AAEA4 = { 0, -1, fn_803185A8 };
static MemberFuncPtr lbl_804AAEB0 = { 0, -1, fn_8031825C };
static MemberFuncPtr lbl_804AAEBC = { 0, -1, fn_80317F18 };
static MemberFuncPtr lbl_804AAEC8 = { 0, -1, fn_803193B4 };
static MemberFuncPtr lbl_804AAED4[9] = { 0 };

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

static DestructorChain lbl_805081F8;
static DestructorChain lbl_80508204;
static DestructorChain lbl_80508210;
static DestructorChain lbl_8050821C;
static DestructorChain lbl_80508228;
static DestructorChain lbl_80508234;
static DestructorChain lbl_80508240;
static DestructorChain lbl_8050824C;
static DestructorChain lbl_80508258;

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

void fn_80319EF8(void) {
    lbl_804AAED4[0] = lbl_804AAE68;
    lbl_804AAED4[1] = lbl_804AAE74;
    lbl_804AAED4[2] = lbl_804AAE80;
    lbl_804AAED4[3] = lbl_804AAE8C;
    lbl_804AAED4[4] = lbl_804AAE98;
    lbl_804AAED4[5] = lbl_804AAEA4;
    lbl_804AAED4[6] = lbl_804AAEB0;
    lbl_804AAED4[7] = lbl_804AAEBC;
    lbl_804AAED4[8] = lbl_804AAEC8;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_805081F8);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_80508204);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_80508210);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8050821C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_80508228);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_80508234);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_80508240);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8050824C);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_80508258);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_80319EF8_reference)(void) = fn_80319EF8;
