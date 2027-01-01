/* Functions from 0x80035F4C to 0x80039578, found by decomp-toolkit. */
#include "common.h"

#define TRACK_CHANNEL_MAX 8

/* JSystem's JGadget::TLinkListNode */
typedef struct TLinkListNode {
    struct TLinkListNode* mNext;
    struct TLinkListNode* mPrev;
} TLinkListNode;

/* JSystem's JASTrackPort */
typedef struct JASTrackPort {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ u16 mValues[16];
} JASTrackPort; /* size: 0x24 */

/* JSystem's JASSeqReader */
typedef struct JASSeqReader {
    /* 0x00 */ u8* mBase;
    /* 0x04 */ u8* mCurPos;
    /* 0x08 */ u32 mStackDepth;
    /* 0x0C */ u8* mReturnAddr[8];
    /* 0x2C */ u16 mLoopTimer[8];
} JASSeqReader; /* size: 0x3C */

static inline u32 JASSeqReader_readByte(JASSeqReader* reader) {
    return *reader->mCurPos++;
}

/* set as a block by fn_80037FC8 and fn_80038028 */
typedef struct JASTrackTable {
    /* 0x0 */ s16 mValues[8];
} JASTrackTable; /* size: 0x10 */

#define TRACK_MOVE_PARAM_MAX 6

/* JSystem's JASTrack::MoveParam_: a value that moves to its target over time */
typedef struct MoveParam {
    /* 0x0 */ f32 mCurrent;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mTime;
} MoveParam; /* size: 0xC */

#pragma cplusplus on
/* JSystem's JASOscillator::Point; a C++ struct, it's copied member by member */
typedef struct JASOscillatorPoint {
    /* 0x0 */ s16 mMode;
    /* 0x2 */ s16 mTime;
    /* 0x4 */ s16 mValue;
} JASOscillatorPoint; /* size: 0x6 */

/* JSystem's JASOscillator::Data; a C++ struct, it's copied member by member */
struct JASOscillatorData {
    /* 0x00 */ u32 mTarget;
    /* 0x04 */ f32 mRate;
    /* 0x08 */ const JASOscillatorPoint* mTable;
    /* 0x0C */ const JASOscillatorPoint* mReleaseTable;
    /* 0x10 */ f32 mScale;
    /* 0x14 */ f32 mVertex;
}; /* size: 0x18 */

struct JASBank;

/* JAudio2's JASBankList */
struct JASBankList {
    virtual JASBank* getBank(u32 bankNumber) const = 0;
};
#pragma cplusplus reset
typedef struct JASOscillatorData JASOscillatorData;

#pragma cplusplus on
typedef bool JASTrackFlag; /* bool has no name in the C parts of this file */
typedef bool JASPauseFlag;
#pragma cplusplus reset

/* JSystem's JASTrack */
#pragma cplusplus on
typedef struct JASTrack {
    /* 0x000 */ u8 unk_0x000[0x5C];
    /* 0x05C */ JASTrackPort mPort;
    /* 0x080 */ u8 unk_0x080[0x1C];
    /* 0x09C */ MoveParam mMoveParams[TRACK_MOVE_PARAM_MAX];
    /* 0x0E4 */ JASOscillatorData mOscData[2];
    /* 0x114 */ JASOscillatorPoint mAdsrTable[4];
    /* 0x12C */ struct JASTrack* mParent;
    /* 0x130 */ struct JASTrack* mChildren[16];
    /* 0x170 */ struct TChannelMgr* mChannelMgrs[4];
    /* 0x180 */ u8 unk_0x180[0x50]; /* the first TChannelMgr, inferred from its size */
    /* 0x1D0 */ u32 mChannelMgrCount;
    /* 0x1D4 */ struct JASBankList* mBankList;
    /* 0x1D8 */ f32 unk_0x1D8;
    /* 0x1DC */ f32 unk_0x1DC;
    /* 0x1E0 */ f32 mVibDepth;
    /* 0x1E4 */ f32 mVibPitch;
    /* 0x1E8 */ f32 mTremDepth;
    /* 0x1EC */ f32 mTremPitch;
    /* 0x1F0 */ u16 mVibDelay;
    /* 0x1F2 */ u16 mTremDelay;
    /* 0x1F4 */ s16 unk_0x1F4[8];
    /* 0x204 */ s16 unk_0x204[8];
    /* 0x214 */ u8 unk_0x214;
    /* 0x215 */ u8 unk_0x215[3];
    /* 0x218 */ f32 unk_0x218; /* scales the pan, see fn_80037664 */
    /* 0x21C */ f32 mTempoRate; /* tempo names inferred from JAudio2 */
    /* 0x220 */ u32 mSkipSamples;
    /* 0x224 */ u16 mDirectRelease;
    /* 0x226 */ u16 mTempo;
    /* 0x228 */ u16 mTimebase;
    /* 0x22A */ s8 unk_0x22A; /* transpose, inferred from JAudio2 */
    /* 0x22B */ u8 unk_0x22B;
    /* 0x22C */ u16 mBankNumber;
    /* 0x22E */ u16 mProgNumber;
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 mNoteOnPrio;
    /* 0x232 */ u8 mReleasePrio;
    /* 0x233 */ u8 mGateRate;
    /* 0x234 */ u16 unk_0x234[6];
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ JASPauseFlag unk_0x244_0 : 1;
    /* 0x244 */ JASTrackFlag mPaused : 1;
    /* 0x244 */ u8 unk_0x244_2 : 1;
    /* 0x244 */ u8 mAutoDelete : 1; /* the parent deletes it when it's closed */
    /* 0x244 */ u8 unk_0x244_4 : 1;
    /* 0x244 */ u8 mTempoChanged : 1;
    /* 0x244 */ u8 unk_0x244_6 : 1;
    /* 0x244 */ u8 unk_0x244_7 : 1;
    /* 0x248 */ TLinkListNode mNode;
} JASTrack; /* size: 0x250 */
#pragma cplusplus reset

/* JSystem's JASTrack::MoveParam_ */
typedef struct MoveParam_ {
    /* 0x0 */ f32 mValue;
    /* 0x4 */ f32 mTarget;
    /* 0x8 */ u32 mCount;
} MoveParam_; /* size: 0xC */

