/* Functions from 0x80030BD0 to 0x80031844, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80030EA4 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04;
    /* 0x05 */ u8 unk_0x05;
    /* 0x06 */ u8 unk_0x06[0x22];
    /* 0x28 */ s32* unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
} UnkStruct_80030EA4;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JSUTree {
    /* 0x00 */ JSUPtrList mList;
    /* 0x0C */ JSUPtrLink mLink;
} JSUTree; // size 0x1C

typedef struct JASHeap {
    /* 0x00 */ JSUTree mTree;
    /* 0x1C */ u8 mMutex[0x18];
    /* 0x34 */ void* mDisposer;
    /* 0x38 */ u8* mBase;
    /* 0x3C */ u32 mSize;
    /* 0x40 */ u32 unk_0x40;
} JASHeap; // size 0x44

typedef struct JASDisposer {
    /* 0x00 */ void* vtable;
} JASDisposer;

/* Probably JASWaveArc: a JASDisposer that owns a heap. */
typedef struct JASWaveArc {
    /* 0x00 */ JASDisposer mDisposer;
    /* 0x04 */ JASHeap mHeap;
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ s32 mEntryNum;
    /* 0x54 */ u32 mFileLength;
    /* 0x58 */ u16 unk_0x58;
    /* 0x5A */ u16 unk_0x5A;
    /* 0x5C */ u8 mMutex[0x18];
} JASWaveArc;

extern s32 lbl_80539BD8[2];

