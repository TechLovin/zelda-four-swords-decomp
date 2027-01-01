// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct DestructorChain {
    /* 0x0 */ struct DestructorChain* next;
    /* 0x4 */ void* destructor;
    /* 0x8 */ void* object;
} DestructorChain;

typedef struct GlobalObject {
    /* 0x0 */ u8 unk_0x0[0x10];
} GlobalObject;

typedef struct UnkStruct_803B950C {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u8 unk_0x0C[0x59 - 0xC];
    /* 0x59 */ u8 unk_0x59;
    /* 0x5A */ u8 unk_0x5A[0x5C - 0x5A];
    /* 0x5C */ u8 unk_0x5C;
    /* 0x5D */ u8 unk_0x5D[0x68 - 0x5D];
    /* 0x68 */ u8 unk_0x68;
    /* 0x69 */ u8 unk_0x69;
    /* 0x6A */ u8 unk_0x6A[0xC8 - 0x6A];
} UnkStruct_803B950C; // size 0xC8

typedef struct UnkBuffer_8050EC80 {
    /* 0x000 */ u8 unk_0x000[0x9C4];
} UnkBuffer_8050EC80;

/* the save data */
typedef struct UnkStruct_8050EC80 {
    /* 0x0000 */ void* vtable;
    /* 0x0008 */ u64 mCardSerial;
    /* 0x0010 */ s32 mIndex;
    /* 0x0014 */ u8 unk_0x0014[0x20 - 0x14];
    /* 0x0020 */ UnkStruct_803B950C mFiles[3];
    /* 0x0278 */ u8 unk_0x0278[0x280 - 0x278];
    /* 0x0280 */ UnkBuffer_8050EC80 mBuffers[3];
    /* 0x1FCC */ u8 unk_0x1FCC[0x1FE0 - 0x1FCC];
} UnkStruct_8050EC80; // size 0x1FE0

typedef struct UnkStruct_803B9160 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ s32 unk_0x04[0x36];
} UnkStruct_803B9160; // size 0xDC

void* memset(void* dst, int val, u32 n);
extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void* fn_803B94C4(void* self, s16 flag);
extern UnkStruct_803B9160* fn_803B9160(UnkStruct_803B9160* self);
extern void* fn_803B95D4(void* self, s16 flag);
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
DestructorChain lbl_8050EC60;
UnkStruct_8050EC80 lbl_8050EC80 __attribute__((aligned(32)));
DestructorChain lbl_80510C60;
UnkStruct_803B9160 lbl_80510C6C;
DestructorChain lbl_80510D48;
DestructorChain lbl_80510D54;
DestructorChain lbl_80510D60;
DestructorChain lbl_80510D6C;
DestructorChain lbl_80510D78;
DestructorChain lbl_80510D84;
DestructorChain lbl_80510D90;
DestructorChain lbl_80510D9C;
DestructorChain lbl_80510DA8;
#pragma cplusplus reset

extern u8 lbl_804AFB30[]; /* vtable */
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

/* fn_803B950C: resets a save file */
static inline void resetFile(UnkStruct_803B950C* self, UnkBuffer_8050EC80* buffer) {
    memset(self, 0, sizeof(UnkStruct_803B950C));
    memset(buffer, 0, sizeof(UnkBuffer_8050EC80));
    self->unk_0x5C = 1;
    self->unk_0x59 = 50;
    self->mFlags |= 0x4;
    self->mFlags |= 0x40;
    self->mFlags |= 0x400;
    self->mFlags |= 0x4000;
    self->mFlags |= 0x40000;
    self->mFlags |= 0x400000;
    self->mFlags |= 0x4000000;
    self->mFlags |= 0x20000000;
    self->unk_0x68 = 1;
    self->unk_0x69 = 1;
}

static inline UnkStruct_8050EC80* initSaveData(UnkStruct_8050EC80* self) {
    s32 i;

    self->vtable = lbl_804AFB30;
    self->mIndex = 0;
    self->mCardSerial = 0;
    for (i = 0; i < 3; i++) {
        resetFile(&self->mFiles[i], &self->mBuffers[i]);
    }
    return self;
}

void fn_803B961C(void) {
    __register_global_object(initSaveData(&lbl_8050EC80), fn_803B94C4, &lbl_8050EC60);
    __register_global_object(fn_803B9160(&lbl_80510C6C), fn_803B95D4, &lbl_80510C60);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, fn_80021D0C, &lbl_80510D48);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, fn_80021CB8, &lbl_80510D54);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, fn_80021C64, &lbl_80510D60);
        lbl_8053A2AE = 1;
    }
    if (!lbl_8053A2AF) {
        fn_80028974(&lbl_804B21DC);
        __register_global_object(&lbl_804B21DC, fn_80021C10, &lbl_80510D6C);
        lbl_8053A2AF = 1;
    }
    if (!lbl_8053A2B0) {
        fn_80028974(&lbl_804B21EC);
        __register_global_object(&lbl_804B21EC, fn_80021BBC, &lbl_80510D78);
        lbl_8053A2B0 = 1;
    }
    if (!lbl_8053A2B1) {
        fn_80028974(&lbl_804B21FC);
        __register_global_object(&lbl_804B21FC, fn_80021B68, &lbl_80510D84);
        lbl_8053A2B1 = 1;
    }
    if (!lbl_8053A2B2) {
        fn_80028974(&lbl_804B220C);
        __register_global_object(&lbl_804B220C, fn_80021B14, &lbl_80510D90);
        lbl_8053A2B2 = 1;
    }
    if (!lbl_8053A2B3) {
        fn_80028974(&lbl_804B221C);
        __register_global_object(&lbl_804B221C, fn_80021AC0, &lbl_80510D9C);
        lbl_8053A2B3 = 1;
    }
    if (!lbl_8053A2B4) {
        fn_80028974(&lbl_804B222C);
        __register_global_object(&lbl_804B222C, fn_80021A6C, &lbl_80510DA8);
        lbl_8053A2B4 = 1;
    }
}
__declspec(section ".ctors") extern void (*const fn_803B961C_reference)(void) = fn_803B961C;