/* JAudio2's JASLfo */
typedef struct JASLfo {
    /* 0x00 */ u32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ f32 mPhase;
    /* 0x0C */ f32 mDepth;
    /* 0x10 */ f32 mPitch;
    /* 0x14 */ u16 mDelay;
    /* 0x16 */ u16 mDelayCounter;
} JASLfo; /* size: 0x18 */

typedef struct JASChannelParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mPitch;
    /* 0x08 */ f32 mFxMix;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
    /* 0x14 */ f32 unk_0x14;
} JASChannelParams; /* size: 0x18 */

/* JSystem's JASChannel, only the start */
typedef struct JASChannel {
    /* 0x00 */ s32 mStatus;
    /* 0x04 */ JASPauseFlag unk_0x4;
    /* 0x08 */ u8 unk_0x08[0xC];
    /* 0x14 */ s32 mUpdateTimer;
    /* 0x18 */ u8 unk_0x18[0x1A];
    /* 0x32 */ u16 mDirectRelease; /* of the first oscillator */
    /* 0x34 */ u8 unk_0x34[0x28];
    /* 0x5C */ JASLfo mVibrate;
    /* 0x74 */ JASLfo mTremolo;
    /* 0x8C */ u8 unk_0x8C[0x10];
    /* 0x9C */ JASChannelParams mParams;
    /* 0xB4 */ u8 unk_0xB4[0x14];
    /* 0xC8 */ s16 mKey;
    /* 0xCA */ s16 mVelocity;
    /* 0xCC */ u8 unk_0xCC[0xC];
    /* 0xD8 */ u32 mSkipSamples;
    /* 0xDC */ u8 unk_0xDC[5];
    /* 0xE1 */ u8 mBaseKey; /* of the wave info */
} JASChannel;

static inline void JASChannel_setVibrate(JASChannel* channel, f32 depth, f32 pitch) {
    channel->mVibrate.mDepth = depth;
    channel->mVibrate.mPitch = pitch;
}

static inline void JASChannel_setTremolo(JASChannel* channel, f32 depth, f32 pitch) {
    channel->mTremolo.mDepth = depth;
    channel->mTremolo.mPitch = pitch;
}

/* JAudio2's JASDsp::TChannel */
typedef struct JASDspTChannel JASDspTChannel;

void fn_8002D48C(JASDspTChannel* channel, u16 mode);   /* JASDsp::TChannel::setFilterMode */
void fn_8002D4C4(JASDspTChannel* channel, s16* params); /* JASDsp::TChannel::setIIRFilterParam */
void fn_8002D508(JASDspTChannel* channel, s16* params); /* JASDsp::TChannel::setFIR8FilterParam */
void fn_8002D54C(JASDspTChannel* channel, s16 value);   /* JASDsp::TChannel::setDistFilter */

void fn_8002AD9C(JASChannel* channel, u16 directRelease); /* JASChannel::release */
void fn_8002C19C(JASChannel* channel);

/* JAudio2's JASSoundParams */
typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; /* size: 0x14 */

/* JSystem's JASTrack::TChannelMgr */
typedef struct TChannelMgr {
    /* 0x00 */ JASChannel* mChannels[TRACK_CHANNEL_MAX];
    /* 0x20 */ f32 mVolume;
    /* 0x24 */ f32 mPitch;
    /* 0x28 */ f32 mFxMix;
    /* 0x2C */ f32 mPan;
    /* 0x30 */ f32 mDolby;
    /* 0x34 */ f32 unk_0x34;
    /* 0x38 */ u16 unk_0x38[TRACK_CHANNEL_MAX];
    /* 0x48 */ JASSoundParams* unk_0x48; /* set from outside the sequence, may be NULL */
    /* 0x4C */ JASTrack* mTrack;
} TChannelMgr; /* size: 0x50 */

void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
void* fn_800332D0(void* seqCtrl); /* JASSeqCtrl's constructor */
void fn_80033018(void* registerParam); /* JASRegisterParam's constructor */
void fn_80036420(JASTrack* track); /* JASTrack::init */
void fn_80033338(void* seqCtrl); /* JASSeqCtrl::init */
void fn_80039964(JASTrackPort* port); /* JASTrackPort::init */
void fn_80036750(JASTrack* track); /* JASTrack::initTimed */
void fn_80033058(void* registerParam); /* JASRegisterParam::init */
void fn_80039368(TChannelMgr* mgr); /* TChannelMgr::init */
void fn_80037804(JASTrack* track); /* JASTrack::updateTempo, inferred */
TChannelMgr* fn_800392F4(TChannelMgr* mgr, JASTrack* track); /* TChannelMgr's constructor */
void fn_80039560(MoveParam_* param);
void fn_80036898(JASTrack* track);
void fn_800378A0(JASTrack* track, u8 param_1, f32 param_2);
s32 fn_8003843C(JASTrack* track);
s32 fn_80038904(JASTrack* track);
u8 fn_80039454(TChannelMgr* mgr, u32 index, u16 release);
#pragma cplusplus on
struct TTrackList;
extern "C" void fn_800391E0(TTrackList* list); /* JASTrack::TList::seqMain */
#pragma cplusplus reset
JASTrack* fn_800388EC(JASTrack* track); /* JASTrack::getRootTrack */

void fn_80037C8C(JASTrack* track, u16 release);

/* JASTrack::sAdsTable */
const JASOscillatorPoint lbl_8045D350[4] = {
    { 0, 0, 0x7FFF },
    { 0, 0, 0x7FFF },
    { 0, 0, 0 },
    { 14, 0, 0 },
};
/* JASTrack::sEnvOsc */
const JASOscillatorData lbl_8045D368 = { 0, 1.0f, NULL, NULL, 1.0f, 0.0f };
/* JASTrack::sPitchEnvOsc */
const JASOscillatorData lbl_8045D380 = { 1, 1.0f, NULL, NULL, 1.0f, 0.0f };

#pragma cplusplus on
/* JAudio2's JASDefaultBankTable */
struct JASDefaultBankTable : public JASBankList {
    virtual JASBank* getBank(u32 bankNumber) const;

    /* 0x004 */ JASBank** mEntries;
    /* 0x008 */ u32 mCount;
    /* 0x00C */ JASBank* mBanks[256];
}; /* size: 0x40C */
extern "C" JASDefaultBankTable lbl_8052E330; /* the default bank table's instance */
#pragma cplusplus reset

