/* Functions from 0x8003189C to 0x80032FC0, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: JASAramStream (names inferred from JAudio2). */
#pragma cplusplus on

typedef void* OSMessage;

struct OSMessageQueue {
    /* 0x00 */ u8 unk_0x0[0x20];
}; // size 0x20

struct JASTaskThread;

extern "C" const u32 lbl_80539BD8[2]; /* JASWaveInfo::one (name inferred) */

/* JAudio2's JASWaveInfo */
struct JASWaveInfo {
    JASWaveInfo() {
        mBaseKey = 60;
        unk_0x24 = lbl_80539BD8;
    }

    /* 0x00 */ u8 mFormat;
    /* 0x01 */ u8 mBaseKey;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 mOffsetStart;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 unk_0x18;
    /* 0x1C */ u32 unk_0x1C;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ const u32* unk_0x24;
}; // size 0x28

struct JASChannelParams {
    void operator=(const JASChannelParams& other) {
        mVolume = other.mVolume;
        mPitch = other.mPitch;
        unk_0x08 = other.unk_0x08;
        mPan = other.mPan;
        mFxMix = other.mFxMix;
        mDolby = other.mDolby;
    }

    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mPitch;
    /* 0x08 */ f32 unk_0x08;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mFxMix;
    /* 0x14 */ f32 mDolby;
}; // size 0x18

/* JAudio2's JASChannel */
struct JASChannel {
    /* 0x000 */ u8 unk_0x0[0x98];
    /* 0x098 */ u16 mPriority;
    /* 0x09C */ JASChannelParams mParams;
    /* 0x0B4 */ f32 mSoundVolume;
    /* 0x0B8 */ f32 unk_0xB8;
    /* 0x0BC */ f32 mSoundPitch;
    /* 0x0C0 */ u8 unk_0xC0[0x1C];
    /* 0x0DC */ s32 mWaveType;
    /* 0x0E0 */ JASWaveInfo mWaveInfo;
    /* 0x108 */ u32 mWaveAddress;
}; // size 0x10C

struct JASAramStream {
    /* 0x000 */ OSMessageQueue mCommandQueue;
    /* 0x020 */ OSMessageQueue mLoadQueue;
    /* 0x040 */ OSMessage mCommandMessages[16];
    /* 0x080 */ OSMessage mLoadMessages[4];
    /* 0x090 */ struct JASChannel* mChannels[6];
    /* 0x0A8 */ u32 unk_0xA8;
    /* 0x0AC */ bool mPrepared;
    /* 0x0AD */ bool unk_0xAD;
    /* 0x0AE */ u8 mPauseFlags;
    /* 0x0B0 */ u32 unk_0xB0;
    /* 0x0B4 */ u32 unk_0xB4;
    /* 0x0B8 */ u32 unk_0xB8;
    /* 0x0BC */ u32 unk_0xBC;
    /* 0x0C0 */ u8 unk_0xC0;
    /* 0x0C4 */ u32 unk_0xC4;
    /* 0x0C8 */ f32 unk_0xC8;
    /* 0x0CC */ u8 mDvdFileInfo[0x34];
    /* 0x100 */ u32 mDvdFileLength;
    /* 0x104 */ u8 unk_0x104[0x4];
    /* 0x108 */ u32 unk_0x108;
    /* 0x10C */ u32 unk_0x10C;
    /* 0x110 */ u32 mBlock;
    /* 0x114 */ bool mCancelled;
    /* 0x118 */ u32 mPendingLoads;
    /* 0x11C */ u32 mUpdateSamplesLeft;
    /* 0x120 */ u32 mUpdateLoopStartSample;
    /* 0x124 */ u32 mUpdateEndSample;
    /* 0x128 */ u16 mUpdateLoopFlag;
    /* 0x12C */ u32 mUpdateFlags; /* which of the four above the other channels copy */
    /* 0x130 */ s16 mLoopLast[6];
    /* 0x13C */ s16 mLoopPenult[6];
    /* 0x148 */ u32 mAramAddress;
    /* 0x14C */ u32 mAramSize;
    /* 0x150 */ void (*mCallback)(s32 type, JASAramStream* aramStream, void* arg);
    /* 0x154 */ void* mCallbackArg;
    /* 0x158 */ u16 mFormat;
    /* 0x15A */ u16 mChannelNum;
    /* 0x15C */ u32 mBufCount;
    /* 0x160 */ u32 mAramBlocksPerChannel;
    /* 0x164 */ u32 mSampleRate;
    /* 0x168 */ bool mLoop;
    /* 0x16C */ u32 mLoopStart;
    /* 0x170 */ u32 mLoopEnd;
    /* 0x174 */ f32 mChannelVolume;
    /* 0x178 */ f32 mPitch;
    /* 0x17C */ f32 mVolume[6];
    /* 0x194 */ f32 mPan[6];
    /* 0x1AC */ f32 mFxMix[6];
    /* 0x1C4 */ f32 mDolby[6];
    /* 0x1DC */ u16 mMixConfig[6];
}; // size 0x1E8

