// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct DestructorChain {
    /* 0x0 */ struct DestructorChain* next;
    /* 0x4 */ void* destructor;
    /* 0x8 */ void* object;
} DestructorChain;

typedef struct GlobalObject {
    /* 0x0 */ u8 unk_0x0[0x10];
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

// This is the static initialiser of the file that holds fn_802E20D8 and fn_802E2548: the table of
// handles they share (-1 when unset) comes first in the .bss.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
s32 lbl_804D4768[0x50];
DestructorChain lbl_804D48A8;
DestructorChain lbl_804D48B4;
DestructorChain lbl_804D48C0;
DestructorChain lbl_804D48CC;
DestructorChain lbl_804D48D8;
DestructorChain lbl_804D48E4;
DestructorChain lbl_804D48F0;
DestructorChain lbl_804D48FC;
DestructorChain lbl_804D4908;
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

void fn_802E276C(void) {
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804D48A8);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804D48B4);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804D48C0);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804D48CC);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804D48D8);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804D48E4);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804D48F0);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804D48FC);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804D4908);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_802E276C_reference)(void) = fn_802E276C;
