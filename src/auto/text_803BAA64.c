// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct OSThread OSThread;

typedef struct JKRThread {
    /* 0x00 */ u8 unk_0x0[0x2C];
    /* 0x2C */ OSThread* mThreadRecord;
    /* 0x30 */ u8 unk_0x30[0x4C];
} JKRThread; // size 0x7C

extern u8 lbl_8051C1A0[]; // the memory card manager

OSThread* fn_80045214(void);                                                   // OSGetCurrentThread
JKRThread* fn_800855CC(JKRThread* self, OSThread* thread, s32 messageCount);   // JKRThread's constructor
JKRThread* fn_80085674(JKRThread* self, s16 shouldDelete);                     // JKRThread's destructor
void fn_803B9F40(void* self);                                                  // the memory card thread's loop

s32 fn_803BAA64(void) {
    JKRThread thread;

    fn_800855CC(&thread, fn_80045214(), 0);
    fn_80085674(&thread, -1);
    fn_803B9F40(lbl_8051C1A0);
    return 0;
}
