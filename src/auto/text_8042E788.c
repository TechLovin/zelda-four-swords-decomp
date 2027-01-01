// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink;

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList;

extern void* __register_global_object(void* object, void* destructor, void* registration);

JSUPtrList* fn_8042EAE4(JSUPtrList* self);
JSUPtrList* fn_8042EAB4(JSUPtrList* self);
JSUPtrList* fn_8042EA84(JSUPtrList* self);
JSUPtrList* fn_8042EA54(JSUPtrList* self);
JSUPtrList* fn_8042EA24(JSUPtrList* self);
JSUPtrList* fn_8042E9F4(JSUPtrList* self);
JSUPtrList* fn_8042E9C4(JSUPtrList* self);
JSUPtrList* fn_8042E994(JSUPtrList* self);
JSUPtrList* fn_8042E964(JSUPtrList* self);

extern void* fn_80021D0C(JSUPtrList* self, s16 flag);
extern void* fn_80021CB8(JSUPtrList* self, s16 flag);
extern void* fn_80021C64(JSUPtrList* self, s16 flag);
extern void* fn_80021C10(JSUPtrList* self, s16 flag);
extern void* fn_80021BBC(JSUPtrList* self, s16 flag);
extern void* fn_80021B68(JSUPtrList* self, s16 flag);
extern void* fn_80021B14(JSUPtrList* self, s16 flag);
extern void* fn_80021AC0(JSUPtrList* self, s16 flag);
extern void* fn_80021A6C(JSUPtrList* self, s16 flag);

// This is the static initialiser of the THP player (text_804283D4.c): that file's .bss comes first,
// its objects are declared there.
// C++ keeps them in this order (C sorts them by first use).
#pragma cplusplus on
u8 lbl_8052A540[0x199C] __attribute__((aligned(32)));
DestructorChain lbl_8052BEDC;
DestructorChain lbl_8052BEE8;
DestructorChain lbl_8052BEF4;
DestructorChain lbl_8052BF00;
DestructorChain lbl_8052BF0C;
DestructorChain lbl_8052BF18;
DestructorChain lbl_8052BF24;
DestructorChain lbl_8052BF30;
DestructorChain lbl_8052BF3C;
#pragma cplusplus reset

extern JSUPtrList lbl_804B21AC;
extern JSUPtrList lbl_804B21BC;
extern JSUPtrList lbl_804B21CC;
extern JSUPtrList lbl_804B21DC;
extern JSUPtrList lbl_804B21EC;
extern JSUPtrList lbl_804B21FC;
extern JSUPtrList lbl_804B220C;
extern JSUPtrList lbl_804B221C;
extern JSUPtrList lbl_804B222C;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
extern s8 lbl_8053A2AF;
extern s8 lbl_8053A2B0;
extern s8 lbl_8053A2B1;
extern s8 lbl_8053A2B2;
extern s8 lbl_8053A2B3;
extern s8 lbl_8053A2B4;

void fn_8042E788(void) {
    if (!lbl_8053A2AC) {
        __register_global_object(fn_8042EAE4(&lbl_804B21AC), fn_80021D0C, &lbl_8052BEDC);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        __register_global_object(fn_8042EAB4(&lbl_804B21BC), fn_80021CB8, &lbl_8052BEE8);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        __register_global_object(fn_8042EA84(&lbl_804B21CC), fn_80021C64, &lbl_8052BEF4);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        __register_global_object(fn_8042EA54(&lbl_804B21DC), fn_80021C10, &lbl_8052BF00);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        __register_global_object(fn_8042EA24(&lbl_804B21EC), fn_80021BBC, &lbl_8052BF0C);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        __register_global_object(fn_8042E9F4(&lbl_804B21FC), fn_80021B68, &lbl_8052BF18);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        __register_global_object(fn_8042E9C4(&lbl_804B220C), fn_80021B14, &lbl_8052BF24);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        __register_global_object(fn_8042E994(&lbl_804B221C), fn_80021AC0, &lbl_8052BF30);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        __register_global_object(fn_8042E964(&lbl_804B222C), fn_80021A6C, &lbl_8052BF3C);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8042E788_reference)(void) = fn_8042E788;
