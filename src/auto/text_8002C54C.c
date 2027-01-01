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

/* JAudio2's JASDsp::TChannel */
typedef struct JASDspTChannel {
    /* 0x000 */ u16 mIsActive;
    /* 0x002 */ u16 mIsFinished;
    /* 0x004 */ u16 mPitch;
    /* 0x006 */ u8 unk_0x6[0x8 - 0x6];
    /* 0x008 */ u16 unk_0x8;
    /* 0x00A */ u8 unk_0xA[0xC - 0xA];
    /* 0x00C */ u16 mPauseFlag;
    /* 0x00E */ u8 unk_0xE[0x10 - 0xE];
    /* 0x010 */ u16 mMixer[8][4];
    /* 0x050 */ u16 unk_0x50;
    /* 0x052 */ u16 unk_0x52;
    /* 0x054 */ u16 unk_0x54;
    /* 0x056 */ u16 unk_0x56;
    /* 0x058 */ u16 unk_0x58;
    /* 0x05A */ u8 unk_0x5A[0x60 - 0x5A];
    /* 0x060 */ u16 unk_0x60;
    /* 0x062 */ u8 unk_0x62[0x64 - 0x62];
    /* 0x064 */ u16 unk_0x64;
    /* 0x066 */ u16 unk_0x66;
    /* 0x068 */ u32 unk_0x68;
    /* 0x06C */ u8 unk_0x6C[0x78 - 0x6C];
    /* 0x078 */ u16 unk_0x78[4];
    /* 0x080 */ u16 unk_0x80[20];
    /* 0x0A8 */ u16 unk_0xA8[4];
    /* 0x0B0 */ s16 unk_0xB0[16];
    /* 0x0D0 */ u8 unk_0xD0[0x100 - 0xD0];
    /* 0x100 */ u16 unk_0x100;
    /* 0x102 */ u16 unk_0x102;
    /* 0x104 */ s16 unk_0x104;
    /* 0x106 */ s16 unk_0x106;
    /* 0x108 */ u16 mFilterMode;
    /* 0x10A */ u16 mForcedStop;
    /* 0x10C */ u32 unk_0x10C;
    /* 0x110 */ u32 unk_0x110;
    /* 0x114 */ u32 unk_0x114;
    /* 0x118 */ u32 unk_0x118;
    /* 0x11C */ u32 unk_0x11C;
    /* 0x120 */ s16 mFirFilterParams[8];
    /* 0x130 */ u8 unk_0x130[0x148 - 0x130];
    /* 0x148 */ s16 mIirFilterParams[8];
    /* 0x158 */ u8 unk_0x158[0x180 - 0x158];
} JASDspTChannel; // size 0x180

/* JAudio2's JASWaveInfo */
typedef struct JASWaveInfo {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mBaseKey;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 mOffsetStart;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ s32* unk_0x24;
} JASWaveInfo; // size 0x28

extern const u8 lbl_8053B124[8]; // samples per block of each wave format
extern const u8 lbl_8053B12C[8]; // bytes per block of each wave format

/* JAudio2's JASLfo */
typedef struct JASLfo {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ f32 mPhase;
    /* 0x0C */ f32 mDepth;
    /* 0x10 */ f32 mPitch;
    /* 0x14 */ u16 mDelay;
    /* 0x16 */ u16 mDelayCounter;
} JASLfo; // size 0x18

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

extern JASLfo lbl_8052E318;        // JASLfo::sFreeRunLfo
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries

typedef void (*DSPCallback)(void);

JASDSPChannel* fn_8002C880(s32 priority); // JASDSPChannel::getLowestActive

extern const u16 lbl_8045D080[12]; // mixer bus connect table

extern JASDSPChannel* lbl_8053A328;  // JASDSPChannel::sDspChannels
extern JASDspTChannel* lbl_8053A330; // JASDsp::CH_BUF
extern f32 lbl_8053A338;             // DSP mixer level
extern u8 lbl_8053A33C;              // first boot flag
extern s8 lbl_8053A33D;              // init guard of lbl_8053A33C
extern const f32 lbl_8053B120;       // 4.0f

void fn_80039C80(f32 level);
void fn_80039D60(DSPCallback requestCallback);

struct JKRHeap;
extern struct JKRHeap* lbl_8053A2C0; // JASDram