#pragma cplusplus on
typedef struct JASWaveInfo {
    JASWaveInfo() {
        mBaseKey = 60;
        unk_0x24 = lbl_80539BD8;
    }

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
#pragma cplusplus reset

typedef struct JASWaveHandle {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JASWaveInfo mWaveInfo;
    /* 0x2C */ JASHeap* mHeap;
} JASWaveHandle; // size 0x30

/* Probably JASSimpleWaveBank: a JASWaveBank and a JASWaveArc. */
typedef struct JASSimpleWaveBank {
    /* 0x00 */ void* vtable;
    /* 0x04 */ JASWaveArc mWaveArc;
    /* 0x78 */ JASWaveHandle* mWaveTable;
    /* 0x7C */ u32 mWaveTableSize;
} JASSimpleWaveBank; // size 0x80

/* Argument of the wave arc's load callback. */
typedef struct JASWaveArcLoadParams {
    /* 0x00 */ JASWaveArc* mWaveArc;
    /* 0x04 */ s32 mEntryNum;
    /* 0x08 */ u8* mBase;
    /* 0x0C */ u32 unk_0x0C;
} JASWaveArcLoadParams; // size 0x10

void fn_80043568(void* mutex); /* OSLockMutex */
void fn_80043644(void* mutex); /* OSUnlockMutex */
u32 fn_8007ED6C(s32 entryNum, u8* dst, s32 arg2, s32 arg3, s32 arg4, s32 arg5);

#pragma cplusplus on
/* JSystem's scoped lock. */
class JASCriticalSection {
public:
    JASCriticalSection(void* mutex) {
        mMutex = mutex;
        fn_80043568(mMutex);
    }
    ~JASCriticalSection() { fn_80043644(mMutex); }

private:
    /* 0x00 */ void* mMutex;
};

/* JASWaveArc::loadSetup */
static inline bool loadSetup(JASWaveArc* self, u32 arg1) {
    JASCriticalSection lock(self->mMutex);

    if (self->unk_0x58 != arg1) {
        return false;
    }
    if (self->unk_0x4C != 1) {
        return false;
    }
    self->unk_0x48 = 1;
    self->unk_0x4C = 2;
    return true;
}

/* Only declares the virtual functions, to call them on a JASWaveArc. */
class JASWaveArcVirtual {
public:
    /* 0x08 */ virtual ~JASWaveArcVirtual();
    /* 0x0C */ virtual void onDispose();
    /* 0x10 */ virtual void onLoadDone();
    /* 0x14 */ virtual void onEraseDone();
};
#pragma cplusplus reset

extern JASHeap* lbl_8053A360; /* JASWaveArcLoader's ARAM heap */

void* fn_800282C0(void);                                                  /* JASDvd::getThreadPointer */
JASHeap* fn_80028C98(void);                                               /* JASKernel::getAramHeap */
u8 fn_800283E8(JASHeap* self, JASHeap* parent, u32 size);                 /* JASHeap::alloc */
u32 fn_800285B8(JASHeap* self);                                           /* JASHeap::free */
s32 fn_80029300(void* thread, void* callback, const void* msg, u32 size); /* JASTaskThread::sendCmdMsg */
void fn_80031074(JASWaveArcLoadParams* params);

/* JASWaveArcLoader::getRootHeap */
static inline JASHeap* getRootHeap(void) {
    return lbl_8053A360 != NULL ? lbl_8053A360 : fn_80028C98();
}

#pragma cplusplus on
/* JASWaveArc::sendLoadCmd */
static inline bool sendLoadCmd(JASWaveArc* self) {
    JASCriticalSection lock(self->mMutex);

    self->unk_0x48 = 0;
    self->unk_0x4C = 1;

    JASWaveArcLoadParams params;
    params.mWaveArc = self;
    params.mEntryNum = self->mEntryNum;
    params.mBase = self->mHeap.mBase;
    params.unk_0x0C = ++self->unk_0x58;
    self->unk_0x5A++;
    if (fn_80029300(fn_800282C0(), (void*)fn_80031074, &params, sizeof(params)) == 0) {
        fn_800285B8(&self->mHeap);
        return false;
    }
    return true;
}
#pragma cplusplus reset

typedef struct DVDFileInfo {
    /* 0x00 */ u8 unk_0x00[0x34];
    /* 0x34 */ u32 length;
    /* 0x38 */ void* callback;
} DVDFileInfo; // size 0x3C

/* JASChannel */
typedef struct JASChannel {
    /* 0x000 */ u8 unk_0x000[0x18];
    /* 0x018 */ void* mBank;
    /* 0x01C */ u8 unk_0x01C[0x32 - 0x1C];
    /* 0x032 */ u16 mDirectRelease; /* of the first oscillator */
    /* 0x034 */ u8 unk_0x034[0x98 - 0x34];
    /* 0x098 */ u16 mPriority;
    /* 0x09A */ u8 unk_0x09A[0xB4 - 0x9A];
    /* 0x0B4 */ f32 unk_0x0B4;
    /* 0x0B8 */ f32 unk_0x0B8;
    /* 0x0BC */ f32 unk_0x0BC;
    /* 0x0C0 */ f32 unk_0x0C0;
    /* 0x0C4 */ f32 unk_0x0C4;
    /* 0x0C8 */ s16 mKey;
    /* 0x0CA */ s16 mVelocity;
    /* 0x0CC */ u8 unk_0x0CC[0xDC - 0xCC];
    /* 0x0DC */ s32 unk_0x0DC;
    /* 0x0E0 */ JASWaveInfo mWaveInfo;
    /* 0x108 */ u32 unk_0x108;
} JASChannel; // size 0x10C

typedef void (*JASChannelCallback)(u32 type, JASChannel* channel, void* dspChannel, void* data);

/* A JASMemPool */
typedef struct GlobalObject GlobalObject;

extern GlobalObject lbl_804B21CC;  /* JASChannel's memory pool */
extern const u8 lbl_8045D1B4[];    /* oscillator data */
extern const f32 lbl_8053B1FC;     /* 16736.0f */

BOOL OSDisableInterrupts(void);
BOOL OSRestoreInterrupts(BOOL level);
void* fn_80028A8C(GlobalObject* pool, u32 size);                                      /* JASGenericMemPool::alloc */
JASChannel* fn_8002AAF8(JASChannel* self, JASChannelCallback callback, void* data);   /* JASChannel::JASChannel */
s32 fn_8002AC14(JASChannel* self);                                                    /* JASChannel::play */
void fn_8002AE34(JASChannel* self, u32 index, const void* data);                      /* JASChannel::setOscInit */
f32 fn_8002A1F0(void);                                                                /* JASDriver::getDacRate */

void* fn_80028C0C(void);                              /* JASDram */
char* fn_8006D950(char* dst, const char* src);        /* strcat */
void fn_800845A4(void* ptr);                          /* operator delete[] */
s32 fn_8004810C(const char* path);                    /* DVDConvertPathToEntrynum */
BOOL fn_80048400(s32 entryNum, DVDFileInfo* fileInfo); /* DVDFastOpen */
BOOL fn_8004853C(DVDFileInfo* fileInfo);              /* DVDClose */

#pragma cplusplus on
/* JASWaveArc::eraseSetup */
static inline bool eraseSetup(JASWaveArc* self) {
    JASCriticalSection lock(self->mMutex);

    if (!self->unk_0x4C) {
        return false;
    } else if (self->unk_0x4C == 1) {
        self->unk_0x4C = 0;
        return false;
    } else {
        self->unk_0x48 = 0;
        self->unk_0x4C = 0;
        return true;
    }
}

/* JSystem's interrupt lock. */
class JASInterruptLock {
public:
    JASInterruptLock() { mLevel = OSDisableInterrupts(); }
    ~JASInterruptLock() { OSRestoreInterrupts(mLevel); }

private:
    /* 0x00 */ BOOL mLevel;
};

/* JASChannel::operator new */
static inline void* allocChannel(u32 size) {
    JASInterruptLock lock;
    return fn_80028A8C(&lbl_804B21CC, size);
}

/* new JASChannel(callback, data) */
static inline JASChannel* newChannel(JASChannelCallback callback, void* data) {
    JASChannel* channel = (JASChannel*)allocChannel(sizeof(JASChannel));

    if (channel != NULL) {
        channel = fn_8002AAF8(channel, callback, data);
    }
    return channel;
}
#pragma cplusplus reset

extern const f32 lbl_8053B1F0; /* 1.0f */
extern const f32 lbl_8053B1F4; /* 0.0f */
extern const f32 lbl_8053B1F8; /* 0.5f */

#pragma cplusplus on
class JASInstParam {
public:
    JASInstParam() {
        mPitch = mVolume = lbl_8053B1F0;
        unk_0x04 = lbl_8053B1F4;
        mPan = lbl_8053B1F8;
        unk_0x10 = lbl_8053B1F4;
        unk_0x14 = 0;
        mWaveId = 0;
        mOscData = 0;
        mOscCount = 0;
        mIsPercussion = false;
        mDirectRelease = 0;
    }

    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 mWaveId;
    /* 0x1C */ const void** mOscData;
    /* 0x20 */ u32 mOscCount;
    /* 0x24 */ bool mIsPercussion;
    /* 0x26 */ u16 mDirectRelease;
}; // size 0x28

/* These only declare the virtual functions, to call them. */
class JASWaveHandleVirtual {
public:
    /* 0x08 */ virtual ~JASWaveHandleVirtual();
    /* 0x0C */ virtual const JASWaveInfo* getWaveInfo() const;
    /* 0x10 */ virtual u32 getWavePtr() const;
};

class JASWaveBankVirtual {
public:
    /* 0x08 */ virtual ~JASWaveBankVirtual();
    /* 0x0C */ virtual JASWaveHandleVirtual* getWaveHandle(u32 index) const;
};

class JASBank {
public:
    /* 0x08 */ virtual ~JASBank();
    /* 0x0C */ virtual bool getParam(int program, int key, int velocity, JASInstParam* param) const;
    bool getParam(int key, int velocity, JASInstParam* param) const;

    /* 0x04 */ JASWaveBankVirtual* mWaveBank;
};
#pragma cplusplus reset

/* JASWaveArc::setEntryNum */
static inline void setEntryNum(JASWaveArc* self, s32 entryNum) {
    DVDFileInfo fileInfo;

    if (entryNum < 0) {
        return;
    }
    if (!fn_80048400(entryNum, &fileInfo)) {
        return;
    }
    self->mFileLength = fileInfo.length;
    fn_8004853C(&fileInfo);
    self->mEntryNum = entryNum;
}

extern u8 lbl_80491B10[]; /* JASWaveArc vtable */
extern u8 lbl_80491B28[]; /* JASDisposer vtable */

JASHeap* fn_80028374(JASHeap* self, void* disposer);
void fn_80043530(void* mutex);
void dtor_80084580(void* ptr);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete);

