/* Functions from 0x8007B1F4 to 0x8007B650, found by decomp-toolkit. */
#include "common.h"

#pragma readonly_strings on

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

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x0[0x18];
} OSMutex; // size 0x18

/* message to JKRAram's thread */
typedef struct JKRAramCommand {
    /* 0x00 */ s32 mType;
    /* 0x04 */ JKRAMCommand* mCommand;
} JKRAramCommand; // size 0x8

extern OSMessageQueue lbl_80498B60; // JKRAram::sMessageQueue
extern JSUPtrList lbl_8052E7E4;     // JKRAramPiece::sAramPieceCommandList
extern OSMutex lbl_8052E808;        // JKRAramPiece::mMutex
extern JKRHeap* lbl_8053A8A8;       // JKRHeap::sSystemHeap

void OSReport(const char* msg, ...);
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags);  // OSReceiveMessage
void fn_80043568(OSMutex* mutex);                                       // OSLockMutex
void fn_80043644(OSMutex* mutex);                                       // OSUnlockMutex
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);              // operator new
BOOL fn_80086F58(JSUPtrList* list, JSUPtrLink* link);                   // JSUPtrList::append
BOOL fn_80087298(JSUPtrList* list, JSUPtrLink* link);                   // JSUPtrList::remove
void fn_8008A324(const char* file, int line, const char* format, ...);  // JUTException::panic_f

JKRAMCommand* fn_8007B538(JKRAMCommand* self);                   // JKRAMCommand's constructor
JKRAMCommand* fn_8007B5A8(JKRAMCommand* self, s16 shouldDelete); // JKRAMCommand's destructor

static inline void JKRAramPiece_lock(void) {
    fn_80043568(&lbl_8052E808);
}

static inline void JKRAramPiece_unlock(void) {
    fn_80043644(&lbl_8052E808);
}

static inline JKRAMCommand* JKRAramPiece_prepareCommand(s32 direction, u32 source, u32 destination, u32 length,
                                                        void* block, void (*callback)(JKRAMCommand* command)) {
    JKRAMCommand* command = fn_8008440C(sizeof(JKRAMCommand), lbl_8053A8A8, -4);

    if (command != NULL) {
        command = fn_8007B538(command);
    }
    command->mTransferDirection = direction;
    command->mSrc = source;
    command->mDst = destination;
    command->mAramBlock = block;
    command->mDataLength = length;
    command->mCallback = callback;
    return command;
}

static inline JKRAMCommand* JKRAramPiece_orderAsync(s32 direction, u32 source, u32 destination, u32 length,
                                                    void* block, void (*callback)(JKRAMCommand* command)) {
    JKRAramCommand* message;
    JKRAMCommand* command;

    JKRAramPiece_lock();
    if ((source & 0x1F) != 0 || (destination & 0x1F) != 0) {
        OSReport("direction = %x\n", direction);
        OSReport("source = %x\n", source);
        OSReport("destination = %x\n", destination);
        OSReport("length = %x\n", length);
        fn_8008A324("JKRAramPiece.cpp", 108, "%s", "illegal address. abort.");
    }
    message = fn_8008440C(sizeof(JKRAramCommand), lbl_8053A8A8, -4);
    command = JKRAramPiece_prepareCommand(direction, source, destination, length, block, callback);
    message->mType = 1;
    message->mCommand = command;
    fn_80042F1C(&lbl_80498B60, message, 1);
    if (command->mCallback != NULL) {
        fn_80086F58(&lbl_8052E7E4, &command->mPieceLink);
    }
    JKRAramPiece_unlock();
    return command;
}

static inline BOOL JKRAramPiece_sync(JKRAMCommand* command, BOOL isNonBlocking) {
    OSMessage message;

    JKRAramPiece_lock();
    if (!isNonBlocking) {
        fn_80042FE4(&command->mMessageQueue, &message, 1);
        fn_80087298(&lbl_8052E7E4, &command->mPieceLink);
        JKRAramPiece_unlock();
        return TRUE;
    }
    if (!fn_80042FE4(&command->mMessageQueue, &message, 0)) {
        JKRAramPiece_unlock();
        return FALSE;
    }
    fn_80087298(&lbl_8052E7E4, &command->mPieceLink);
    JKRAramPiece_unlock();
    return TRUE;
}

#pragma push
#pragma use_lmw_stmw on
/* JKRAramPiece::orderSync */
BOOL fn_8007B268(s32 direction, u32 source, u32 destination, u32 length, void* block) {
    JKRAMCommand* command;
    BOOL result;

    JKRAramPiece_lock();
    command = JKRAramPiece_orderAsync(direction, source, destination, length, block, NULL);
    result = JKRAramPiece_sync(command, FALSE);
    fn_8007B5A8(command, 1);
    JKRAramPiece_unlock();
    return result;
}
#pragma pop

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

