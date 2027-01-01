// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    /* 0x0 */ struct DestructorChain* next;
    /* 0x4 */ void* destructor;
    /* 0x8 */ void* object;
} DestructorChain;

typedef struct GlobalObject {
    /* 0x0 */ u8 unk_0x0[0x10];
} GlobalObject;

typedef struct OSThread {
    /* 0x000 */ u8 unk_0x000[0x318];
} OSThread; // size 0x318

// Memory card manager; fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ void* vtable;
    /* 0x0004 */ u8 unk_0x0004[0x2020 - 0x4];
} UnkStruct_8051C1A0; // the last known field ends at 0x2000, the next object starts at 0x2020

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
extern void* fn_803BAA1C(void* self, s16 flag); // the memory card manager's destructor

// This is a static initialiser: the .bss of its file holds the memory card thread and its manager.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
u8 lbl_80510E60[0x1000] __attribute__((aligned(32))); // the memory card thread's stack
OSThread lbl_80511E60;                                // the memory card thread
u8 lbl_80512180[0xA000] __attribute__((aligned(32))); // probably the card library's work area
DestructorChain lbl_8051C180;
UnkStruct_8051C1A0 lbl_8051C1A0 __attribute__((aligned(32)));
DestructorChain lbl_8051E1C0;
DestructorChain lbl_8051E1CC;
DestructorChain lbl_8051E1D8;
DestructorChain lbl_8051E1E4;
DestructorChain lbl_8051E1F0;
DestructorChain lbl_8051E1FC;
DestructorChain lbl_8051E208;
DestructorChain lbl_8051E214;
DestructorChain lbl_8051E220;
#pragma cplusplus reset

extern u8 lbl_804AFB48[]; // vtable of lbl_8051C1A0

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

void fn_803BAAB0(void) {
    lbl_8051C1A0.vtable = lbl_804AFB48;
    __register_global_object(&lbl_8051C1A0, fn_803BAA1C, &lbl_8051C180);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_8051E1C0);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_8051E1CC);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_8051E1D8);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_8051E1E4);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_8051E1F0);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_8051E1FC);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_8051E208);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_8051E214);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_8051E220);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_803BAAB0_reference)(void) = fn_803BAAB0;