static inline JASDisposer* JASDisposer_ct(JASDisposer* self) {
    self->vtable = lbl_80491B28;
    return self;
}

static inline void JASDisposer_dt(JASDisposer* self) {
    if (self != NULL) {
        self->vtable = lbl_80491B28;
    }
}

extern u8 lbl_804919E4[];
extern u8 lbl_80491A88[];
extern char lbl_80491AD0[];

extern u8 lbl_80491A28[]; /* JASWaveBank vtable */
extern u8 lbl_80491A9C[]; /* JASSimpleWaveBank vtable */

JASSimpleWaveBank* fn_80030C30(JASSimpleWaveBank* self, s16 shouldDelete);
JASWaveHandle* fn_80030CC0(JASWaveHandle* self, s16 shouldDelete);
UnkStruct_80030EA4* fn_80030EA4(UnkStruct_80030EA4* self);
JASWaveArc* fn_80030F58(JASWaveArc* self);
JASWaveArc* fn_80030FD0(JASWaveArc* self, s16 shouldDelete);
void fn_80066F08(void* array, void* dtor);
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count);
void* fn_80084514(u32 size, void* heap, s32 alignment);
char* fn_8006D9C0(char* dst, const char* src);
u32 strlen(const char* str);

JASSimpleWaveBank* fn_80030BD0(JASSimpleWaveBank* self) {
    self->vtable = lbl_80491A28;
    fn_80030F58(&self->mWaveArc);
    self->vtable = lbl_80491A9C;
    self->mWaveArc.mDisposer.vtable = lbl_80491A9C + 0x18;
    self->mWaveTable = NULL;
    self->mWaveTableSize = 0;
    return self;
}