void* fn_80084514(u32 size, struct JKRHeap* heap, s32 alignment);            /* operator new[] */
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
void fn_8002C95C(JASDSPChannel* self);     // JASDSPChannel::updateProc
void fn_8002CDCC(u32 index);               // JASDsp::syncFrame
JASDspTChannel* fn_8002CE60(s32 index);    // JASDsp::getDSPHandle
void fn_8002D0C8(JASDspTChannel* self);
void fn_8002D104(JASDspTChannel* self);
void fn_8002D1A4(JASDspTChannel* self);
void fn_8002D1B0(JASDspTChannel* self);
void fn_8002D1C0(JASDspTChannel* self);
u8 fn_8002D1CC(JASDspTChannel* self);
void fn_8002D410(JASDspTChannel* self);

/* callback type 2; a negative result (or no callback) resets the priority */
static inline void JASDSPChannel_notifyStop(JASDSPChannel* self) {
    s32 result;

    if (self->mCallback != NULL) {
        result = self->mCallback(2, NULL, self->mCallbackData);
    } else {
        result = -1;
    }
    if (result < 0) {
        self->mPriority = -1;
    }
}

/* JAudio2's JASDsp::FxBuf */
typedef struct JASDspFxBuf {
    /* 0x00 */ u16 mEnabled;
    /* 0x02 */ u16 unk_0x2;
    /* 0x04 */ s16* mBuffer;
    /* 0x08 */ u16 unk_0x8;
    /* 0x0A */ s16 unk_0xA;
    /* 0x0C */ u16 unk_0xC;
    /* 0x0E */ s16 unk_0xE;
    /* 0x10 */ s16 unk_0x10[8];
} JASDspFxBuf; // size 0x20

/* JAudio2's JASDsp::FxlineConfig_ */
typedef struct JASDspFxlineConfig {
    /* 0x00 */ u8 mEnabled;
    /* 0x02 */ u16 unk_0x2;
    /* 0x04 */ s16 unk_0x4;
    /* 0x06 */ u16 unk_0x6;
    /* 0x08 */ s16 unk_0x8;
    /* 0x0C */ u32 unk_0xC;
    /* 0x10 */ s16 unk_0x10[8];
} JASDspFxlineConfig; // size 0x20

#define DSP_CHANNEL_MAX 64
#define DSP_FXLINE_MAX 4

extern JASDspFxBuf* lbl_8053A334; // JASDsp::FX_BUF
extern const s16 lbl_8045CB40[];  // JASDsp::DSPADPCM_FILTER
extern const s16 lbl_8045CB80[];  // JASDsp::DSPRES_FILTER

void DCInvalidateRange(void* addr, u32 length);
void DCFlushRange(void* addr, u32 length);
void fn_80027B18(void* ptr, u32 size);                               // JASCalc::bzero
void fn_80039C00(u32 arg0, u32 arg1, u32 arg2, u32 arg3, u32 arg4);  // DsetupTable
BOOL fn_8002CF5C(u8 index, s16* buffer, JASDspFxlineConfig* config); // JASDsp::setFXLine
void fn_8002D434(JASDspTChannel* self);                              // JASDsp::TChannel::initFilter

extern const u16 lbl_80491958[]; // JASDsp::SEND_TABLE

#pragma cplusplus on
extern "C" {
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};
#pragma cplusplus reset

void fn_8002C54C(UnkStruct_8002C54C* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 0;
}

JASDSPChannel* fn_8002C55C(JASDSPChannel* self) {
    self->mStatus = 1;
    self->mPriority = -1;
    self->mFlags = 0;
    self->unk_0xC = 0;
    self->mCallback = NULL;
    self->mCallbackData = NULL;
    self->mChannel = NULL;
    return self;
}

void fn_8002C588(JASDSPChannel* self) {
    self->mCallback = NULL;
    self->mCallbackData = NULL;
}

void fn_8002C598(JASDSPChannel* self) {
    self->mFlags |= 1;
}

void fn_8002C5A8(JASDSPChannel* self) {
    if (self->mCallback != NULL) {
        self->mCallback(3, NULL, self->mCallbackData);
    }
    self->mCallback = NULL;
    self->mCallbackData = NULL;
    self->mPriority = -1;
    self->mFlags &= ~1;
    if (self->mStatus == 0) {
        self->mFlags |= 2;
        self->mStatus = 2;
    }
}

