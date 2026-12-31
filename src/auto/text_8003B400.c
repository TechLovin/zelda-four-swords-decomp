/* Functions from 0x8003B400 to 0x8003B6A8, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio setup code, written in C: the class layouts below are its members. */
typedef struct JKRHeap JKRHeap;

typedef struct JASMemChunk {
    /* 0x00 */ struct JASMemChunk* mNext;
} JASMemChunk;

typedef struct JASGenericMemPool {
    /* 0x00 */ JASMemChunk* mFreeList;
    /* 0x04 */ s32 mFreeCount;
    /* 0x08 */ s32 mTotalCount;
    /* 0x0C */ u32 mUsedMax;
} JASGenericMemPool; // size 0x10

/* Parameters for starting JAS, the low-level driver. */
typedef struct JAU_JASInitializer {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ u32 unk_0x4;
    /* 0x08 */ u32 unk_0x8;
    /* 0x0C */ s32 mAudioThreadPriority;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C; /* object count of the pool lbl_804B21BC */
    /* 0x20 */ s32 unk_0x20; /* object count of the pool lbl_804B21AC */
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ u32 unk_0x30;
} JAU_JASInitializer; // size 0x34

/* Object counts of the sound interface's memory pools. */
typedef struct JAU_JAIInitializer {
    /* 0x00 */ s32 unk_0x0; /* pool lbl_804B222C */
    /* 0x04 */ s32 unk_0x4; /* pool lbl_804B221C */
    /* 0x08 */ s32 unk_0x8; /* pool lbl_804B21FC */
    /* 0x0C */ s32 unk_0xC; /* pool lbl_804B220C */
} JAU_JAIInitializer; // size 0x10

extern JASGenericMemPool lbl_804B21FC;
extern JASGenericMemPool lbl_804B220C;
extern JASGenericMemPool lbl_804B221C;
extern JASGenericMemPool lbl_804B222C;
extern JKRHeap* lbl_8053A2C0; /* JASDram */
extern const f32 lbl_8053B2A8; /* 1.0f */

void fn_800289FC(JASGenericMemPool* self, u32 size, s32 count); /* JASGenericMemPool::newMemPool */
s32 fn_80083A3C(JKRHeap* heap);                                 /* JKRHeap::getFreeSize */

void fn_8003B400(JAU_JASInitializer* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
    self->unk_0x14 = -1;
    self->unk_0x18 = -1;
    self->unk_0x8 = 0x1000;
    self->mAudioThreadPriority = 3;
    self->unk_0x10 = 2;
    self->unk_0x1C = 0x80;
    self->unk_0x2C = lbl_8053B2A8;
    self->unk_0x24 = 0x2760;
    self->unk_0x28 = 2;
    self->unk_0x20 = 0;
    self->unk_0x30 = 0;
}

void fn_8003B5FC(JAU_JAIInitializer* self) {
    self->unk_0x0 = 100;
    self->unk_0x4 = 4;
    self->unk_0x8 = 2;
    self->unk_0xC = 16;
}

void fn_8003B620(JAU_JAIInitializer* self) {
    fn_80083A3C(lbl_8053A2C0);
    fn_800289FC(&lbl_804B21FC, 0x2C8, self->unk_0x8);
    fn_800289FC(&lbl_804B221C, 0x3B4, self->unk_0x4);
    fn_800289FC(&lbl_804B222C, 0x340, self->unk_0x0);
    fn_800289FC(&lbl_804B220C, 0x64, self->unk_0xC);
    fn_80083A3C(lbl_8053A2C0);
}