/* Header of a stream file */
struct JASAramStreamHeader {
    /* 0x00 */ u32 mTag;
    /* 0x04 */ u32 unk_0x4;
    /* 0x08 */ u8 unk_0x8;
    /* 0x09 */ u8 mFormat;
    /* 0x0A */ u8 unk_0xA[0x2];
    /* 0x0C */ u16 mChannelNum;
    /* 0x0E */ u16 mLoop;
    /* 0x10 */ u32 mSampleRate;
    /* 0x14 */ u32 unk_0x14;
    /* 0x18 */ u32 mLoopStart;
    /* 0x1C */ u32 mLoopEnd;
    /* 0x20 */ u8 unk_0x20[0x8];
    /* 0x28 */ u8 mVolume;
    /* 0x29 */ u8 unk_0x29[0x17];
}; // size 0x40

/* Header of each block of a stream file */
struct JASAramStreamBlockHeader {
    /* 0x00 */ u32 mTag;
    /* 0x04 */ u32 mSize; /* of one channel's samples */
    struct {
        /* 0x0 */ s16 mLast;
        /* 0x2 */ s16 mPenult;
    } /* 0x08 */ mAdpcmContinuation[6];
}; // size 0x20

/* JKRAram::mainToAram */
extern "C" struct JKRAramBlock* fn_80079358(u8* buffer, u32 address, u32 size, s32 expandSwitch, u32 expandSize,
                                            struct JKRHeap* heap, int id, u32* outSize);

static inline struct JKRAramBlock* JKRMainRamToAram(u8* buffer, u32 address, u32 size, s32 expandSwitch, u32 expandSize,
                                                    struct JKRHeap* heap, int id, u32* outSize) {
    return fn_80079358(buffer, address, size, expandSwitch, expandSize, heap, id, outSize);
}

/* DVDReadPrio */
extern "C" s32 fn_80048874(struct DVDFileInfo* fileInfo, void* addr, s32 length, s32 offset, s32 prio);

/* Argument of the header load task */
struct JASAramStreamHeaderTask {
    /* 0x0 */ JASAramStream* mStream;
    /* 0x4 */ u32 mBufferSize;
    /* 0x8 */ s32 mPrepareCount;
}; // size 0xC

/* Argument of the first load task */
struct JASAramStreamLoadTask {
    /* 0x0 */ JASAramStream* mStream;
    /* 0x4 */ u32 mRemaining;
    /* 0x8 */ s32 mPrepareCount;
}; // size 0xC