void fn_8002C630(void) {
    s32 i;

    lbl_8053A328 = (JASDSPChannel*)fn_800671B0(fn_80084514(64 * sizeof(JASDSPChannel) + 0x10, lbl_8053A2C0, 0x20),
                                               (void*)fn_8002C55C, NULL, sizeof(JASDSPChannel), 64);
    for (i = 0; i < 64; i++) {
        lbl_8053A328[i].mChannel = fn_8002CE60(i);
    }
}

JASDSPChannel* fn_8002C6B4(u8 priority, JASDSPChannelCallback callback, void* data) {
    JASDSPChannel* channel = fn_8002C880(priority);

    if (channel == NULL) {
        return NULL;
    }
    fn_8002C5A8(channel);
    channel->mPriority = priority;
    channel->unk_0xC = 0;
    channel->mCallback = callback;
    channel->mCallbackData = data;
    return channel;
}

JASDSPChannel* fn_8002C790(u8 priority, JASDSPChannelCallback callback, void* data) {
    JASDSPChannel* channel = fn_8002C880(priority);

    if (channel == NULL) {
        return NULL;
    }
    channel->mStatus = 1;
    fn_8002C5A8(channel);
    channel->mPriority = priority;
    channel->unk_0xC = 0;
    channel->mCallback = callback;
    channel->mCallbackData = data;
    return channel;
}

void fn_8002C874(void *arg0, u8 arg1) {
    M2C_FIELD(arg0, s16 *, 4) = (s16) arg1;
}

JASDSPChannel* fn_8002C880(s32 priority) {
    s16 lowestPriority = 0xFF;
    s32 lowestIndex = -1;
    u32 longest = 0;
    s32 i;

    for (i = 0; i < 64; i++) {
        s16 channelPriority = lbl_8053A328[i].mPriority;
        if (channelPriority < 0) {
            return &lbl_8053A328[i];
        }
        if (channelPriority <= priority && channelPriority <= lowestPriority) {
            if (channelPriority != lowestPriority || lbl_8053A328[i].unk_0xC > longest) {
                longest = lbl_8053A328[i].unk_0xC;
                lowestIndex = i;
                lowestPriority = channelPriority;
            }
        }
    }
    if (lowestIndex < 0) {
        return NULL;
    }
    return &lbl_8053A328[lowestIndex];
}

void fn_8002C95C(JASDSPChannel* self) {
    s32 result;
    u8 updated;

    if (fn_8002D1CC(self->mChannel)) {
        self->mFlags &= ~2;
        if (self->mStatus == 0) {
            JASDSPChannel_notifyStop(self);
        }
        self->mStatus = 1;
        fn_8002D1B0(self->mChannel);
        fn_8002D410(self->mChannel);
        return;
    }
    if (self->mFlags & 2) {
        self->mFlags &= ~2;
        fn_8002D1C0(self->mChannel);
        fn_8002D410(self->mChannel);
        return;
    }
    if (self->mStatus == 2) {
        return;
    }
    if ((self->mFlags & 1) && self->mStatus == 1) {
        self->mFlags &= ~1;
        self->mStatus = 0;
        fn_8002D0C8(self->mChannel);
        if (self->mCallback != NULL) {
            result = self->mCallback(1, self->mChannel, self->mCallbackData);
        } else {
            result = 0;
        }
        if (result < 0) {
            self->mStatus = 1;
            JASDSPChannel_notifyStop(self);
            fn_8002D410(self->mChannel);
            return;
        }
        fn_8002D104(self->mChannel);
        fn_8002D410(self->mChannel);
        return;
    }
    if (self->mStatus == 1) {
        return;
    }
    updated = FALSE;
    if (self->mCallback != NULL) {
        result = self->mCallback(0, self->mChannel, self->mCallbackData);
        updated = TRUE;
    } else {
        result = 0;
    }
    if (result < 0) {
        self->mStatus = 1;
        JASDSPChannel_notifyStop(self);
        fn_8002D1A4(self->mChannel);
        fn_8002D410(self->mChannel);
        return;
    }
    self->unk_0xC++;
    if (updated) {
        fn_8002D410(self->mChannel);
    }
}

