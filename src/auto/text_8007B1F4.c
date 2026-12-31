/* Functions from 0x8007B1F4 to 0x8007B650, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

/* JSystem's JKernel: JKRAramPiece. */
typedef struct JKRHeap JKRHeap;
typedef struct JKRDecompCommand JKRDecompCommand;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue; // size 0x20

typedef struct ARQRequest {
    /* 0x00 */ u8 unk_0x0[0x20];
} ARQRequest; // size 0x20

typedef void (*ARQCallback)(u32 request);

typedef struct JKRAMCommand {
    /* 0x00 */ ARQRequest mRequest;
    /* 0x20 */ JSUPtrLink mPieceLink;
    /* 0x30 */ JSUPtrLink unk_0x30;
    /* 0x40 */ s32 mTransferDirection; /* 0: main RAM to ARAM, 1: ARAM to main RAM */
    /* 0x44 */ u32 mDataLength;
    /* 0x48 */ u32 mSrc;
    /* 0x4C */ u32 mDst;
    /* 0x50 */ void* mAramBlock;
    /* 0x54 */ u32 unk_0x54;
    /* 0x58 */ void (*mCallback)(struct JKRAMCommand* command);
    /* 0x5C */ OSMessageQueue* unk_0x5C;
    /* 0x60 */ s32 unk_0x60;
    /* 0x64 */ JKRDecompCommand* mDecompCommand;
    /* 0x68 */ OSMessageQueue mMessageQueue;
    /* 0x88 */ OSMessage mMessage;
    /* 0x8C */ void* unk_0x8C;
    /* 0x90 */ void* unk_0x90;
    /* 0x94 */ void* unk_0x94;
} JKRAMCommand; // size 0x98

void DCInvalidateRange(void* addr, u32 length);
void fn_80040F90(void* addr, u32 size);                                  // DCStoreRange
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);   // OSInitMessageQueue
s32 fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);    // OSSendMessage
void fn_80051B58(ARQRequest* request, u32 owner, u32 type, u32 priority, u32 source, u32 dest, u32 length,
                 ARQCallback callback);                                  // ARQPostRequest
void fn_8007E20C(JKRDecompCommand* command);                             // JKRDecomp::sendCommand
void fn_800838F4(void* ptr, JKRHeap* heap);                              // JKRHeap::free
JSUPtrLink* fn_80086E2C(JSUPtrLink* self, void* object);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);

void fn_8007B490(u32 request); // JKRAramPiece::doneDMA

static inline JSUPtrLink* JSULink_ct(JSUPtrLink* self, void* object) {
    fn_80086E2C(self, object);
    return self;
}


extern void* fn_80086EDC(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8007B1F4(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_80086EDC(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void fn_8007B418(JKRAMCommand* command); // JKRAramPiece::startDMA
void fn_8007B248(JKRAMCommand* command) {
    fn_8007B418(command);
}

void fn_8007B418(JKRAMCommand* command) {
    if (command->mTransferDirection == 1) {
        DCInvalidateRange((void*)command->mDst, command->mDataLength);
    } else {
        fn_80040F90((void*)command->mSrc, command->mDataLength);
    }
    fn_80051B58(&command->mRequest, 0, command->mTransferDirection, 0, command->mSrc, command->mDst,
                command->mDataLength, fn_8007B490);
}

void fn_8007B490(u32 request) {
    JKRAMCommand* command = (JKRAMCommand*)request;

    if (command->mTransferDirection == 1) {
        DCInvalidateRange((void*)command->mDst, command->mDataLength);
    }

    if (command->unk_0x60 != 0) {
        if (command->unk_0x60 == 2) {
            fn_8007E20C(command->mDecompCommand);
        }
        return;
    }

    if (command->mCallback != NULL) {
        command->mCallback(command);
    } else if (command->unk_0x5C != NULL) {
        fn_80042F1C(command->unk_0x5C, command, 0);
    } else {
        fn_80042F1C(&command->mMessageQueue, command, 0);
    }
}

JKRAMCommand* fn_8007B538(JKRAMCommand* self) {
    fn_80086E2C(&self->mPieceLink, self);
    fn_80086E2C(&self->unk_0x30, self);
    fn_80042EBC(&self->mMessageQueue, &self->mMessage, 1);
    self->mCallback = NULL;
    self->unk_0x5C = NULL;
    self->unk_0x60 = 0;
    self->unk_0x8C = NULL;
    self->unk_0x90 = NULL;
    self->unk_0x94 = NULL;
    return self;
}

JKRAMCommand* fn_8007B5A8(JKRAMCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self->unk_0x8C != NULL) {
            dtor_80084580(self->unk_0x8C);
        }
        if (self->unk_0x90 != NULL) {
            dtor_80084580(self->unk_0x90);
        }
        if (self->unk_0x94 != NULL) {
            fn_800838F4(self->unk_0x94, NULL);
        }
        if (&self->unk_0x30 != NULL) {
            fn_80086E44(&self->unk_0x30, 0);
        }
        if (&self->mPieceLink != NULL) {
            fn_80086E44(&self->mPieceLink, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

