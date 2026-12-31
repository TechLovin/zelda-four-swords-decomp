// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef void* OSMessage;

typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x00[0x20];
} OSMessageQueue; // size 0x20

typedef struct OSThread {
    /* 0x000 */ u8 unk_0x000[0x318];
} OSThread; // size 0x318

#define DECODE_THREAD_STACK_SIZE 0x64000

/* A worker thread with a queue in each direction; lbl_8053AE84 is its only instance. */
typedef struct UnkThread_8042A7FC {
    /* 0x00000 */ void* vtable;
    /* 0x00004 */ BOOL mCreated;
    /* 0x00008 */ OSThread mThread;
    /* 0x00320 */ u8 mStack[DECODE_THREAD_STACK_SIZE];
    /* 0x64320 */ OSMessageQueue mQueue1;
    /* 0x64340 */ OSMessageQueue mQueue2;
    /* 0x64360 */ OSMessage mMessages1[3];
    /* 0x6436C */ OSMessage mMessages2[3];
    /* 0x64378 */ BOOL unk_0x64378;
} UnkThread_8042A7FC;

extern void* lbl_804B15DC[3]; // vtable
extern UnkThread_8042A7FC* lbl_8053AE84;

void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count);     // OSInitMessageQueue
s32 fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags);      // OSSendMessage
s32 fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags);     // OSReceiveMessage
BOOL fn_8004581C(OSThread* thread, void* (*func)(void*), void* param, void* stack, u32 stackSize, s32 priority,
                 u16 attribute);                                           // OSCreateThread
void* fn_8042E5FC(void* param);
void* fn_8042E624(void* param);

void fn_80429DE0(void) {

}

void fn_8042A74C(UnkThread_8042A7FC* self, OSMessage message) {
    fn_80042F1C(&self->mQueue1, message, 0);
}

OSMessage fn_8042A778(UnkThread_8042A7FC* self) {
    OSMessage message;

    fn_80042FE4(&self->mQueue1, &message, 1);
    return message;
}

UnkThread_8042A7FC* fn_8042A7FC(UnkThread_8042A7FC* self) {
    self->vtable = lbl_804B15DC;
    lbl_8053AE84 = self;
    self->mCreated = FALSE;
    return self;
}