/* like fn_8002C880, but only among channels with status 0 and a priority below 0x7F */
static inline JASDSPChannel* JASDSPChannel_getLowestActive(void) {
    s16 lowestPriority = 0xFF;
    s32 lowestIndex = -1;
    u32 longest = 0;
    s32 i;

    for (i = 0; i < 64; i++) {
        JASDSPChannel* channel = &lbl_8053A328[i];
        if (channel->mStatus == 0) {
            s16 channelPriority = channel->mPriority;
            if (channelPriority < 0x7F && channelPriority <= lowestPriority) {
                if (channelPriority != lowestPriority || channel->unk_0xC > longest) {
                    longest = channel->unk_0xC;
                    lowestIndex = i;
                    lowestPriority = channelPriority;
                }
            }
        }
    }
    if (lowestIndex < 0) {
        return NULL;
    }
    return &lbl_8053A328[lowestIndex];
}

void fn_8002CB9C(void) {
    u32 i;

    for (i = 0; i < 64; i++) {
        if ((i & 0xF) == 0 && i != 0) {
            fn_8002CDCC((i - 1) >> 4);
        }
        fn_8002C95C(&lbl_8053A328[i]);
    }
    fn_8002CDCC(3);
}

BOOL fn_8002CC10(void) {
    JASDSPChannel* channel = JASDSPChannel_getLowestActive();

    if (channel == NULL) {
        return FALSE;
    }
    fn_8002C5A8(channel);
    return TRUE;
}

JASDSPChannel* fn_8002CD70(u32 index) {
    return &lbl_8053A328[index];
}

void fn_8002CD80(DSPCallback callback) {
    if (!lbl_8053A33D) {
        lbl_8053A33C = TRUE;
        lbl_8053A33D = TRUE;
    }
    if (lbl_8053A33C) {
        fn_80039D60(callback);
        lbl_8053A33C = FALSE;
    }
}

void fn_80039B80(u32 index);
void fn_8002CDCC(u32 index) {
    fn_80039B80(index);
}

void fn_80039FC0(void);
void fn_8002CDEC(void) {
    fn_80039FC0();
}

void fn_8003A440(void);
void fn_8002CE0C(void) {
    fn_8003A440();
}

void fn_8002CE2C(f32 level) {
    lbl_8053A338 = level;
    level *= lbl_8053B120;
    fn_80039C80(level);
}

f32 fn_8002CE58(void) {
    extern f32 lbl_8053A338;
    return lbl_8053A338;
}

JASDspTChannel* fn_8002CE60(s32 index) {
    return &lbl_8053A330[index];
}

void fn_8002CE70(void) {
    DCInvalidateRange(lbl_8053A330, DSP_CHANNEL_MAX * sizeof(JASDspTChannel));
}

void fn_8002CE98(void) {
    u8 i;

    lbl_8053A330 = fn_80084514(DSP_CHANNEL_MAX * sizeof(JASDspTChannel), lbl_8053A2C0, 0x20);
    lbl_8053A334 = fn_80084514(DSP_FXLINE_MAX * sizeof(JASDspFxBuf), lbl_8053A2C0, 0x20);
    fn_80027B18(lbl_8053A330, DSP_CHANNEL_MAX * sizeof(JASDspTChannel));
    fn_80027B18(lbl_8053A334, DSP_FXLINE_MAX * sizeof(JASDspFxBuf));
    for (i = 0; i < DSP_FXLINE_MAX; i++) {
        fn_8002CF5C(i, NULL, NULL);
    }
    fn_80039C00(DSP_CHANNEL_MAX, (u32)lbl_8053A330, (u32)lbl_8045CB80, (u32)lbl_8045CB40, (u32)lbl_8053A334);
    DCFlushRange(lbl_8053A330, DSP_CHANNEL_MAX * sizeof(JASDspTChannel));
    DCFlushRange(lbl_8053A334, DSP_FXLINE_MAX * sizeof(JASDspFxBuf));
}

