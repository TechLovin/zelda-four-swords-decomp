// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct OSThread OSThread;
typedef struct JUTXfb JUTXfb;

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FCC];
    /* 0x1FCC */ s32 mCommand;
} UnkStruct_8051C1A0;

extern JUTXfb* lbl_8053A998; // JUTXfb::sManager
extern UnkStruct_8051C1A0 lbl_8051C1A0;

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void OSCancelThread(OSThread* thread);
void LCDisable(void);
OSThread* fn_80045214(void);                       // OSGetCurrentThread
void fn_8004C228(void);                            // VIWaitForRetrace
void fn_8004CF18(void);                            // VIFlush
void fn_8004D0C4(BOOL black);                      // VISetBlack
OSThread* fn_8005A400(void);                       // GXSetCurrentGXThread
OSThread* fn_8005A44C(void);                       // GXGetCurrentGXThread
void fn_8005BA0C(void);                            // GXFlush
void fn_8005BBD4(void);                            // GXAbortFrame
void fn_8005BDDC(void);                            // GXDrawDone
void (*fn_8005C094(void (*callback)(void)))(void); // GXSetDrawDoneCallback
void fn_8008D8E4(void);
void fn_80092AF0(void);
void fn_8009304C(JUTXfb* self);

void fn_802B1558(void) {
    OSThread* gxThread;
    BOOL level;

    fn_8009304C(lbl_8053A998);
    fn_8008D8E4();
    fn_8004C228();
    fn_8004C228();

    gxThread = fn_8005A44C();
    level = OSDisableInterrupts();
    if (gxThread != fn_80045214()) {
        OSCancelThread(gxThread);
        fn_8005A400();
    }
    fn_8005BA0C();
    fn_8005BBD4();
    fn_8005BDDC();
    OSRestoreInterrupts(level);

    fn_80092AF0();
    fn_8005C094(NULL);
    fn_8004D0C4(TRUE);
    fn_8004CF18();
    fn_8004C228();

    while (lbl_8051C1A0.mCommand != 0) {
        fn_8004C228();
    }
    LCDisable();
}