JASSimpleWaveBank* fn_80030C30(JASSimpleWaveBank* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491A9C;
        self->mWaveArc.mDisposer.vtable = lbl_80491A9C + 0x18;
        fn_80066F08(self->mWaveTable, (void*)fn_80030CC0);
        fn_80030FD0(&self->mWaveArc, 0);
        if (self != NULL) {
            self->vtable = lbl_80491A28;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JASWaveHandle* fn_80030CC0(JASWaveHandle* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491A88;
        if (self != NULL) {
            self->vtable = lbl_804919E4;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

/* JASSimpleWaveBank::setWaveTableSize */
void fn_80030D1C(JASSimpleWaveBank* self, u32 size, void* heap) {
    void* block;

    fn_80066F08(self->mWaveTable, (void*)fn_80030CC0);
    /* new (heap, 0) JASWaveHandle[size] */
    block = fn_80084514(size * sizeof(JASWaveHandle) + 0x10, heap, 0);
    self->mWaveTable =
        (JASWaveHandle*)fn_800671B0(block, (void*)fn_80030EA4, (void*)fn_80030CC0, sizeof(JASWaveHandle), size);
    self->mWaveTableSize = size;
}

JASWaveHandle* fn_80030DA8(JASSimpleWaveBank* self, u32 index) {
    if (index >= self->mWaveTableSize) {
        return NULL;
    }
    return &self->mWaveTable[index];
}

#pragma cplusplus on
extern "C" void fn_80030DCC(JASSimpleWaveBank* __restrict self, s32 index, const JASWaveInfo* __restrict info) {
    self->mWaveTable[index].mWaveInfo = *info;
    self->mWaveTable[index].mWaveInfo.unk_0x24 = &self->mWaveArc.unk_0x48;
    self->mWaveTable[index].mHeap = &self->mWaveArc.mHeap;
}
#pragma cplusplus reset
u8* fn_80030E60(u8* self, u32 index) {
    if (index != 0) {
        return NULL;
    }
    if (self != NULL) {
        self += 4;
    }
    return self;
}

void* fn_80030E80(JASWaveHandle* self) {
    u8* base = self->mHeap->mBase;

    if (base == NULL) {
        return NULL;
    }
    return base + self->mWaveInfo.mOffsetStart;
}

UnkStruct_80030EA4* fn_80030EA4(UnkStruct_80030EA4* self) {
    self->vtable = lbl_804919E4;
    self->vtable = lbl_80491A88;
    self->unk_0x05 = 60;
    self->unk_0x28 = lbl_80539BD8;
    self->unk_0x2C = 0;
    return self;
}

s32 fn_80030ED8(s32 arg0) {
    return arg0 + 4;
}

s32 fn_80030EE0(void) {
    return 1;
}

void fn_80030EE8(void) {

}

void fn_80030EEC(void) {

}

void* fn_80030EF0(u8* self, s16 flag) {
    return fn_80030C30((JASSimpleWaveBank*)(self - 4), flag);
}

void fn_80030EF8(const char* path) {
    u32 len;

    fn_8006D9C0(lbl_80491AD0, path);
    len = strlen(lbl_80491AD0);
    if (lbl_80491AD0[len - 1] != '/') {
        lbl_80491AD0[len] = '/';
        lbl_80491AD0[len + 1] = '\0';
    }
}

JASWaveArc* fn_80030F58(JASWaveArc* self) {
    JASDisposer_ct(&self->mDisposer);
    self->mDisposer.vtable = lbl_80491B10;
    fn_80028374(&self->mHeap, &self->mDisposer);
    self->unk_0x48 = 0;
    self->unk_0x4C = 0;
    self->mEntryNum = -1;
    self->mFileLength = 0;
    self->unk_0x58 = 0;
    self->unk_0x5A = 0;
    fn_80043530(self->mMutex);
    return self;
}

JASWaveArc* fn_80030FD0(JASWaveArc* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mDisposer.vtable = lbl_80491B10;
        if (&self->mHeap != NULL && &self->mHeap.mTree != NULL) {
            if (&self->mHeap.mTree.mLink != NULL) {
                fn_80086E44(&self->mHeap.mTree.mLink, 0);
            }
            if (&self->mHeap.mTree.mList != NULL) {
                fn_80086EDC(&self->mHeap.mTree.mList, 0);
            }
        }
        JASDisposer_dt(&self->mDisposer);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
extern "C" void fn_80031074(JASWaveArcLoadParams* params) {
    JASWaveArc* arc = params->mWaveArc;

    if (fn_8007ED6C(params->mEntryNum, params->mBase, 0, 0, 0, 0) != 0) {
        arc->unk_0x5A--;
        if (loadSetup(arc, params->unk_0x0C)) {
            ((JASWaveArcVirtual*)arc)->onLoadDone();
        }
    }
}

#pragma cplusplus on
extern "C" bool fn_80031158(JASWaveArc* self, JASHeap* heap) {
    if (self->mEntryNum < 0) {
        return false;
    }

    JASCriticalSection lock(self->mMutex);

    if (self->unk_0x4C != 0) {
        return false;
    }
    if (heap == NULL) {
        heap = getRootHeap();
    }
    if (!fn_800283E8(&self->mHeap, heap, self->mFileLength)) {
        return false;
    }
    return sendLoadCmd(self);
}

#pragma cplusplus on
extern "C" void fn_800312B0(JASWaveArc* self) {
    if (eraseSetup(self)) {
        ((JASWaveArcVirtual*)self)->onEraseDone();
    }
}
extern "C" void fn_80031358(JASWaveArc* self, const char* fileName) {
    u32 len;
    char* path;
    s32 entryNum;

    len = strlen(lbl_80491AD0);
    len += strlen(fileName);
    path = (char*)fn_80084514(len + 1, fn_80028C0C(), -4);
    fn_8006D9C0(path, lbl_80491AD0);
    fn_8006D950(path, fileName);
    path[len] = '\0';
    entryNum = fn_8004810C(path);
    fn_800845A4(path);
    if (entryNum < 0) {
        return;
    }
    setEntryNum(self, entryNum);
}

extern "C" JASDisposer* fn_8003143C(JASDisposer* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491B28;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASChannel* fn_80031750(s32 oscType, u8 key, u8 velocity, u16 priority, JASChannelCallback callback, void* data);
#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASChannel* fn_80031484(JASBank* bank, s32 program, u8 key, u8 velocity, u16 priority,
                                   JASChannelCallback callback, void* data) {
    if (program >= 0xF0) {
        return fn_80031750(program - 0xF0, key, velocity, priority, callback, data);
    }
    if (bank == NULL) {
        return 0;
    }

    JASInstParam param;
    if (!bank->getParam(program, key, velocity, &param)) {
        return 0;
    }

    JASWaveBankVirtual* waveBank = bank->mWaveBank;
    if (waveBank == NULL) {
        return 0;
    }
    JASWaveHandleVirtual* waveHandle = waveBank->getWaveHandle(param.mWaveId);
    if (waveHandle == NULL) {
        return 0;
    }
    const JASWaveInfo* waveInfo = waveHandle->getWaveInfo();
    if (waveInfo == NULL) {
        return 0;
    }
    u32 wavePtr = waveHandle->getWavePtr();
    if (wavePtr == 0) {
        return 0;
    }

    JASChannel* channel = newChannel(callback, data);
    if (channel == NULL) {
        return 0;
    }
    channel->mPriority = priority;
    channel->mWaveInfo = *waveInfo;
    channel->unk_0x108 = wavePtr;
    channel->unk_0x0DC = param.unk_0x14;
    channel->mBank = bank;
    channel->unk_0x0BC = param.mPitch * (waveInfo->unk_0x04 / fn_8002A1F0());
    if (!param.mIsPercussion) {
        channel->mKey = key - waveInfo->mBaseKey;
    }
    channel->unk_0x0B4 = param.mVolume;
    channel->mVelocity = velocity;
    channel->unk_0x0C0 = param.mPan;
    channel->unk_0x0B8 = param.unk_0x04;
    channel->unk_0x0C4 = param.unk_0x10;
    for (u32 i = 0; i < param.mOscCount; i++) {
        fn_8002AE34(channel, i, param.mOscData[i]);
    }
    channel->mDirectRelease = param.mDirectRelease;
    if (!fn_8002AC14(channel)) {
        return 0;
    }
    return channel;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JASChannel* fn_80031750(s32 oscType, u8 key, u8 velocity, u16 priority, JASChannelCallback callback, void* data) {
    JASChannel* channel = newChannel(callback, data);

    if (channel == NULL) {
        return 0;
    }
    channel->mPriority = priority;
    channel->unk_0x108 = oscType;
    channel->unk_0x0DC = 2;
    channel->unk_0x0BC = lbl_8053B1FC / fn_8002A1F0();
    channel->mKey = key - channel->mWaveInfo.mBaseKey;
    channel->mVelocity = velocity;
    fn_8002AE34(channel, 0, lbl_8045D1B4);
    if (!fn_8002AC14(channel)) {
        return 0;
    }
    return channel;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

