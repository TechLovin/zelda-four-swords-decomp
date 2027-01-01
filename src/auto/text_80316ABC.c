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

extern void fn_80315EE8(void);
extern void fn_80315C84(void);
extern void fn_80315C80(void);
extern void fn_80313C20(void);
extern void fn_80315864(void);
extern void fn_80315460(void);
extern void fn_80315080(void);
extern void fn_80314B1C(void);
extern void fn_803146DC(void);
extern void fn_803142E4(void);
extern void fn_80313D7C(void);

// Pointer-to-member constants (one object each), copied into the table at startup.
static MemberFuncPtr lbl_804AAC58 = { 0, -1, fn_80315EE8 };
static MemberFuncPtr lbl_804AAC64 = { 0, -1, fn_80315C84 };
static MemberFuncPtr lbl_804AAC70 = { 0, -1, fn_80315C80 };
static MemberFuncPtr lbl_804AAC7C = { 0, -1, fn_80313C20 };
static MemberFuncPtr lbl_804AAC88 = { 0, -1, fn_80315864 };
static MemberFuncPtr lbl_804AAC94 = { 0, -1, fn_80315460 };
static MemberFuncPtr lbl_804AACA0 = { 0, -1, fn_80315080 };
static MemberFuncPtr lbl_804AACAC = { 0, -1, fn_80314B1C };
static MemberFuncPtr lbl_804AACB8 = { 0, -1, fn_803146DC };
static MemberFuncPtr lbl_804AACC4 = { 0, -1, fn_803142E4 };
static MemberFuncPtr lbl_804AACD0 = { 0, -1, fn_80313D7C };
static MemberFuncPtr lbl_804AACDC[11] = { 0 }; // state table of fn_80316754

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

static DestructorChain lbl_80507EF8;
static DestructorChain lbl_80507F04;
static DestructorChain lbl_80507F10;
static DestructorChain lbl_80507F1C;
static DestructorChain lbl_80507F28;
static DestructorChain lbl_80507F34;
static DestructorChain lbl_80507F40;
static DestructorChain lbl_80507F4C;
static DestructorChain lbl_80507F58;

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

void fn_80316ABC(void) {
    lbl_804AACDC[0] = lbl_804AAC58;
    lbl_804AACDC[1] = lbl_804AAC64;
    lbl_804AACDC[2] = lbl_804AAC70;
    lbl_804AACDC[3] = lbl_804AAC7C;
    lbl_804AACDC[4] = lbl_804AAC88;
    lbl_804AACDC[5] = lbl_804AAC94;
    lbl_804AACDC[6] = lbl_804AACA0;
    lbl_804AACDC[7] = lbl_804AACAC;
    lbl_804AACDC[8] = lbl_804AACB8;
    lbl_804AACDC[9] = lbl_804AACC4;
    lbl_804AACDC[10] = lbl_804AACD0;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_80507EF8);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_80507F04);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_80507F10);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_80507F1C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_80507F28);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_80507F34);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_80507F40);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_80507F4C);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_80507F58);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_80316ABC_reference)(void) = fn_80316ABC;
