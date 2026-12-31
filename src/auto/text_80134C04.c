// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JUTException {
    /* 0x00 */ u8 unk_0x00[0x84];
    /* 0x84 */ void* mGamePad; /* JUTGamePad*, or -1 to read every port */
    /* 0x88 */ s32 mPadPort;
} JUTException;

extern JUTException* lbl_8053A900; /* JUTException::sErrorManager */
extern const u16 lbl_804655FC[];   /* button sequence, 0-terminated */

void fn_8008C308(s32 timeout);                                      /* JUTException::waitTime */
BOOL fn_8008B8B4(JUTException* self, u32* trigger, u32* button);    /* JUTException::readPad */

static inline void JUTException_setGamePad(JUTException* self, void* gamePad, s32 port) {
    self->mGamePad = gamePad;
    self->mPadPort = port;
}

void fn_80134C04(void) {
    u32 trigger;
    s32 i = 0;

    fn_8008C308(200);
    JUTException_setGamePad(lbl_8053A900, (void*)-1, -1);

    while (lbl_804655FC[i] != 0) {
        fn_8008C308(100);
        fn_8008B8B4(lbl_8053A900, &trigger, NULL);
        if (trigger != 0) {
            if (trigger == lbl_804655FC[i]) {
                i++;
            } else {
                i = 0;
            }
        }
    }

    JUTException_setGamePad(lbl_8053A900, NULL, -1);
}