extern "C" {
extern JASTaskThread* lbl_8053A368; /* JASAramStream::sLoadThread */
extern u8* lbl_8053A36C;            /* JASAramStream::sReadBuffer */
extern u32 lbl_8053A370;            /* JASAramStream::sBlockSize */
extern u32 lbl_8053A374;            /* JASAramStream::sChannelMax */
extern bool lbl_8053A378;           /* JASAramStream::sSystemPauseFlag */
extern bool lbl_8053A379;           /* JASAramStream::sFatalErrorFlag */
extern struct JKRHeap* lbl_8053A2C0; /* JASDram */

JASTaskThread* fn_800282C0(void);                                 /* JASDvd::getThreadPointer */
void fn_8002AD9C(struct JASChannel* channel, u16 directRelease);  /* JASChannel::release */
bool fn_8002C420(s32 (*callback)(void*), void* arg);              /* registers a JASDriver callback */
void* fn_80084514(u32 size, struct JKRHeap* heap, s32 alignment); /* operator new[] */
s32 fn_800323C0(void* arg);                                       /* JASAramStream::dvdErrorCheck */
int fn_8002C360(s32 (*callback)(void*), void* arg);               /* removes a JASDriver callback */
s32 fn_800323A0(void* arg);                                       /* JASAramStream::channelProcCallback */
s32 DVDGetDriveStatus(void);

typedef void (*JASChannelCallback)(u32 type, struct JASChannel* channel, void* dspChannel, void* data);

extern struct JASGenericMemPool lbl_804B21CC; /* JASChannel's pool */
extern const u8 lbl_8045D1DC[];               /* JASAramStream's oscillator data */

void* fn_80028A8C(struct JASGenericMemPool* self, u32 size);                                       /* JASGenericMemPool::alloc */
f32 fn_8002A1F0(void);                                                                             /* JASDriver::getDacRate */
struct JASChannel* fn_8002AAF8(struct JASChannel* self, JASChannelCallback callback, void* data);  /* JASChannel::JASChannel */
s32 fn_8002ACD8(struct JASChannel* self);                                                          /* JASChannel::playForce */
void fn_8002AE34(struct JASChannel* self, u32 index, const void* data);                            /* JASChannel::setOscInit */
void fn_8002AE68(struct JASChannel* self, u32 index, u16 mixConfig);                               /* JASChannel::setMixConfig */

/* JASAramStream::updateChannel */
void fn_80032458(JASAramStream* self, u32 type, struct JASChannel* channel, void* dspChannel);

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void fn_80042EBC(OSMessageQueue* queue, OSMessage* buffer, s32 count); /* OSInitMessageQueue */
BOOL fn_80042F1C(OSMessageQueue* queue, OSMessage message, s32 flags); /* OSSendMessage */
BOOL fn_80048400(s32 entryNum, struct DVDFileInfo* fileInfo);          /* DVDFastOpen */

/* JASTaskThread::sendCmdMsg */
s32 fn_80029300(JASTaskThread* self, void (*func)(void*), const void* msg, u32 size);
s32 fn_80029558(JASTaskThread* self, void (*func)(void*), void* arg);

void fn_80031D28(void* arg);                                                      /* JASAramStream::headerLoadTask */
void fn_80031D58(void* arg);                                                      /* JASAramStream::firstLoadTask */
void fn_80031E54(void* arg);                                                      /* JASAramStream::finishTask */
void fn_80031EB4(void* arg);                                                      /* JASAramStream::prepareFinishTask */
bool fn_80031F0C(JASAramStream* self, u32 bufferSize, s32 prepareCount);          /* JASAramStream::headerLoad */
bool fn_800320D8(JASAramStream* self);                                            /* JASAramStream::load */
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};

/* JASAramStream::getBlockSamples: 16 samples per 9 bytes (ADPCM) or 16-bit samples */
static inline u32 JASAramStream_getBlockSamples(const JASAramStream* self) {
    return self->mFormat == 0 ? lbl_8053A370 * 16 / 9 : lbl_8053A370 / 2;
}

/* JASChannel::operator new */
static inline void* JASChannel_alloc() {
    JASCriticalSection cs;
    return fn_80028A8C(&lbl_804B21CC, sizeof(JASChannel));
}

/* new JASChannel(callback, data) */
static inline JASChannel* JASChannel_new(JASChannelCallback callback, void* data) {
    JASChannel* channel = (JASChannel*)JASChannel_alloc();
    if (channel != 0) {
        channel = fn_8002AAF8(channel, callback, data);
    }
    return channel;
}

