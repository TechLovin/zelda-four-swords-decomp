// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct OSThread OSThread;
typedef struct JUTXfb JUTXfb;

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FCC];
    /* 0x1FCC */ s32 mCommand;
} UnkStruct_8051C1A0;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x216];
    /* 0x216 */ u8 unk_0x216[0x20]; // kept at 0x80700000 across a reset
    /* 0x236 */ u8 unk_0x236[0x11E];
} UnkStruct_80529DEC; // size 0x354

extern JUTXfb* lbl_8053A998; // JUTXfb::sManager
extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern UnkStruct_80529DEC lbl_80529DEC;

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void OSCancelThread(OSThread* thread);
void OSResetSystem(int reset, u32 resetCode, BOOL forceMenu);
void LCDisable(void);
BOOL __PADDisableRecalibration(BOOL disable);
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

static inline void saveResetData(void) {
    int i;
    int j;
    int index = 0;

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            u8* dst = (u8*)0x80700000 + index;
            u8* src = lbl_80529DEC.unk_0x216 + index;
            *dst = *src;
            index++;
        }
    }
}

void fn_802B1BE0(void* self, int reset, u32 resetCode, u8 forceMenu) {
    OSThread* gxThread;
    BOOL level;
    int i;
    int j;
    int index;

    __PADDisableRecalibration(FALSE);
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

    lbl_80529DEC.unk_0x216[5] = 0xA5;
    index = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 8; j++) {
            u8 value = lbl_80529DEC.unk_0x216[index];
            ((u8*)0x80700000)[index] = value;
            index++;
        }
    }

    OSResetSystem(reset, resetCode, forceMenu);
    while (TRUE) {
        fn_8004C228();
    }
}