extern const u32 lbl_8053B288;
u16 fn_800399B4(JASTrackPort* port, u32 index);
void fn_800399FC(JASTrackPort* port, u32 index, u16 value);
void fn_800334D0(void* intrMgr, u32 index);

f32 fn_8002A1F0(void);      /* JASDriver::getDacRate */
u32 fn_8002A1F8(void);      /* JASDriver::getSubFrames, inferred */
u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

void fn_8002AE68(JASChannel* channel, u32 index, u16 mixConfig); /* JASChannel::setMixConfig */
void fn_8002AE78(JASChannel* channel, s32 keySweep, u32 count); /* JASChannel::setKeySweepTarget */
u32 fn_80037BC8(JASTrack* track, f32 time); /* JASTrack::seqTimeToDspTime */
void fn_8003750C(JASTrack* track, JASChannel* channel);
void fn_80038774(s32 type, JASChannel* channel, JASDspTChannel* dspChannel, void* data);

#pragma cplusplus on
extern "C" bool fn_800385AC(JASTrack* track); /* JASTrack::isMute */

typedef void (*JASChannelCallback)(s32 type, JASChannel* channel, JASDspTChannel* dspChannel, void* data);

/* JASBank::noteOn */
extern "C" JASChannel* fn_80031484(JASBank* bank, s32 program, u8 key, u8 velocity, u16 priority,
                                   JASChannelCallback callback, void* data);

/* JAudio2's JASTrack::channelStart */
static inline JASChannel* JASTrack_channelStart(JASTrack* track, TChannelMgr* mgr, u32 key, u32 velocity,
                                                u32 updateTimer) {
    JASBank* bank = 0;
    if (track->mBankList != 0) {
        bank = track->mBankList->getBank(track->mBankNumber);
    }
    u16 priority = track->mNoteOnPrio | (track->mReleasePrio << 8);
    JASChannel* channel = fn_80031484(bank, track->mProgNumber, key, velocity, priority, fn_80038774, mgr);
    if (channel == 0) {
        return 0;
    }
    channel->mUpdateTimer = updateTimer;
    channel->mSkipSamples = track->mSkipSamples;
    channel->mVibrate.mDelay = track->mVibDelay;
    channel->mTremolo.mDelay = track->mTremDelay;
    for (u32 i = 0; i < 6; i++) {
        fn_8002AE68(channel, i, track->unk_0x234[i]);
    }
    fn_8003750C(track, channel);
    if (track->mDirectRelease != 0) {
        channel->mDirectRelease = track->mDirectRelease;
    }
    return channel;
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    /* 0x0 */ BOOL mLevel;
};

struct TTrackList;
extern "C" void fn_80039154(TTrackList* list, JASTrack* track);

struct JASGenericMemPool;
extern "C" JASGenericMemPool lbl_804B21AC;                                 /* TChannelMgr's memory pool */
extern "C" JASGenericMemPool lbl_804B21BC;                                 /* JASTrack's memory pool */
extern "C" void fn_80028AD8(JASGenericMemPool* pool, void* ptr, u32 size); /* JASGenericMemPool::free */

extern "C" void* fn_80028A8C(JASGenericMemPool* pool, u32 size);           /* JASGenericMemPool::alloc */

/* new TChannelMgr(track) */
static inline TChannelMgr* newChannelMgr(JASTrack* track) {
    TChannelMgr* mgr;
    {
        JASCriticalSection cs;
        mgr = (TChannelMgr*)fn_80028A8C(&lbl_804B21AC, sizeof(TChannelMgr));
    }
    if (mgr != NULL) {
        mgr = fn_800392F4(mgr, track);
    }
    return mgr;
}

extern "C" JASTrack* fn_80036188(JASTrack* track); /* JASTrack's constructor */

/* new JASTrack() */
static inline JASTrack* newTrack() {
    JASTrack* track;
    {
        JASCriticalSection cs;
        track = (JASTrack*)fn_80028A8C(&lbl_804B21BC, sizeof(JASTrack));
    }
    if (track != NULL) {
        track = fn_80036188(track);
    }
    return track;
}

/* JASMemPool<T>::free */
static inline void JASMemPool_free(JASGenericMemPool* pool, void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(pool, ptr, size);
}

/* JASMemPool<TChannelMgr>::free */
extern "C" inline void fn_80039830(JASGenericMemPool* pool, void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(pool, ptr, size);
}

/* JASMemPool<JASTrack>::free */
extern "C" inline void fn_800397D0(JASGenericMemPool* pool, void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(pool, ptr, size);
}

/* TChannelMgr::operator delete */
extern "C" inline void fn_800398E8(void* ptr, u32 size) {
    fn_80039830(&lbl_804B21AC, ptr, size);
}

/* JASTrack::operator delete */
extern "C" inline void fn_80039890(void* ptr, u32 size) {
    fn_800397D0(&lbl_804B21BC, ptr, size);
}

/* TChannelMgr::operator delete */
static inline void freeChannelMgr(TChannelMgr* mgr) {
    JASMemPool_free(&lbl_804B21AC, mgr, sizeof(TChannelMgr));
}

/* JASTrack::operator delete */
static inline void freeTrack(JASTrack* track) {
    JASMemPool_free(&lbl_804B21BC, track, sizeof(JASTrack));
}
#pragma cplusplus reset

extern struct TTrackList lbl_8052E77C; /* JASTrack::sTrackList */

void fn_80033394(void);
void fn_80035F4C(JASSeqReader* reader) {
    s32 i;

    reader->mBase = NULL;
    reader->mCurPos = NULL;
    reader->mStackDepth = 0;
    for (i = 0; i < 8; i++) {
        reader->mReturnAddr[i] = NULL;
        reader->mLoopTimer[i] = 0;
    }
}

void fn_80035FA0(JASSeqReader* reader, void* base) {
    s32 i;

    reader->mBase = base;
    reader->mCurPos = reader->mBase;
    reader->mStackDepth = 0;
    for (i = 0; i < 8; i++) {
        reader->mReturnAddr[i] = NULL;
        reader->mLoopTimer[i] = 0;
    }
}

BOOL fn_80035FF8(JASSeqReader* reader, u32 offset) {
    if (reader->mStackDepth >= 8) {
        return FALSE;
    }
    reader->mReturnAddr[reader->mStackDepth++] = reader->mCurPos;
    reader->mCurPos = reader->mBase + offset;
    return TRUE;
}