/* JASAramStream::loadToAramTask */
extern "C" void fn_8003189C(u32 blockSize, u32 channelMax) {
    if (fn_8002C420(fn_800323C0, 0)) {
        if (lbl_8053A368 == 0) {
            lbl_8053A368 = fn_800282C0();
        }
        lbl_8053A36C = (u8*)fn_80084514((blockSize + 0x20) * channelMax, lbl_8053A2C0, 0x20);
        lbl_8053A370 = blockSize;
        lbl_8053A374 = channelMax;
        lbl_8053A378 = false;
        lbl_8053A379 = false;
    }
}

extern const f32 lbl_8053B200; /* 0.0f */
extern const f32 lbl_8053B204; /* 1.0f */
extern const f32 lbl_8053B208; /* 0.5f */
extern "C" void fn_8003192C(JASAramStream* self) {
    self->unk_0xA8 = 0;
    self->mPrepared = false;
    self->unk_0xAD = false;
    self->mPauseFlags = 0;
    self->unk_0xB0 = 0;
    self->unk_0xB4 = 0;
    self->unk_0xB8 = 0;
    self->unk_0xBC = 0;
    self->unk_0xC0 = 0;
    self->unk_0xC4 = 0;
    self->unk_0xC8 = 0.0f;
    self->unk_0x108 = 0;
    self->unk_0x10C = 0;
    self->mBlock = 0;
    self->mCancelled = false;
    self->mPendingLoads = 0;
    self->mUpdateFlags = 0;
    self->mAramAddress = 0;
    self->mAramSize = 0;
    self->mCallback = 0;
    self->mCallbackArg = NULL;
    self->mFormat = 0;
    self->mChannelNum = 0;
    self->mBufCount = 0;
    self->mAramBlocksPerChannel = 0;
    self->mSampleRate = 0;
    self->mLoop = false;
    self->mLoopStart = 0;
    self->mLoopEnd = 0;
    self->mChannelVolume = 1.0f;
    self->mPitch = 1.0f;
    for (int i = 0; i < 6; i++) {
        self->mChannels[i] = 0;
        self->mLoopLast[i] = 0;
        self->mLoopPenult[i] = 0;
        self->mVolume[i] = 1.0f;
        self->mPan[i] = 0.5f;
        self->mDolby[i] = self->mFxMix[i] = 0.0f;
    }
    for (int i = 0; i < 6; i++) {
        self->mMixConfig[i] = 0;
    }
}

extern "C" void fn_80031A80(JASAramStream* self, u32 aramAddress, u32 aramSize,
                            void (*callback)(s32 type, JASAramStream* aramStream, void* arg), void* callbackArg) {
    self->mAramAddress = aramAddress;
    self->mAramSize = aramSize;
    self->unk_0xC8 = 0.0f;
    self->mPauseFlags = 0;
    self->mPrepared = false;
    self->unk_0xAD = false;
    self->mCancelled = false;
    self->mChannelNum = 0;
    for (u32 i = 0; i < 6; i++) {
        self->mVolume[i] = 1.0f;
        self->mPan[i] = 0.5f;
        self->mFxMix[i] = 0.0f;
        self->mDolby[i] = 0.0f;
    }
    self->mChannelVolume = 1.0f;
    self->mPitch = 1.0f;
    self->mMixConfig[0] = 0xFFFF;
    self->mCallback = callback;
    self->mCallbackArg = callbackArg;
    fn_80042EBC(&self->mCommandQueue, self->mCommandMessages, 16);
    fn_80042EBC(&self->mLoadQueue, self->mLoadMessages, 4);
}

extern "C" bool fn_80031B74(JASAramStream* self, s32 entryNum, s32 prepareCount) {
    if (!fn_80048400(entryNum, (struct DVDFileInfo*)self->mDvdFileInfo)) {
        return false;
    }
    if (!fn_8002C420(fn_800323A0, self)) {
        return false;
    }
    JASAramStreamHeaderTask task;
    task.mStream = self;
    task.mBufferSize = self->mAramSize;
    task.mPrepareCount = prepareCount;
    if (!fn_80029300(lbl_8053A368, fn_80031D28, &task, sizeof(task))) {
        fn_8002C360(fn_800323A0, self);
        return false;
    }
    return true;
}

