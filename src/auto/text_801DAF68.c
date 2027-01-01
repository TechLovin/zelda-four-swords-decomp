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

typedef struct UnkStruct_804C92D0 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x78];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ s16 unk_0x84;
} UnkStruct_804C92D0;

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

// This is the static initialiser of the file that holds fn_801DAC6C (text_801DAC6C.c): the instance
// that function returns comes first in the .bss.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
UnkStruct_804C92D0 lbl_804C92D0;
DestructorChain lbl_804C9358;
DestructorChain lbl_804C9364;
DestructorChain lbl_804C9370;
DestructorChain lbl_804C937C;
DestructorChain lbl_804C9388;
DestructorChain lbl_804C9394;
DestructorChain lbl_804C93A0;
DestructorChain lbl_804C93AC;
DestructorChain lbl_804C93B8;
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

void fn_801DAF68(void) {
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_804C9358);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_804C9364);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_804C9370);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_804C937C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_804C9388);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_804C9394);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_804C93A0);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_804C93AC);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_804C93B8);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_801DAF68_reference)(void) = fn_801DAF68;
