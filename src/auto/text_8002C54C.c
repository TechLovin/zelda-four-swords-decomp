/* Functions from 0x8002C54C to 0x8002D758, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8002C54C {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} UnkStruct_8002C54C;

typedef s32 (*JASDSPChannelCallback)(u32 type, void* channel, void* data);

/* JAudio2's JASDSPChannel */
typedef struct JASDSPChannel {
    /* 0x00 */ s32 mStatus;
    /* 0x04 */ s16 mPriority;
    /* 0x08 */ u32 mFlags;
    /* 0x0C */ u32 unk_0xC;
    /* 0x10 */ JASDSPChannelCallback mCallback;
    /* 0x14 */ void* mCallbackData;
    /* 0x18 */ void* mChannel;
} JASDSPChannel; // size 0x1C

void fn_8002C54C(UnkStruct_8002C54C* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
}