BOOL fn_80036038(JASSeqReader* reader, u16 count) {
    if (reader->mStackDepth >= 8) {
        return FALSE;
    }
    reader->mReturnAddr[reader->mStackDepth] = reader->mCurPos;
    reader->mLoopTimer[reader->mStackDepth++] = count;
    return TRUE;
}

u8 fn_8003607C(JASSeqReader* reader) {
    u16 count;

    if (reader->mStackDepth == 0) {
        return FALSE;
    }
    count = reader->mLoopTimer[reader->mStackDepth - 1];
    if (count != 0) {
        count--;
    }
    if (count == 0) {
        reader->mStackDepth--;
        return TRUE;
    }
    reader->mLoopTimer[reader->mStackDepth - 1] = count;
    reader->mCurPos = reader->mReturnAddr[reader->mStackDepth - 1];
    return TRUE;
}

u8 fn_800360E8(JASSeqReader* reader) {
    if (reader->mStackDepth == 0) {
        return FALSE;
    }
    reader->mCurPos = reader->mReturnAddr[--reader->mStackDepth];
    return TRUE;
}

u32 fn_8003611C(JASSeqReader* reader) {
    u32 value = JASSeqReader_readByte(reader);
    s32 i;

    if (!(value & 0x80)) {
        return value;
    }
    value &= 0x7F;
    for (i = 0;; i++) {
        u32 byte;

        if (i > 2) {
            return 0;
        }
        value <<= 7;
        byte = JASSeqReader_readByte(reader);
        value |= byte & 0x7F;
        if (!(byte & 0x80)) {
            break;
        }
    }
    return value;
}