extern "C" bool fn_80031C30(JASAramStream* self) {
    return fn_80042F1C(&self->mCommandQueue, (OSMessage)0, 0) != FALSE;
}

extern "C" bool fn_80031C64(JASAramStream* self, u16 releaseTime) {
    return fn_80042F1C(&self->mCommandQueue, (OSMessage)(releaseTime << 16 | 1), 0) != FALSE;
}

extern "C" bool fn_80031C9C(JASAramStream* self, bool pause) {
    OSMessage message;

    if (pause) {
        message = (OSMessage)2;
    } else {
        message = (OSMessage)3;
    }
    if (!fn_80042F1C(&self->mCommandQueue, message, 0)) {
        return false;
    }
    return true;
}

extern "C" bool fn_80031CE4(JASAramStream* self) {
    self->mCancelled = true;
    return fn_80029558(lbl_8053A368, fn_80031E54, self) != 0;
}

extern "C" void fn_80031D28(void* arg) {
    JASAramStreamHeaderTask* task = (JASAramStreamHeaderTask*)arg;
    fn_80031F0C(task->mStream, task->mBufferSize, task->mPrepareCount);
}

extern "C" void fn_80031D58(void* arg) {
    JASAramStreamLoadTask* task = (JASAramStreamLoadTask*)arg;
    JASAramStream* stream = task->mStream;

    if (!fn_800320D8(stream)) {
        return;
    }
    if (task->mPrepareCount > 0) {
        task->mPrepareCount--;
        if (task->mPrepareCount == 0) {
            if (!fn_80029558(lbl_8053A368, fn_80031EB4, stream)) {
                lbl_8053A379 = true;
            }
        }
    }
    if (task->mRemaining != 0) {
        task->mRemaining--;
        if (!fn_80029300(lbl_8053A368, fn_80031D58, task, sizeof(*task))) {
            lbl_8053A379 = true;
        }
        JASCriticalSection cs;
        stream->mPendingLoads++;
    }
}

extern "C" void fn_80031E34(void* arg) {
    fn_800320D8((JASAramStream*)arg);
}

extern "C" void fn_80031E54(void* arg) {
    JASAramStream* stream = (JASAramStream*)arg;

    fn_8002C360(fn_800323A0, stream);
    if (stream->mCallback != 0) {
        stream->mCallback(0, stream, stream->mCallbackArg);
        stream->mCallback = 0;
    }
}

extern "C" void fn_80031EB4(void* arg) {
    JASAramStream* stream = (JASAramStream*)arg;

    fn_80042F1C(&stream->mLoadQueue, (OSMessage)4, 1);
    if (stream->mCallback != NULL) {
        stream->mCallback(1, stream, stream->mCallbackArg);
    }
}

extern "C" bool fn_80031F0C(JASAramStream* self, u32 bufferSize, s32 prepareCount) {
    if (lbl_8053A379) {
        return false;
    }
    if (self->mCancelled) {
        return false;
    }
    if (fn_80048874((struct DVDFileInfo*)self->mDvdFileInfo, lbl_8053A36C, sizeof(JASAramStreamHeader), 0, 1) < 0) {
        lbl_8053A379 = true;
        return false;
    }
    JASAramStreamHeader* header = (JASAramStreamHeader*)lbl_8053A36C;
    self->mFormat = header->mFormat;
    self->mChannelNum = header->mChannelNum;
    self->mSampleRate = header->mSampleRate;
    self->mLoop = header->mLoop != 0;
    self->mLoopStart = header->mLoopStart;
    self->mLoopEnd = header->mLoopEnd;
    self->mChannelVolume = header->mVolume / 127.0f;
    self->mPendingLoads = 0;
    self->mBlock = 0;
    self->unk_0x10C = 0;
    self->mAramBlocksPerChannel = bufferSize / lbl_8053A370 / header->mChannelNum;
    self->mBufCount = self->mAramBlocksPerChannel;
    self->mBufCount--;
    self->unk_0x108 = self->mBufCount;
    if (prepareCount < 0 || prepareCount > self->unk_0x108) {
        prepareCount = self->unk_0x108;
    }
    if (self->mCancelled) {
        return false;
    }
    JASAramStreamLoadTask task;
    task.mStream = self;
    task.mRemaining = self->unk_0x108 - 1;
    task.mPrepareCount = prepareCount;
    if (!fn_80029300(lbl_8053A368, fn_80031D58, &task, sizeof(task))) {
        lbl_8053A379 = true;
        return false;
    }
    JASCriticalSection cs;
    self->mPendingLoads++;
    return true;
}

