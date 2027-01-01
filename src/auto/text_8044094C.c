// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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

extern void fn_8043D034(void);
extern void fn_8043CF40(void);
extern void fn_8043CEA0(void);
extern void fn_8043CDA0(void);

// C++ puts the names in .rodata (C puts them in .data, before the tables).
#pragma cplusplus on
// Texture names.
const char* lbl_804B1810[4] = {
    "kk_mainRank_01.bti",
    "kk_mainRank_02.bti",
    "kk_mainRank_03.bti",
    "kk_mainRank_04.bti",
};

// Texture names: world, level.
const char* lbl_804B1820[8 * 4] = {
    "w01_01.bti", "w01_02.bti", "w01_03.bti", "w01_04.bti", // world 1
    "w02_01.bti", "w02_02.bti", "w02_03.bti", "w02_04.bti", // world 2
    "w03_01.bti", "w03_02.bti", "w03_03.bti", "w03_04.bti", // world 3
    "w04_01.bti", "w04_02.bti", "w04_03.bti", "w04_04.bti", // world 4
    "w05_01.bti", "w05_02.bti", "w05_03.bti", "w05_04.bti", // world 5
    "w06_01.bti", "w06_02.bti", "w06_03.bti", "w06_04.bti", // world 6
    "w07_01.bti", "w07_02.bti", "w07_03.bti", "w07_04.bti", // world 7
    "w08_01.bti", "w08_02.bti", "w08_03.bti", "w08_04.bti", // world 8
};
#pragma cplusplus reset

// Pointer-to-member constants (one object each), copied into the state table at startup.
static MemberFuncPtr lbl_804B18A0 = { 0, -1, fn_8043D034 };
static MemberFuncPtr lbl_804B18AC = { 0, -1, fn_8043CF40 };
static MemberFuncPtr lbl_804B18B8 = { 0, -1, fn_8043CEA0 };
static MemberFuncPtr lbl_804B18C4 = { 0, -1, fn_8043CDA0 };
MemberFuncPtr lbl_804B18D0[4] = { 0 };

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
u8 lbl_8052C5D8[0x18]; // contents unknown
u8 lbl_8052C5F0[0x10]; // contents unknown
DestructorChain lbl_8052C600;
DestructorChain lbl_8052C60C;
DestructorChain lbl_8052C618;
DestructorChain lbl_8052C624;
DestructorChain lbl_8052C630;
DestructorChain lbl_8052C63C;
DestructorChain lbl_8052C648;
DestructorChain lbl_8052C654;
DestructorChain lbl_8052C660;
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

void fn_8044094C(void) {
    lbl_804B18D0[0] = lbl_804B18A0;
    lbl_804B18D0[1] = lbl_804B18AC;
    lbl_804B18D0[2] = lbl_804B18B8;
    lbl_804B18D0[3] = lbl_804B18C4;
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8052C600);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_8052C60C);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_8052C618);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8052C624);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_8052C630);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_8052C63C);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_8052C648);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8052C654);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_8052C660);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8044094C_reference)(void) = fn_8044094C;