#pragma cplusplus on
extern "C" BOOL fn_8002CF5C(u8 index, s16* buffer, JASDspFxlineConfig* config) {
    JASDspFxBuf* fxBuf = &lbl_8053A334[index];
    JASCriticalSection cs;

    fxBuf->mEnabled = 0;
    if (config != NULL) {
        fxBuf->unk_0xA = config->unk_0x4;
        fxBuf->unk_0x8 = lbl_80491958[config->unk_0x2];
        fxBuf->unk_0xE = config->unk_0x8;
        fxBuf->unk_0xC = lbl_80491958[config->unk_0x6];
        fxBuf->unk_0x2 = config->unk_0xC;
        for (int i = 0; i < 8; i++) {
            fxBuf->unk_0x10[i] = config->unk_0x10[i];
        }
    }
    if (buffer != NULL && config != NULL) {
        u32 size = config->unk_0xC * (80 * sizeof(s16));
        fxBuf->mBuffer = buffer;
        fn_80027B18(buffer, size);
        DCFlushRange(buffer, size);
    } else if (config == NULL || buffer != NULL) {
        fxBuf->mBuffer = buffer;
    }
    if (fxBuf->mBuffer != NULL) {
        fxBuf->mEnabled = config->mEnabled;
    } else {
        fxBuf->mEnabled = 0;
    }
    DCFlushRange(fxBuf, sizeof(JASDspFxBuf));
    return TRUE;
}
#pragma cplusplus reset

void fn_8002D0C8(JASDspTChannel* self) {
    self->mPauseFlag = 0;
    self->mIsFinished = 0;
    self->mForcedStop = 0;
    self->mIsActive = 0;
    self->unk_0x58 = 0;
    self->unk_0x68 = 0;
    fn_8002D434(self);
}

void fn_8002D104(JASDspTChannel* self) {
    s32 i;

    self->unk_0x10C = 0;
    self->unk_0x60 = 0;
    self->unk_0x8 = 1;
    self->unk_0x66 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x78[i] = 0;
        self->unk_0xA8[i] = 0;
    }
    for (i = 0; i < 20; i++) {
        self->unk_0x80[i] = 0;
    }
    self->mIsActive = 1;
}

void fn_8002D1A4(JASDspTChannel* self) {
    self->mIsActive = 0;
}

void fn_8002D1B0(JASDspTChannel* self) {
    self->mIsFinished = 0;
    self->mIsActive = 0;
}

void fn_8002D1C0(JASDspTChannel* self) {
    self->mForcedStop = 1;
}

u8 fn_8002D1CC(JASDspTChannel* self) {
    return self->mIsFinished != 0;
}

void fn_8002D1E0(JASDspTChannel* __restrict self, const JASWaveInfo* __restrict info, u32 address, u32 startSample) {
    s32 i;

    self->unk_0x118 = address;
    self->unk_0x64 = lbl_8053B124[info->unk_0x00];
    self->unk_0x100 = lbl_8053B12C[info->unk_0x00];
    self->unk_0x68 = 0;
    if (self->unk_0x100 >= 4) {
        self->unk_0x11C = info->unk_0x1C;
        self->unk_0x102 = info->unk_0x10;
        if (self->unk_0x102 != 0) {
            if (startSample == 1) {
                startSample = info->unk_0x14;
            }
            self->unk_0x110 = info->unk_0x14;
            self->unk_0x114 = info->unk_0x18;
            self->unk_0x104 = info->unk_0x20;
            self->unk_0x106 = info->unk_0x22;
        } else {
            self->unk_0x114 = self->unk_0x11C;
        }
        if (startSample != 0 && self->unk_0x114 > startSample) {
            switch (info->unk_0x00) {
            case 0:
            case 1:
                self->unk_0x68 = startSample;
                self->unk_0x118 += startSample * self->unk_0x100 >> 4;
                self->unk_0x110 -= startSample;
                self->unk_0x114 -= startSample;
                break;
            case 2:
            case 3:
                self->unk_0x68 = startSample;
                break;
            }
        }
        for (i = 0; i < 16; i++) {
            self->unk_0xB0[i] = 0;
        }
    }
}

void fn_8002D330(JASDspTChannel* self, u16 param) {
    self->unk_0x118 = 0;
    self->unk_0x64 = 0x10;
    self->unk_0x100 = param;
}

void fn_8002D348(JASDspTChannel* self) {
    if (self->unk_0x58 != 0) {
        self->unk_0x54 = self->unk_0x56;
    } else {
        self->unk_0x54 = 0;
        self->unk_0x58 = 1;
    }
}

void fn_8002D374(JASDspTChannel* self, u16 volume, u8 pan, u8 dolby, u8 fxmix) {
    self->unk_0x50 = (pan << 8) | dolby;
    self->unk_0x52 = (fxmix << 8) | (fxmix << 1);
    self->unk_0x56 = volume;
    self->unk_0x58 = 1;
}