#pragma use_lmw_stmw on
extern "C" bool fn_800320D8(JASAramStream* self) {
    {
        JASCriticalSection cs;
        self->mPendingLoads--;
    }
    if (lbl_8053A379) {
        return false;
    }
    if (self->mCancelled) {
        return false;
    }
    u32 loopEndBlock = (self->mLoopEnd - 1) / JASAramStream_getBlockSamples(self);
    u32 loopStartBlock = self->mLoopStart / JASAramStream_getBlockSamples(self);
    if (self->mBlock > loopEndBlock) {
        return false;
    }
    u32 blockSize = lbl_8053A370 * self->mChannelNum + sizeof(JASAramStreamBlockHeader);
    u32 offset = self->mBlock * blockSize + sizeof(JASAramStreamHeader);
    u32 size = blockSize;
    if (self->mBlock == loopEndBlock) {
        size = self->mDvdFileLength - offset;
    }
    if (fn_80048874((struct DVDFileInfo*)self->mDvdFileInfo, lbl_8053A36C, size, offset, 1) < 0) {
        lbl_8053A379 = true;
        return false;
    }
    JASAramStreamBlockHeader* header = (JASAramStreamBlockHeader*)lbl_8053A36C;
    if (self->mCancelled) {
        return false;
    }
    u32 address = self->mAramAddress;
    address += self->unk_0x10C * lbl_8053A370;
    for (int i = 0; i < self->mChannelNum; i++) {
        if (!fn_80079358(lbl_8053A36C + header->mSize * i + sizeof(JASAramStreamBlockHeader),
                         address + lbl_8053A370 * self->mAramBlocksPerChannel * i, header->mSize, 0, 0, 0, -1, 0)) {
            lbl_8053A379 = true;
            return false;
        }
    }
    self->unk_0x10C++;
    if (self->unk_0x10C >= self->unk_0x108) {
        u32 block = self->unk_0x108 + self->mBlock;
        block--;
        if (self->mLoop) {
            while (block > loopEndBlock) {
                block -= loopEndBlock;
                block += loopStartBlock;
            }
        }
        if (block == loopEndBlock || block + 2 == loopEndBlock) {
            self->unk_0x108 = self->mAramBlocksPerChannel;
            fn_80042F1C(&self->mLoadQueue, (OSMessage)5, 1);
        } else {
            self->unk_0x108 = self->mAramBlocksPerChannel - 1;
        }
        for (int i = 0; i < self->mChannelNum; i++) {
            self->mLoopLast[i] = header->mAdpcmContinuation[i].mLast;
            self->mLoopPenult[i] = header->mAdpcmContinuation[i].mPenult;
        }
        self->unk_0x10C = 0;
    }
    self->mBlock++;
    if (self->mBlock > loopEndBlock && self->mLoop) {
        self->mBlock = loopStartBlock;
    }
    return true;
}
#pragma use_lmw_stmw reset

extern "C" s32 fn_80032BAC(JASAramStream* self); /* JASAramStream::channelProc */
/* JASAramStream::channelProcCallback */
extern "C" s32 fn_800323A0(void* arg) {
    return fn_80032BAC((JASAramStream*)arg);
}

extern "C" s32 fn_800323C0(void* arg) {
    switch (DVDGetDriveStatus()) {
        case 0: /* DVD_STATE_END */
            lbl_8053A378 = false;
            break;
        case 1: /* DVD_STATE_BUSY */
            break;
        case 4:  /* DVD_STATE_NO_DISK */
        case 5:  /* DVD_STATE_COVER_OPEN */
        case 6:  /* DVD_STATE_WRONG_DISK */
        case 11: /* DVD_STATE_RETRY */
        case -1: /* DVD_STATE_FATAL_ERROR */
        default:
            lbl_8053A378 = true;
            break;
    }
    return 0;
}

