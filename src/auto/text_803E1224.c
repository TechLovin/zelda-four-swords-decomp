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

extern void fn_803DF2B4(void);
extern void fn_803DEC44(void);
extern void fn_803DE58C(void);
extern void fn_803DE05C(void);
extern void fn_803DD970(void);
extern void fn_803DD93C(void);
extern void fn_803DD8E8(void);
extern void fn_803DD764(void);

extern void fn_803DD760(void);
extern void fn_803DD3E0(void);
extern void fn_803DD3DC(void);
extern void fn_803DD1A4(void);
extern void fn_803DD1A0(void);
extern void fn_803DD19C(void);

// Pointer-to-member constants (one object each), copied into the tables at startup.
static MemberFuncPtr lbl_804B0508 = { 0, -1, fn_803DF2B4 };
static MemberFuncPtr lbl_804B0514 = { 0, -1, fn_803DEC44 };
static MemberFuncPtr lbl_804B0520 = { 0, -1, fn_803DE58C };
static MemberFuncPtr lbl_804B052C = { 0, -1, fn_803DE05C };
static MemberFuncPtr lbl_804B0538 = { 0, -1, fn_803DD970 };
static MemberFuncPtr lbl_804B0544 = { 0, -1, fn_803DD93C };
static MemberFuncPtr lbl_804B0550 = { 0, -1, fn_803DD8E8 };
static MemberFuncPtr lbl_804B055C = { 0, -1, fn_803DD764 };
static MemberFuncPtr lbl_804B0568[8] = { 0 }; // state table of text_803DF810.c
static MemberFuncPtr lbl_804B05C8 = { 0, -1, fn_803DD760 };
static MemberFuncPtr lbl_804B05D4 = { 0, -1, fn_803DD3E0 };
static MemberFuncPtr lbl_804B05E0 = { 0, -1, fn_803DD3DC };
static MemberFuncPtr lbl_804B05EC = { 0, -1, fn_803DD1A4 };
static MemberFuncPtr lbl_804B05F8 = { 0, -1, fn_803DD1A0 };
static MemberFuncPtr lbl_804B0604 = { 0, -1, fn_803DD19C };
static MemberFuncPtr lbl_804B0610 = { 0, -1, fn_803DD19C };
static MemberFuncPtr lbl_804B061C = { 0, -1, fn_803DD19C };
static MemberFuncPtr lbl_804B0628[8] = { 0 }; // state table of text_803DF624.c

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

// C++ keeps the objects in this order (C sorts them by first use).
#pragma cplusplus on
DestructorChain lbl_80528468;
DestructorChain lbl_80528474;
DestructorChain lbl_80528480;
DestructorChain lbl_8052848C;
DestructorChain lbl_80528498;
DestructorChain lbl_805284A4;
DestructorChain lbl_805284B0;
DestructorChain lbl_805284BC;
DestructorChain lbl_805284C8;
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

void fn_803E1224(void) {
    lbl_804B0568[0] = lbl_804B0508;
    lbl_804B0568[1] = lbl_804B0514;
    lbl_804B0568[2] = lbl_804B0520;
    lbl_804B0568[3] = lbl_804B052C;
    lbl_804B0568[4] = lbl_804B0538;
    lbl_804B0568[5] = lbl_804B0544;
    lbl_804B0568[6] = lbl_804B0550;
    lbl_804B0568[7] = lbl_804B055C;
    lbl_804B0628[0] = lbl_804B05C8;
    lbl_804B0628[1] = lbl_804B05D4;
    lbl_804B0628[2] = lbl_804B05E0;
    lbl_804B0628[3] = lbl_804B05EC;
    lbl_804B0628[4] = lbl_804B05F8;
    lbl_804B0628[5] = lbl_804B0604;
    lbl_804B0628[6] = lbl_804B0610;
    lbl_804B0628[7] = lbl_804B061C;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_80528468);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_80528474);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_80528480);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8052848C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_80528498);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_805284A4);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_805284B0);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_805284BC);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_805284C8);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_803E1224_reference)(void) = fn_803E1224;
