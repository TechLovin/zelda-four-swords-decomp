/* Functions from 0x80028D24 to 0x8002A504, found by decomp-toolkit. */
#include "common.h"

typedef s64 OSTime;
typedef struct OSThread OSThread;
typedef struct JKRHeap JKRHeap;

typedef struct OSThreadQueue {
    /* 0x0 */ OSThread* head;
    /* 0x4 */ OSThread* tail;
} OSThreadQueue; // size 0x8

typedef struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ void* mList;
    /* 0x8 */ struct JSUPtrLink* mPrev;
    /* 0xC */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JSUPtrList {
    /* 0x0 */ JSUPtrLink* mHead;
    /* 0x4 */ JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JSUTree {
    /* 0x0 */ JSUPtrList mList;
    /* 0xC */ JSUPtrLink mLink;
} JSUTree; // size 0x1C

/* JAudio2's JASProbe */
typedef struct JASProbe {
    /* 0x000 */ const char* mName;
    /* 0x004 */ u32 mStartTime;
    /* 0x008 */ f32 mTime;
    /* 0x00C */ f32 mAverage;
    /* 0x010 */ f32 mMax;
    /* 0x014 */ f32 mSum;
    /* 0x018 */ f32 mHistory[100];
    /* 0x1A8 */ u32 mCount;
} JASProbe; // size 0x1AC

/* A JKRThread with a thread queue, the base of JASAudioThread */
typedef struct JASThread {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x4[0x78];
    /* 0x7C */ OSThreadQueue mThreadQueue;
    /* 0x84 */ u8 unk_0x84;
} JASThread; // size 0x88

typedef s16* (*JASMixCallback)(u32 count);

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
extern OSTime OSGetTime(void);
extern void OSInitThreadQueue(OSThreadQueue* queue);

extern JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 shouldDelete); // JSUPtrLink's destructor
extern JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete); // JSUPtrList's destructor
extern void dtor_80084580(void* ptr);                               // operator delete
extern void* fn_8008552C(void* self, JKRHeap* heap, u32 stackSize, s32 messageCount,
                         s32 priority); // JKRThread's constructor
extern s16 fn_80027E9C(s32 value);      // clamps to s16

void fn_80028DA8(s32 index, const char* name); // JASProbe::start
void fn_80028E14(s32 index);                   // JASProbe::stop

extern JKRHeap* lbl_8053A2C0;      // JASDram
extern void* lbl_80491898[];       // vtable
extern JASProbe* lbl_8052E1A8[16]; // JASProbe::sProbeTable
extern const char lbl_8045CB0C[];  // "MONO-MIX"

#pragma cplusplus on
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};
#pragma cplusplus reset

JSUTree* fn_80028D24(JSUTree* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self != NULL) {
            if (&self->mLink != NULL) {
                fn_80086E44(&self->mLink, 0);
            }
            if (&self->mList != NULL) {
                fn_80086EDC(&self->mList, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_80028D9C(void) {

}

s32 fn_80028DA0(s32 *arg0) {
    return *arg0;
}

#pragma cplusplus on
extern "C" void fn_80028DA8(s32 index, const char* name) {
    if (index < 16) {
        JASProbe* probe = lbl_8052E1A8[index];
        if (probe != NULL) {
            JASCriticalSection cs;
            probe->mName = name;
            probe->mStartTime = OSGetTime();
        }
    }
}
#pragma cplusplus reset

JASThread* fn_8002917C(JASThread* self, s32 priority, s32 messageCount, u32 stackSize) {
    fn_8008552C(self, lbl_8053A2C0, stackSize, messageCount, priority);
    self->vtable = lbl_80491898;
    self->unk_0x84 = FALSE;
    OSInitThreadQueue(&self->mThreadQueue);
    return self;
}

extern s32 lbl_8053A300;
extern s32 lbl_8053A2FC;
extern s32 lbl_80539BC4;
extern f32 lbl_80539BC8;
extern s32 lbl_80539BCC;
void fn_8004F5C0(void);
void fn_80029A10(void) {
    fn_8004F5C0();
}

void fn_8004F5D8(void);
void fn_80029A30(void) {
    fn_8004F5D8();
}

void fn_80029A50(s32 outputRate) {
    lbl_8053A300 = outputRate;
    if (outputRate == 0) {
        lbl_80539BCC = 7;
        lbl_80539BC8 = 32000.0f;
    } else {
        lbl_80539BCC = 10;
        lbl_80539BC8 = 48000.0f;
    }
    lbl_80539BC8 *= 1.0008897f;
}

void fn_8002A1E4(s32 arg0, s32 arg1) {
    lbl_8053A2FC = arg0;
    lbl_80539BC4 = arg1;
}

f32 fn_8002A1F0(void) {
    return lbl_80539BC8;
}

s32 fn_8002A1F8(void) {
    return lbl_80539BCC;
}

s32 fn_8002A200(void) {
    return lbl_80539BCC * 0xA0;
}

s32 fn_8002A20C(void) {
    return lbl_80539BCC * 0x50;
}

#pragma push
#pragma dont_inline on
void fn_8002A218(s16* buffer, u32 count, JASMixCallback callback) {
    s16* src;
    s16* dst = buffer;
    u32 i;

    fn_80028DA8(5, lbl_8045CB0C);
    src = callback(count);
    if (src != NULL) {
        fn_80028E14(5);
        for (i = count; i != 0; i--) {
            dst[0] = fn_80027E9C(dst[0] + src[0]);
            dst[1] = fn_80027E9C(dst[1] + src[0]);
            dst += 2;
            src++;
        }
    }
}
#pragma pop