extern void DCFlushRange(void* addr, u32 length);
void fn_8002D3A0(JASDspTChannel* self, u16 pitch) {
    if (pitch >= 0x7FFF) {
        pitch = 0x7FFF;
    }
    self->mPitch = pitch;
}

void fn_8002D3B8(JASDspTChannel* self, u8 index, s16 volume) {
    u16* mixer = self->mMixer[index];
    mixer[2] = volume;
    mixer[1] = volume;
    mixer[3] = 0;
}

void fn_8002D3D8(JASDspTChannel* self, u8 index, s16 volume) {
    if (self->mForcedStop == 0) {
        u16* mixer = self->mMixer[index];
        mixer[1] = volume;
        mixer[3] &= 0xFF;
    }
}

void fn_8002D404(void *arg0, u8 arg1) {
    M2C_FIELD(arg0, s16 *, 0xC) = (s16) arg1;
}

void fn_8002D410(JASDspTChannel* self) {
    DCFlushRange(self, sizeof(JASDspTChannel));
}

void fn_8002D434(JASDspTChannel* self) {
    s32 i;

    for (i = 0; i < 8; i++) {
        self->mFirFilterParams[i] = 0;
    }
    self->mFirFilterParams[0] = 0x7FFF;
    for (i = 0; i < 8; i++) {
        self->mIirFilterParams[i] = 0;
    }
    self->mIirFilterParams[0] = 0x7FFF;
    self->mIirFilterParams[4] = 0;
}

void fn_8002D48C(JASDspTChannel* self, u16 mode) {
    u8 type = mode & 0x20;
    u8 value = mode & 0x1F;

    if (type) {
        if (value > 0x14) {
            value = 0x14;
        }
    } else if (value > 0x18) {
        value = 0x18;
    }
    self->mFilterMode = type + value;
}

void fn_8002D4C4(JASDspTChannel* self, s16* params) {
    s32 i;
    for (i = 0; i < 8; i++) {
        self->mIirFilterParams[i] = params[i];
    }
}

void fn_8002D508(JASDspTChannel* self, s16* params) {
    s32 i;
    for (i = 0; i < 8; i++) {
        self->mFirFilterParams[i] = params[i];
    }
}

void fn_8002D54C(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x150) = arg1;
}

void fn_8002D554(JASDspTChannel* self, u8 index, u8 bus) {
    u16* mixer = self->mMixer[index];
    mixer[0] = lbl_8045D080[bus];
}

u16 fn_8002D574(u32 index) {
    JASDspTChannel* channel = fn_8002CE60(index * 16);
    u16 mask = 0;
    s32 i;
    for (i = 0; i < 16; i++) {
        mask <<= 1;
        if (channel->mIsActive != 0) {
            mask |= 1;
        }
        channel++;
    }
    return mask;
}

void fn_8002D604(JASLfo* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = 1;
    self->mPhase = 0.0f;
    self->mDepth = 0.0f;
    self->mPitch = 1.0f;
    self->mDelay = 0;
    self->mDelayCounter = 0;
}

/* sine of a phase in turns (0.0f - 1.0f) */
static inline f32 JASLfo_sin(f32 phase) {
    if (phase < 0.0f) {
        return -lbl_8052EBC0[(s32)(-2048.0f * phase) & 0x7FF].sin;
    }
    return lbl_8052EBC0[(s32)(2048.0f * phase) & 0x7FF].sin;
}

f32 fn_8002D634(JASLfo* self) {
    if (self->mDelayCounter != 0) {
        return 0.0f;
    }
    if (0.0f == self->mDepth) {
        return 0.0f;
    }
    return self->mDepth * JASLfo_sin(self->mPhase);
}

void fn_8002D6C8(JASLfo* self, f32 delta) {
    if (self->mDelayCounter != 0) {
        self->mDelayCounter--;
        return;
    }
    self->mPhase += delta * (1.0f / 72.0f * self->mPitch);
    if (self->mPhase >= 1.0f) {
        self->mPhase -= 1.0f;
    }
}

void fn_8002D718(JASLfo* self) {
    self->mDelayCounter = self->mDelay;
    switch (self->unk_0x4) {
    case 0:
        self->mPhase = lbl_8052E318.mPhase;
        break;
    case 1:
        self->mPhase = 0.0f;
        break;
    }
}

