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
