/* Functions from 0x8007B694 to 0x8007ECD4, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JKernel. */
typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JKRHeap {
    /* 0x00 */ u8 unk_0x0[0x5C];
    /* 0x5C */ JSUPtrList mDisposerList;
} JKRHeap;

typedef struct JKRDisposer {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JKRHeap* mHeap;
    /* 0x08 */ JSUPtrLink mLink;
} JKRDisposer; // size 0x18

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct JKRDecompCommand {
    /* 0x00 */ u8 unk_0x0[0x14];
    /* 0x14 */ void (*mCallback)(u32);
    /* 0x18 */ struct JKRDecompCommand* mThis;
    /* 0x1C */ void* unk_0x1C;
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ u32 unk_0x24;
    /* 0x28 */ OSMessageQueue mMessageQueue;
    /* 0x48 */ OSMessage mMessage;
} JKRDecompCommand;

extern u8 lbl_80498D50[]; /* JKRDisposer's vtable */

void dtor_80084580(void* ptr);
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);
JKRHeap* fn_80083B50(void* ptr);
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);
u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link);

/* JSULink<T>::JSULink(T*) */
static inline JSUPtrLink* JSULink_ct(JSUPtrLink* self, void* object) {
    fn_80086E2C(self, object);
    return self;
}

JKRDecompCommand* fn_8007E668(JKRDecompCommand* self) {
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    self->mCallback = NULL;
    self->unk_0x1C = NULL;
    self->mThis = self;
    self->unk_0x20 = NULL;
    return self;
}

JKRDecompCommand* fn_8007E6B8(JKRDecompCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JKRDisposer* fn_8007E6F4(JKRDisposer* self) {
    self->vtbl = lbl_80498D50;
    fn_80086E2C(&self->mLink, self);
    self->mHeap = fn_80083B50(self);
    if (self->mHeap != NULL) {
        fn_80086F58(&self->mHeap->mDisposerList, &self->mLink);
    }
    return self;
}

JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_80498D50;
        if (self->mHeap != NULL) {
            fn_80087298(&self->mHeap->mDisposerList, &self->mLink);
        }
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

