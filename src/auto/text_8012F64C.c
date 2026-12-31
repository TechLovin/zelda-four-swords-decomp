// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef void* OSMessage;
typedef struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
} OSMessageQueue;
typedef struct JKRDecompCommand {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ u8* mSrcBuffer;
    /* 0x08 */ u8* mDstBuffer;
    /* 0x0C */ u32 mSrcLength;
    /* 0x10 */ u32 mDstLength;
    /* 0x14 */ void (*mCallback)(u32);
    /* 0x18 */ struct JKRDecompCommand* mThis;
    /* 0x1C */ OSMessageQueue* unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ void* mAMCommand;
    /* 0x28 */ OSMessageQueue mMessageQueue;
    /* 0x48 */ OSMessage mMessage;
} JKRDecompCommand;


void dtor_80084580(void* ptr);
JKRDecompCommand* fn_8012F64C(JKRDecompCommand* self, s16 shouldDelete);
JKRDecompCommand* fn_8012F64C(JKRDecompCommand* self, s16 shouldDelete) {
    if (self != NULL) {
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