JASTrack* fn_80036188(JASTrack* track) {
    s32 i;

    fn_800332D0(track);
    fn_80033018(track->unk_0x080);
    for (i = 0; i < TRACK_MOVE_PARAM_MAX; i++) {
        track->mMoveParams[i].mCurrent = 0.0f;
        track->mMoveParams[i].mTarget = 0.0f;
        track->mMoveParams[i].mTime = 0;
    }
    fn_80066FFC(track->mMoveParams, fn_80039560, NULL, sizeof(MoveParam), TRACK_MOVE_PARAM_MAX);
    fn_800392F4((TChannelMgr*)track->unk_0x180, track);
    track->mChannelMgrCount = 1;
    track->unk_0x240 = 0;
    track->mNode.mNext = NULL;
    track->mNode.mPrev = NULL;
    track->mChannelMgrs[0] = (TChannelMgr*)track->unk_0x180;
    for (i = 1; i < 4; i++) {
        track->mChannelMgrs[i] = NULL;
    }
    fn_80036420(track);
    return track;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASTrack* fn_8003626C(JASTrack* track, s16 shouldDelete) {
    if (track != NULL) {
        for (int i = 1; i < 4; i++) {
            fn_800398E8(track->mChannelMgrs[i], sizeof(TChannelMgr));
        }
        if (shouldDelete > 0) {
            fn_80039890(track, sizeof(JASTrack));
        }
    }
    return track;
}
extern "C" void fn_80036310(JASTrack* track, u32 count) {
    track->mChannelMgrCount = 1;
    for (u32 i = 1; i < count; i++) {
        if (track->mChannelMgrs[i] == NULL) {
            track->mChannelMgrs[i] = newChannelMgr(track);
            if (track->mChannelMgrs[i] == NULL) {
                return;
            }
        }
        track->mChannelMgrCount++;
    }
    for (u32 i = track->mChannelMgrCount; i < 4; i++) {
        if (track->mChannelMgrs[i] != NULL) {
            freeChannelMgr(track->mChannelMgrs[i]);
            track->mChannelMgrs[i] = 0;
        }
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80036420(JASTrack* track) {
    fn_80033338(track);
    fn_80039964(&track->mPort);
    fn_80036750(track);
    fn_80033058(track->unk_0x080);
    track->mOscData[0] = lbl_8045D368;
    track->mOscData[1] = lbl_8045D380;
    for (int i = 0; i < 4; i++) {
        track->mAdsrTable[i] = lbl_8045D350[i];
    }
    track->mParent = 0;
    for (int i = 0; i < 16; i++) {
        track->mChildren[i] = 0;
    }
    fn_80039368(track->mChannelMgrs[0]);
    track->mChannelMgrCount = 1;
    for (int i = 1; i < 4; i++) {
        if (track->mChannelMgrs[i] != NULL) {
            freeChannelMgr(track->mChannelMgrs[i]);
            track->mChannelMgrs[i] = 0;
        }
    }
    track->mBankList = &lbl_8052E330;
    track->unk_0x1D8 = 1.0f;
    track->unk_0x1DC = 1.0f;
    track->mVibDepth = 0.0f;
    track->mVibPitch = 1.0f;
    track->mTremDepth = 0.0f;
    track->mTremPitch = 1.0f;
    track->mVibDelay = 0;
    track->mTremDelay = 0;
    track->unk_0x218 = 1.0f;
    track->mDirectRelease = 0;
    track->mSkipSamples = 0;
    track->mTempo = 120;
    track->mTimebase = 48;
    track->mTempoRate = 1.0f;
    fn_80037804(track);
    track->unk_0x22A = 0;
    track->unk_0x22B = 60;
    track->mBankNumber = 0;
    track->mProgNumber = 0xF0;
    track->unk_0x230 = 12;
    track->mNoteOnPrio = 0x40;
    track->mReleasePrio = 0;
    track->mGateRate = 100;
    track->unk_0x234[0] = 0x150;
    track->unk_0x234[1] = 0x210;
    track->unk_0x234[2] = 0x352;
    track->unk_0x234[3] = 0x412;
    track->unk_0x234[4] = 0;
    track->unk_0x234[5] = 0;
    for (int i = 0; i < 8; i++) {
        track->unk_0x1F4[i] = 0;
    }
    track->unk_0x1F4[0] = 0x7FFF;
    for (int i = 0; i < 8; i++) {
        track->unk_0x204[i] = 0;
    }
    track->unk_0x204[0] = 0x7FFF;
    track->unk_0x214 = 0;
    track->unk_0x244_0 = false;
    track->mPaused = false;
    track->unk_0x244_2 = 1;
    track->mTempoChanged = 1;
    track->mAutoDelete = 0;
    track->unk_0x244_4 = 0;
    track->unk_0x244_6 = 0;
    track->unk_0x240 = 0;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma auto_inline off /* fn_80036420 calls it */
extern "C" void fn_80036750(JASTrack* track) {
    track->mMoveParams[0].mCurrent = 1.0f;
    track->mMoveParams[1].mCurrent = 0.0f;
    track->mMoveParams[3].mCurrent = 0.5f;
    track->mMoveParams[2].mCurrent = 0.0f;
    track->mMoveParams[4].mCurrent = 0.0f;
    track->mMoveParams[5].mCurrent = 0.0f;
    for (int i = 0; i < TRACK_MOVE_PARAM_MAX; i++) {
        track->mMoveParams[i].mTime = 0;
        track->mMoveParams[i].mTarget = track->mMoveParams[i].mCurrent;
    }
}
#pragma auto_inline reset
#pragma cplusplus reset

void fn_800367C4(JASTrack* track, u32 index, JASSoundParams* params) {
    track->mChannelMgrs[index]->unk_0x48 = params;
}

void fn_800367D8(void) {
    fn_80033394();
}

#pragma cplusplus on
extern "C" void fn_800367F8(JASTrack* track) {
    JASCriticalSection cs;
    fn_80039154(&lbl_8052E77C, track);
    track->unk_0x240 = 1;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80036848(JASTrack* track) {
    JASCriticalSection cs;
    track->unk_0x244_6 = 1;
}
#pragma cplusplus reset

void fn_8003688C(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x240) = 1;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800393D8(TChannelMgr* mgr);
extern "C" void fn_80036898(JASTrack* track) {
    for (int i = 0; i < 16; i++) {
        JASTrack* child = track->mChildren[i];
        if (child) {
            fn_80036898(child);
            if (child->mAutoDelete) {
                fn_8003626C(child, 1);
                track->mChildren[i] = 0;
            }
        }
    }
    for (u32 i = 0; i < track->mChannelMgrCount; i++) {
        TChannelMgr* mgr = track->mChannelMgrs[i];
        if (mgr) {
            fn_800393D8(mgr);
        }
    }
    track->mParent = 0;
    track->unk_0x240 = 2;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

BOOL fn_80036BA8(JASTrack* track, u32 index, JASTrack* child) {
    if (track->mChildren[index] != NULL) {
        return FALSE;
    }
    child->mParent = track;
    track->mChildren[index] = child;
    return TRUE;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_80036BD4(JASTrack* track, u32 index) {
    JASTrack* child = track->mChildren[index];

    if (child != NULL) {
        fn_800378A0(fn_800388EC(track), 0, 1.0f);
        fn_80036898(child);
        if (child->mAutoDelete) {
            fn_8003626C(child, 1);
            track->mChildren[index] = 0;
        }
    }
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASTrack* fn_80036CA8(JASTrack* track, u32 index) {
    JASTrack* child = track->mChildren[index];
    if (child != NULL) {
        switch (child->unk_0x240) {
            case 0:
                break;
            case 1:
                fn_800378A0(fn_800388EC(track), 0, 1.0f);
                fn_80036898(child);
                /* fallthrough */
            case 2: {
                u8 autoDelete = child->mAutoDelete;
                fn_80036420(child);
                child->mAutoDelete = autoDelete;
                track->mChildren[index] = 0;
                fn_80036BA8(track, index, child);
                break;
            }
        }
    } else {
        child = newTrack();
        if (child == NULL) {
            return 0;
        }
        child->mAutoDelete = 1;
        fn_80036BA8(track, index, child);
    }
    fn_80036310(child, track->mChannelMgrCount);
    child->unk_0x244_2 = track->unk_0x244_2;
    child->mBankNumber = track->mBankNumber;
    child->mProgNumber = track->mProgNumber;
    child->mNoteOnPrio = track->mNoteOnPrio;
    child->mReleasePrio = track->mReleasePrio;
    child->mSkipSamples = track->mSkipSamples;
    for (int i = 0; i < 8; i++) {
        child->unk_0x1F4[i] = track->unk_0x1F4[i];
    }
    for (int i = 0; i < 8; i++) {
        child->unk_0x204[i] = track->unk_0x204[i];
    }
    child->unk_0x214 = track->unk_0x214;
    for (int i = 0; i < 6; i++) {
        child->unk_0x234[i] = track->unk_0x234[i];
    }
    return child;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_80037050(JASTrack* track, u32 index, u32 value) {
    track->unk_0x234[index] = value;
}

void fn_80037060(JASTrack* track, u8 value) {
    track->unk_0x22B = value;
    track->unk_0x22B += fn_8003843C(track);
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" BOOL fn_8003709C(JASTrack* track, u32 index, s32 key, u32 velocity) {
    if (fn_800385AC(track)) {
        return FALSE;
    }
    BOOL result = TRUE;
    key += fn_8003843C(track);
    for (u32 i = 0; i < track->mChannelMgrCount; i++) {
        if (track->mChannelMgrs[i] != 0) {
            fn_80039454(track->mChannelMgrs[i], index, 0);
            JASChannel* channel = JASTrack_channelStart(track, track->mChannelMgrs[i], key, velocity, 0);
            if (channel == 0) {
                result = FALSE;
            }
            track->mChannelMgrs[i]->mChannels[index] = channel;
        }
    }
    return result;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" BOOL fn_80037214(JASTrack* track, u32 note, u32 velocity, f32 gate, u32 flags) {
    note += fn_8003843C(track);
    if (track->mGateRate != 100) {
        gate *= track->mGateRate / 100.0f;
    }
    u32 time = fn_80037BC8(track, gate);
    u32 updateTimer = (flags & 6) ? 0 : time;
    u32 startKey = (flags & 1) ? track->unk_0x22B : note;
    for (u32 i = 0; i < track->mChannelMgrCount; i++) {
        TChannelMgr* mgr = track->mChannelMgrs[i];
        if (mgr != 0) {
            if (!track->unk_0x244_4) {
                fn_80039454(mgr, 0, 0);
                if (!fn_800385AC(track)) {
                    mgr->mChannels[0] = JASTrack_channelStart(track, mgr, startKey, velocity, updateTimer);
                }
            } else {
                JASChannel* channel = mgr->mChannels[0];
                if (channel != 0) {
                    channel->mKey = startKey - channel->mBaseKey;
                    channel->mVelocity = velocity;
                    channel->mUpdateTimer = updateTimer;
                }
            }
            if ((flags & 1) && mgr->mChannels[0] != 0) {
                fn_8002AE78(mgr->mChannels[0], note - startKey, time);
            }
        }
    }
    track->unk_0x244_4 = (flags >> 1) & 1;
    track->unk_0x22B = note;
    return TRUE;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma use_lmw_stmw on
BOOL fn_8003744C(JASTrack* track, u32 index, u16 release) {
    BOOL result = TRUE;
    u32 i;

    for (i = 0; i < track->mChannelMgrCount; i++) {
        TChannelMgr* mgr = track->mChannelMgrs[i];
        if (mgr != NULL && !fn_80039454(mgr, index, release)) {
            result = FALSE;
        }
    }
    return result;
}
#pragma use_lmw_stmw reset
u8 fn_800374C8(JASTrack* track, u32 index) {
    u32 i;

    for (i = 0; i < track->mChannelMgrCount; i++) {
        TChannelMgr* mgr = track->mChannelMgrs[i];
        if (mgr != NULL && mgr->mChannels[index] != NULL) {
            return FALSE;
        }
    }
    return TRUE;
}

void fn_8003750C(JASTrack* track, JASChannel* channel) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (track->mOscData[i].mTable != NULL) {
            fn_8002AE34(channel, i, &track->mOscData[i]);
        }
    }
}

void fn_80037578(JASTrack* track) {
    s32 i;

    for (i = 0; i < TRACK_MOVE_PARAM_MAX; i++) {
        MoveParam* param = &track->mMoveParams[i];

        if (param->mTime != 0) {
            param->mCurrent += (param->mTarget - param->mCurrent) / param->mTime;
            param->mTime--;
        }
    }
}

void fn_80037664(JASTrack* track, f32 panRate) {
    u32 i;

    fn_80037804(track);
    for (i = 0; i < track->mChannelMgrCount; i++) {
        TChannelMgr* mgr = track->mChannelMgrs[i];

        if (mgr != NULL) {
            f32 volume = track->mMoveParams[0].mCurrent * track->mMoveParams[0].mCurrent;
            f32 pitch = 1.0f;
            f32 bend = 0.33333334f * (track->mMoveParams[1].mCurrent * track->unk_0x230);
            f32 pan = (track->mMoveParams[3].mCurrent - 0.5f) * track->unk_0x218;
            f32 fxMix = track->mMoveParams[2].mCurrent;
            f32 dolby = track->mMoveParams[4].mCurrent;
            JASSoundParams* params = mgr->unk_0x48;

            if (params != NULL) {
                volume *= params->mVolume;
                pitch *= params->mPitch;
                pan += params->mPan - 0.5f;
                fxMix += params->mFxMix;
                dolby += params->mDolby;
            }
            pan *= panRate;
            if (track->mParent == NULL) {
                mgr->mVolume = volume;
                mgr->mPitch = pitch;
                mgr->mPan = pan;
                mgr->mDolby = fxMix;
                mgr->unk_0x34 = dolby;
                mgr->mFxMix = bend;
            } else {
                TChannelMgr* parentMgr = track->mParent->mChannelMgrs[i];

                if (parentMgr == NULL) {
                    parentMgr = track->mParent->mChannelMgrs[0];
                }
                mgr->mVolume = parentMgr->mVolume * volume;
                mgr->mPitch = parentMgr->mPitch * pitch;
                mgr->mPan = parentMgr->mPan - 0.5f + pan;
                mgr->mDolby = parentMgr->mDolby + fxMix;
                mgr->unk_0x34 = parentMgr->unk_0x34 + dolby;
                mgr->mFxMix = parentMgr->mFxMix + bend;
            }
            mgr->mPan += 0.5f;
        }
    }
}

void fn_80037804(JASTrack* track) {
    if (track->mParent == NULL) {
        f32 rate = 1.3333334f * (track->mTimebase * track->mTempo) / fn_8002A1F0();

        track->unk_0x1DC = track->mTempoRate * rate;
    } else {
        track->mTempo = track->mParent->mTempo;
        track->mTimebase = track->mParent->mTimebase;
        track->unk_0x1DC = track->mParent->unk_0x1DC;
    }
}

#pragma use_lmw_stmw on
void fn_800378A0(JASTrack* track, u8 param_1, f32 param_2) {
    s32 i;

    if (!param_1) {
        param_1 = track->mTempoChanged;
    }
    track->mTempoChanged = FALSE;
    if (param_1) {
        fn_80037664(track, param_2);
    }
    param_2 *= track->unk_0x218;
    for (i = 0; i < 16; i++) {
        JASTrack* child = track->mChildren[i];
        if (child != NULL && child->unk_0x240 == 1) {
            fn_800378A0(child, param_1, param_2);
        }
    }
}
#pragma use_lmw_stmw reset

u32 fn_80037BC8(JASTrack* track, f32 time) {
    f32 count;

    if (track->unk_0x244_2) {
        count = time / track->unk_0x1DC;
    } else {
        count = time * (120.0f / track->mTimebase);
        count *= fn_8002A1F8() / 10.0f;
    }
    return fn_80067334(count);
}

void fn_80037C64(JASTrack* track, u32 index, f32 target, u32 time) {
    MoveParam* param = &track->mMoveParams[index];

    param->mTarget = target;
    if (time == 0) {
        param->mCurrent = param->mTarget;
    }
    param->mTime = time;
}

#pragma use_lmw_stmw on
void fn_80037C8C(JASTrack* track, u16 release) {
    u8 i;
    s32 j;

    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        fn_8003744C(track, i, release);
    }
    for (j = 0; j < 16; j++) {
        JASTrack* child = track->mChildren[j];
        if (child != NULL && child->unk_0x240 == 1) {
            fn_80037C8C(child, release);
        }
    }
}
#pragma use_lmw_stmw reset

void fn_80037F1C(JASTrack* track, JASTrackFlag paused) {
    track->mPaused = paused;
    if (paused) {
        fn_80037C8C(track, 10);
    }
}

void fn_80037F54(JASTrack* track, u32 index, const JASOscillatorPoint* table) {
    track->mOscData[index].mTable = table;
    if (index != 0) {
        track->mOscData[index].mReleaseTable = table;
    }
}

void fn_80037C8C(JASTrack* track, u16 release);
extern const JASOscillatorData lbl_8045D368;
#pragma cplusplus on
extern "C" void fn_80037F70(JASTrack* track, s16 attack, s16 decay, s16 decay2, s16 sustain, u16 release) {
    track->mOscData[0] = lbl_8045D368;
    track->mOscData[0].mTable = track->mAdsrTable;
    track->mAdsrTable[0].mTime = attack;
    track->mAdsrTable[1].mTime = decay;
    track->mAdsrTable[2].mTime = decay2;
    track->mAdsrTable[2].mValue = sustain;
    track->mDirectRelease = release;
}
#pragma cplusplus reset
void fn_80037FC8(JASTrack* __restrict track, const s16* __restrict values) {
    s32 i;

    for (i = 0; i < 8; i++) {
        track->unk_0x1F4[i] = values[i];
    }
    track->unk_0x214 &= lbl_8053B288;
    track->unk_0x214 |= 8;
}

void fn_80038028(JASTrack* __restrict track, const s16* __restrict values) {
    track->unk_0x204[0] = values[0];
    track->unk_0x204[1] = values[1];
    track->unk_0x204[2] = values[2];
    track->unk_0x204[3] = values[3];
    track->unk_0x204[4] = values[4];
    track->unk_0x204[5] = values[5];
    track->unk_0x204[6] = values[6];
    track->unk_0x204[7] = values[7];
    track->unk_0x214 |= lbl_8053B288;
}

u16 fn_8003807C(JASTrack* track, u32 index) {
    return fn_800399B4(&track->mPort, index);
}

void fn_80039A20(JASTrackPort* port, u32 index, u16 value);
void fn_800380A0(JASTrack* track, u32 index, u16 value) {
    fn_80039A20(&track->mPort, index, value);
}

void fn_800380C4(JASTrack* track, u32 index, u16 value) {
    fn_800399FC(&track->mPort, index, value);
    if (index == 0 || index == 1) {
        void* intrMgr = track;
        u32 interrupt = 3;

        if (index == 0) {
            interrupt = 2;
        }
        fn_800334D0(intrMgr, interrupt);
    }
}

u16 fn_800399D8(JASTrackPort* port, u32 index);
u16 fn_80038128(JASTrack* track, u32 index) {
    return fn_800399D8(&track->mPort, index);
}

void fn_800394DC(TChannelMgr* mgr, JASPauseFlag value);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800394DC(TChannelMgr* mgr, JASPauseFlag value);
extern "C" void fn_8003814C(JASTrack* track, JASPauseFlag value) {
    for (u32 i = 0; i < track->mChannelMgrCount; i++) {
        if (track->mChannelMgrs[i]) {
            fn_800394DC(track->mChannelMgrs[i], value);
        }
    }
    for (int i = 0; i < 16; i++) {
        JASTrack* child = track->mChildren[i];
        if (child) {
            fn_8003814C(child, value);
        }
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

void fn_800383D4(JASTrack* track, JASPauseFlag value) {
    if (track->unk_0x244_0 != value) {
        track->unk_0x244_0 = value;
        fn_8003814C(track, value);
        fn_800334D0(track, value == 0);
    }
}

#pragma use_lmw_stmw on
s32 fn_8003843C(JASTrack* track) {
    return track->mParent != NULL ? track->unk_0x22A + fn_8003843C(track->mParent) : track->unk_0x22A;
}

#pragma cplusplus on
extern "C" bool fn_800385AC(JASTrack* track) {
    if (track->mParent != NULL) {
        return track->mPaused || fn_800385AC(track->mParent);
    }
    return track->mPaused;
}
#pragma cplusplus reset

#pragma use_lmw_stmw reset

void fn_8003872C(JASTrack* track, u16 tempo) {
    track->mTempo = tempo;
    track->mTempoChanged = TRUE;
}

void fn_80038744(JASTrack* track, f32 rate) {
    track->mTempoRate = rate;
    track->mTempoChanged = TRUE;
}

void fn_8003875C(JASTrack* track, u16 timebase) {
    track->mTimebase = timebase;
    track->mTempoChanged = TRUE;
}

void fn_80038774(s32 type, JASChannel* channel, JASDspTChannel* dspChannel, void* data) {
    TChannelMgr* mgr = (TChannelMgr*)data;
    JASTrack* track = mgr->mTrack;
    s32 i;

    switch (type) {
        case 0:
        case 1:
            channel->mParams.mVolume = mgr->mVolume;
            channel->mParams.mPitch = mgr->mPitch;
            channel->mParams.mFxMix = mgr->mFxMix;
            channel->mParams.mPan = mgr->mPan;
            channel->mParams.mDolby = mgr->mDolby;
            channel->mParams.unk_0x14 = mgr->unk_0x34;
            JASChannel_setVibrate(channel, track->mVibDepth, track->mVibPitch);
            JASChannel_setTremolo(channel, track->mTremDepth, track->mTremPitch);
            if (track->unk_0x214 & 0x20) {
                fn_8002D4C4(dspChannel, track->unk_0x204);
            }
            if (track->unk_0x214 & 0x1F) {
                fn_8002D508(dspChannel, track->unk_0x1F4);
            }
            fn_8002D48C(dspChannel, track->unk_0x214);
            fn_8002D54C(dspChannel, 32767.0f * track->mMoveParams[5].mCurrent);
            break;
        case 3:
            fn_8002AD9C(channel, 0);
            fn_8002C19C(channel);
            mgr->mChannels[0] = NULL;
            break;
        case 2:
            for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
                if (channel == mgr->mChannels[i]) {
                    mgr->mChannels[i] = NULL;
                    break;
                }
            }
            break;
    }
}

JASTrack* fn_800388EC(JASTrack* track) {
    while (track->mParent != NULL) {
        track = track->mParent;
    }
    return track;
}

#pragma dont_inline on /* fn_800391E0 calls it */
s32 fn_80039060(JASTrack* track) {
    if (track->unk_0x244_6) {
        fn_800378A0(track, 1, 1.0f);
        fn_80036898(track);
        return -1;
    }

    while (track->unk_0x1D8 >= 1.0f) {
        track->unk_0x1D8 -= 1.0f;
        if (fn_80038904(track) < 0) {
            fn_800378A0(track, 0, 1.0f);
            fn_80036898(track);
            return -1;
        }
    }

    track->unk_0x1D8 += track->unk_0x1DC;
    fn_800378A0(track, 0, 1.0f);
    return 0;
}
#pragma dont_inline reset

s32 fn_80039130(void* list) {
    fn_800391E0(list);
    return 0;
}

#pragma cplusplus on
/* JSystem's JGadget::TNodeLinkList */
struct TNodeLinkList {
    struct iterator {
        iterator(TLinkListNode* node) { mNode = node; }

        iterator& operator++() {
            mNode = mNode->mNext;
            return *this;
        }
        friend bool operator==(iterator a, iterator b) { return a.mNode == b.mNode; }

        /* 0x0 */ TLinkListNode* mNode;
    };

    iterator begin() {
        iterator iter(mEnd.mNext);
        return iter;
    }
    iterator end() {
        iterator iter(&mEnd);
        return iter;
    }

    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mEnd;
};

extern "C" u8 fn_8002C420(s32 (*callback)(void*), void* arg);
extern "C" s32 fn_80039130(void* list);
extern "C" TNodeLinkList::iterator fn_80087950(TNodeLinkList* list, TNodeLinkList::iterator pos, TLinkListNode* node);
extern "C" void fn_800879A0(TNodeLinkList* list, TLinkListNode* node); /* TNodeLinkList::Remove */

/* JSystem's JGadget::TLinkList<JASTrack, -0x248>; not a template, those are instantiated after the cplusplus reset */
struct TTrackLinkList : public TNodeLinkList {
    struct iterator : public TNodeLinkList::iterator {
        explicit iterator(TNodeLinkList::iterator iter) : TNodeLinkList::iterator(iter) {}

        iterator& operator++() {
            TNodeLinkList::iterator::operator++();
            return *this;
        }
        JASTrack& operator*() const { return *Element_toValue(mNode); }
        friend bool operator==(iterator a, iterator b) {
            return (TNodeLinkList::iterator&)a == (TNodeLinkList::iterator&)b;
        }
        friend bool operator!=(iterator a, iterator b) { return !(a == b); }
    };

    static TLinkListNode* Element_toNode(JASTrack* element) { return &element->mNode; }
    static JASTrack* Element_toValue(TLinkListNode* node) { return (JASTrack*)((u8*)node - 0x248); }

    iterator begin() {
        return iterator(TNodeLinkList::begin());
    }
    iterator end() {
        return iterator(TNodeLinkList::end());
    }

    void Remove(JASTrack* element) { fn_800879A0(this, Element_toNode(element)); }

    iterator Insert(iterator pos, JASTrack* element) {
        return iterator(fn_80087950(this, pos, Element_toNode(element)));
    }

    void Push_back(JASTrack* element) { Insert(end(), element); }
};

/* JASTrack with its destructor (out of line: fn_8003626C) and operator delete */
struct JASTrackObject : public JASTrack {
    ~JASTrackObject() {
        for (int i = 1; i < 4; i++) {
            freeChannelMgr(mChannelMgrs[i]);
        }
    }
    void operator delete(void* ptr) { freeTrack((JASTrack*)ptr); }
};

/* JSystem's JASTrack::TList */
struct TTrackList : public TTrackLinkList {
    /* 0xC */ u8 mCallbackRegistered;
};

extern "C" void fn_80039154(TTrackList* list, JASTrack* track) {
    if (!list->mCallbackRegistered) {
        if (!fn_8002C420(fn_80039130, list)) {
            return;
        }
        list->mCallbackRegistered = true;
    }
    list->Push_back(track);
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void fn_800391E0(TTrackList* list) {
    TTrackLinkList::iterator it = list->begin();
    TTrackLinkList::iterator end = list->end();
    while (it != end) {
        TTrackLinkList::iterator next = it;
        ++next;
        JASTrack* track = &*it;
        if (fn_80039060(track) < 0) {
            list->Remove(track);
            if (track->mAutoDelete) {
                fn_8003626C(track, 1);
            }
        }
        it = next;
    }
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset

TChannelMgr* fn_800392F4(TChannelMgr* mgr, JASTrack* track) {
    s32 i;

    mgr->mVolume = 1.0f;
    mgr->mPitch = 1.0f;
    mgr->mFxMix = 0.0f;
    mgr->mPan = 0.5f;
    mgr->mDolby = 0.0f;
    mgr->unk_0x34 = 0.0f;
    mgr->unk_0x48 = 0;
    mgr->mTrack = track;

    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        mgr->mChannels[i] = NULL;
    }
    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        mgr->unk_0x38[i] = 0;
    }
    return mgr;
}

void fn_80039368(TChannelMgr* mgr) {
    s32 i;

    mgr->unk_0x48 = 0;
    mgr->mVolume = 1.0f;
    mgr->mPitch = 1.0f;
    mgr->mFxMix = 0.0f;
    mgr->mPan = 0.5f;
    mgr->mDolby = 0.0f;
    mgr->unk_0x34 = 0.0f;

    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        mgr->mChannels[i] = NULL;
    }
    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        mgr->unk_0x38[i] = 0;
    }
}

void fn_800393D8(TChannelMgr* mgr) {
    s32 i;

    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        JASChannel* channel = mgr->mChannels[i];

        if (channel != NULL) {
            fn_8002AD9C(channel, 0);
            fn_8002C19C(channel);
            mgr->mChannels[i] = NULL;
        }
    }
}

u8 fn_80039454(TChannelMgr* mgr, u32 index, u16 directRelease) {
    JASChannel* channel = mgr->mChannels[index];

    if (channel == NULL) {
        return FALSE;
    }
    if (directRelease == 0) {
        fn_8002AD9C(channel, 0);
    } else {
        fn_8002AD9C(channel, directRelease);
    }
    fn_8002C19C(channel);
    mgr->mChannels[index] = NULL;
    return TRUE;
}

void fn_800394DC(TChannelMgr* mgr, JASPauseFlag value) {
    s32 i;

    for (i = 0; i < TRACK_CHANNEL_MAX; i++) {
        JASChannel* channel = mgr->mChannels[i];

        if (channel != NULL) {
            channel->unk_0x4 = value;
        }
    }
}

void fn_80039560(MoveParam_* param) {
    param->mValue = 0.0f;
    param->mTarget = 0.0f;
    param->mCount = 0;
}