extern "C" void fn_8003241C(u32 type, struct JASChannel* channel, void* dspChannel, void* arg) {
    fn_80032458((JASAramStream*)arg, type, channel, dspChannel);
}

extern "C" BOOL fn_80042FE4(OSMessageQueue* queue, OSMessage* message, s32 flags); /* OSReceiveMessage */
extern "C" void fn_80032D54(JASAramStream* self);                                  /* JASAramStream::channelStart */
extern "C" void fn_80032F48(JASAramStream* self, u16 directRelease);               /* JASAramStream::channelStop */
extern "C" s32 fn_80032BAC(JASAramStream* self) {
    OSMessage message;

    while (fn_80042FE4(&self->mLoadQueue, &message, 0)) {
        switch ((s32)message) {
            case 4:
                self->mPrepared = true;
                break;
            case 5:
                self->unk_0xAD = true;
                break;
        }
    }
    if (!self->mPrepared) {
        return 0;
    }
    while (fn_80042FE4(&self->mCommandQueue, &message, 0)) {
        switch ((u32)message & 0xFF) {
            case 0:
                fn_80032D54(self);
                break;
            case 1:
                fn_80032F48(self, (u32)message >> 16);
                break;
            case 2:
                self->mPauseFlags |= 1;
                break;
            case 3:
                self->mPauseFlags &= ~1;
                break;
        }
    }
    if (lbl_8053A379) {
        self->mPauseFlags |= 8;
    }
    if (lbl_8053A378) {
        self->mPauseFlags |= 2;
    }
    for (int i = 0; i < self->mChannelNum; i++) {
        JASChannel* channel = self->mChannels[i];
        if (channel != 0) {
            JASChannelParams params;
            params.mVolume = self->mChannelVolume * self->mVolume[i];
            params.mPitch = self->mPitch;
            params.unk_0x08 = 0.0f;
            params.mPan = self->mPan[i];
            params.mFxMix = self->mFxMix[i];
            params.mDolby = self->mDolby[i];
            channel->mParams = params;
        }
    }
    return 0;
}

#pragma use_lmw_stmw on
extern "C" void fn_80032D54(JASAramStream* self) {
    u8 format;

    switch (self->mFormat) {
        case 0:
            format = 0;
            break;
        case 1:
            format = 3;
            break;
    }
    for (int i = 0; i < self->mChannelNum; i++) {
        static const u32 one = 1;
        JASWaveInfo waveInfo;
        waveInfo.mFormat = format;
        waveInfo.unk_0x10 = -1;
        waveInfo.unk_0x14 = 0;
        waveInfo.unk_0x18 = self->mBufCount * JASAramStream_getBlockSamples(self);
        waveInfo.unk_0x1C = waveInfo.unk_0x18;
        waveInfo.unk_0x20 = 0;
        waveInfo.unk_0x22 = 0;
        waveInfo.unk_0x24 = &one;

        JASChannel* channel = JASChannel_new(fn_8003241C, self);
        channel->mPriority = 0x7F7F;
        for (u32 j = 0; j < 6; j++) {
            fn_8002AE68(channel, j, self->mMixConfig[j]);
        }
        channel->mSoundPitch = self->mSampleRate / fn_8002A1F0();
        fn_8002AE34(channel, 0, lbl_8045D1DC);
        channel->mWaveInfo = waveInfo;
        channel->mWaveAddress = self->mAramAddress + lbl_8053A370 * self->mAramBlocksPerChannel * i;
        channel->mWaveType = 0;
        fn_8002ACD8(channel);
        self->mChannels[i] = channel;
    }
    self->unk_0xA8 = 0;
}
#pragma use_lmw_stmw reset

extern "C" void fn_80032F48(JASAramStream* self, u16 directRelease) {
    for (int i = 0; i < self->mChannelNum; i++) {
        if (self->mChannels[i] != 0) {
            fn_8002AD9C(self->mChannels[i], directRelease);
        }
    }
}

