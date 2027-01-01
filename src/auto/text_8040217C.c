// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef void* OSMessage;

typedef struct OSThread {
    /* 0x000 */ u8 unk_0x0[0x318];
} OSThread; // size 0x318

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

/* The thread's job queue */
typedef struct UnkThreadParam_80401FEC {
    /* 0x00 */ OSMessageQueue mMessageQueue;
    /* 0x20 */ OSMessage mMessage;
    /* 0x24 */ OSMutex mMutex;
    /* 0x3C */ void* mHead;
    /* 0x40 */ void* mTail;
} UnkThreadParam_80401FEC; // size 0x44

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
void fn_80043530(OSMutex* mutex);                                      /* OSInitMutex */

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
OSThread lbl_80528980;
u8 lbl_80528CA0[0x1000] __attribute__((aligned(32))); // thread stack
UnkThreadParam_80401FEC lbl_80529CA0;
DestructorChain lbl_80529CE4;
DestructorChain lbl_80529CF0;
DestructorChain lbl_80529CFC;
DestructorChain lbl_80529D08;
DestructorChain lbl_80529D14;
DestructorChain lbl_80529D20;
DestructorChain lbl_80529D2C;
DestructorChain lbl_80529D38;
DestructorChain lbl_80529D44;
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

static inline void UnkThreadParam_ct(UnkThreadParam_80401FEC* self) {
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    fn_80043530(&self->mMutex);
    self->mHead = NULL;
    self->mTail = NULL;
}

void fn_8040217C(void) {
    UnkThreadParam_ct(&lbl_80529CA0);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_80529CE4);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_80529CF0);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_80529CFC);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_80529D08);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_80529D14);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_80529D20);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_80529D2C);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_80529D38);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_80529D44);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_8040217C_reference)(void) = fn_8040217C;
