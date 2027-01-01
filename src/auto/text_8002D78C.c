/* Functions from 0x8002D78C to 0x8002E3D0, found by decomp-toolkit. */
#include "common.h"

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;

typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable; /* size = 0x3C8 */

typedef struct UnkStruct_8002E200 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u32 unk_0x08;
} UnkStruct_8002E200;

typedef struct UnkStruct_8002DCD0 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; /* offset of an UnkStruct_8002E200 */
} UnkStruct_8002DCD0;

/* JAudio2's JASSoundParams */
typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; /* size = 0x14 */

/* JAudio2's JASOscillator::Point */
typedef struct JASOscillatorPoint {
    /* 0x0 */ s16 mMode;
    /* 0x2 */ s16 mTime;
    /* 0x4 */ s16 mValue;
} JASOscillatorPoint; /* size = 0x6 */

/* JAudio2's JASOscillator::Data */
typedef struct JASOscillatorData {
    /* 0x00 */ s32 mTarget;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ const JASOscillatorPoint* mTable;
    /* 0x0C */ const JASOscillatorPoint* mReleaseTable;
    /* 0x10 */ f32 mScale;
    /* 0x14 */ f32 unk_0x14;
} JASOscillatorData; /* size = 0x18 */

/* JAudio2's JASOscillator */
typedef struct JASOscillator {
    /* 0x00 */ const JASOscillatorData* mData;
    /* 0x04 */ f32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ f32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u16 unk_0x14;
    /* 0x16 */ u16 mDirectRelease;
    /* 0x18 */ u8 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
} JASOscillator; /* size = 0x20 */

extern const f32* lbl_80491970[4]; /* curve tables, indexed by JASOscillator's unk_0x18 */
extern u8 lbl_80491980[];
extern u8 lbl_80491994[];

extern const f32 lbl_8053B150; /* 0.0f */
extern const f32 lbl_8053B154; /* 1.0f */
extern const f32 lbl_8053B158; /* 32768.0f */
extern const f32 lbl_8053B168; /* 16.0f */
extern const f32 lbl_8053B178; /* 0.5f */

u32 fn_80067334(f64 value); /* __cvt_fp2unsigned */
void dtor_80084580(void* ptr); /* operator delete */
void fn_8002D9D4(JASOscillator* self);
void fn_8002DBB4(JASOscillator* self, f32 time);

void fn_80027B18(void* ptr, u32 size);
typedef struct JKRHeap JKRHeap;

/* JAudio2's JASSimpleWaveBank: a JASWaveBank and a JASWaveArc */
typedef struct JASSimpleWaveBank {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 mWaveArc[0x74];
    /* 0x78 */ void* mWaveTable;
    /* 0x7C */ u32 mWaveTableSize;
} JASSimpleWaveBank; /* size = 0x80 */

extern const u32 lbl_80539BD8[2]; /* JASWaveInfo::one (name inferred) */
extern JKRHeap* lbl_8053A2C0;     /* JASDram */
extern s32 lbl_8053A340;          /* JASWSParser::sUsedHeapSize */

u8* fn_8002E170(u8* base, u32 offset);
u8* fn_8002E188(u8* base, u32 offset);
u8* fn_8002E1A0(u8* base, u32 offset);
u8* fn_8002E1B8(u8* base, u32 offset);
u8* fn_8002E1D0(u8* base, u32 offset);
u8* fn_8002E1E8(u8* base, u32 offset);
u8* fn_8002E200(u8* base, u32 offset);
Handler* fn_8002E2F0(HandlerTable* self, s32 index);
JASSimpleWaveBank* fn_80030BD0(JASSimpleWaveBank* self);            /* JASSimpleWaveBank::JASSimpleWaveBank */
void fn_80030D1C(JASSimpleWaveBank* self, u32 size, JKRHeap* heap); /* JASSimpleWaveBank::setWaveTableSize */
void fn_80031358(void* waveArc, const char* fileName);              /* JASWaveArc::setFileName */
s32 fn_80083A3C(JKRHeap* heap);                                     /* JKRHeap::getFreeSize */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);          /* operator new */

/* JAudio2's JASWSParser file layout */
#pragma cplusplus on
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
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
    /* 0x24 */ const u32* unk_0x24;
}; /* size = 0x28 */

/* JASSimpleWaveBank::setWaveInfo */
extern "C" void fn_80030DCC(JASSimpleWaveBank* self, s32 index, const JASWaveInfo* info);

struct TCtrlWave {
    /* 0x0 */ u32 unk_0x0; /* low half: wave id */
};

struct TWave {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 mFormat;
    /* 0x02 */ u8 mBaseKey;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ s32 mOffsetStart;
    /* 0x0C */ s32 unk_0x0C;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s16 unk_0x20;
    /* 0x22 */ s16 unk_0x22;
};

/* JASWSParser::TOffset<TCtrlWave> */
class TCtrlWaveOffset {
public:
    const TCtrlWave* ptr(const void* base) const { return (const TCtrlWave*)fn_8002E170((u8*)base, mOffset); }

private:
    /* 0x0 */ u32 mOffset;
};

/* JASWSParser::TOffset<TWave> */
class TWaveOffset {
public:
    const TWave* ptr(const void* base) const { return (const TWave*)fn_8002E188((u8*)base, mOffset); }

private:
    /* 0x0 */ u32 mOffset;
};

struct TWaveArchive {
    /* 0x00 */ char mFileName[0x74];
    /* 0x74 */ TWaveOffset mWaveOffsets[1]; /* variable length */
};

/* JASWSParser::TOffset<TWaveArchive> */
class TWaveArchiveOffset {
public:
    const TWaveArchive* ptr(const void* base) const { return (const TWaveArchive*)fn_8002E1A0((u8*)base, mOffset); }

private:
    /* 0x0 */ u32 mOffset;
};

struct TWaveArchiveBank {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ TWaveArchiveOffset mArchiveOffsets[1]; /* variable length */
};

/* JASWSParser::TOffset<TWaveArchiveBank> */
class TWaveArchiveBankOffset {
public:
    const TWaveArchiveBank* ptr(const void* base) const {
        return (const TWaveArchiveBank*)fn_8002E1B8((u8*)base, mOffset);
    }

private:
    /* 0x0 */ u32 mOffset;
};

struct TCtrl {
    /* 0x0 */ u8 unk_0x0[0x4];
    /* 0x4 */ u32 mWaveCount;
    /* 0x8 */ TCtrlWaveOffset mCtrlWaveOffsets[1]; /* variable length */
};

/* JASWSParser::TOffset<TCtrl> */
class TCtrlOffset {
public:
    const TCtrl* ptr(const void* base) const { return (const TCtrl*)fn_8002E1D0((u8*)base, mOffset); }

private:
    /* 0x0 */ u32 mOffset;
};

struct TCtrlScene {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ TCtrlOffset mCtrlOffset;
};

/* JASWSParser::TOffset<TCtrlScene> */
class TCtrlSceneOffset {
public:
    const TCtrlScene* ptr(const void* base) const { return (const TCtrlScene*)fn_8002E1E8((u8*)base, mOffset); }

private:
    /* 0x0 */ u32 mOffset;
};

struct TCtrlGroup {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ u32 mGroupCount;
    /* 0xC */ TCtrlSceneOffset mCtrlSceneOffsets[1]; /* variable length */
};

/* JASWSParser::TOffset<TCtrlGroup> */
class TCtrlGroupOffset {
public:
    const TCtrlGroup* ptr(const void* base) const {
        return (const TCtrlGroup*)fn_8002E200((u8*)base, mOffset);
    }

private:
    /* 0x0 */ u32 mOffset;
};

struct THeader {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ TWaveArchiveBankOffset mArchiveBankOffset;
    /* 0x14 */ TCtrlGroupOffset mCtrlGroupOffset;
};

/* new (heap, 0) JASSimpleWaveBank() */
static inline JASSimpleWaveBank* newSimpleWaveBank(JKRHeap* heap) {
    JASSimpleWaveBank* waveBank = (JASSimpleWaveBank*)fn_8008440C(sizeof(JASSimpleWaveBank), heap, 0);

    if (waveBank != NULL) {
        waveBank = fn_80030BD0(waveBank);
    }
    return waveBank;
}
#pragma cplusplus reset

void fn_8002D78C(JASOscillator* self) {
    self->mData = NULL;
    self->unk_0x14 = 0;
    self->mDirectRelease = 0;
    self->unk_0x18 = 0;
    self->unk_0x1C = 0;
    self->unk_0xC = lbl_8053B150;
    self->unk_0x10 = lbl_8053B150;
    self->unk_0x8 = lbl_8053B150;
    self->unk_0x4 = lbl_8053B150;
}

void fn_8002D7BC(JASOscillator* self, const JASOscillatorData* data) {
    self->mData = data;
    self->unk_0x4 = lbl_8053B150;
    self->unk_0x8 = lbl_8053B150;
    self->unk_0xC = lbl_8053B150;
    self->unk_0x14 = 0;
    self->mDirectRelease = 0;
    if (data == NULL) {
        self->unk_0x1C = 0;
        return;
    }
    if (self->mData->mTable == NULL) {
        self->unk_0x1C = 2;
        self->unk_0x8 = lbl_8053B154;
        return;
    }
    self->unk_0x10 = self->mData->mTable[0].mValue / lbl_8053B158;
    self->unk_0x18 = self->mData->mTable[0].mMode;
    self->unk_0x1C = 1;
}

void fn_8002D860(JASOscillator* self, f32 time) {
    switch (self->unk_0x1C) {
        case 1:
        default:
            self->unk_0x4 += time * self->mData->unk_0x04;
            fn_8002D9D4(self);
            break;
        case 0:
        case 2:
            break;
    }
}

f32 fn_8002D8BC(JASOscillator* self) {
    return self->unk_0x8 * self->mData->mScale + self->mData->unk_0x14;
}

void fn_8002D8D4(JASOscillator* self) {
    if (self->mData->mReleaseTable == NULL && self->mDirectRelease == 0) {
        self->mDirectRelease = 0x10;
    }
    if (self->mDirectRelease != 0) {
        self->unk_0x4 = lbl_8053B150;
        self->unk_0xC = self->unk_0x8;
        self->unk_0x10 = lbl_8053B150;
        self->unk_0x14 = 0;
        self->unk_0x18 = (self->mDirectRelease >> 14) & 3;
        self->unk_0x1C = 4;
        fn_8002D9D4(self);
    } else {
        if (self->mData->mTable != self->mData->mReleaseTable) {
            self->unk_0x4 = lbl_8053B150;
            self->unk_0xC = self->unk_0x8;
            self->unk_0x10 = self->mData->mReleaseTable[0].mValue / lbl_8053B158;
            self->unk_0x14 = 0;
            self->unk_0x18 = self->mData->mReleaseTable[0].mMode;
        }
        self->unk_0x1C = 3;
        fn_8002D9D4(self);
    }
}

void fn_8002D9D4(JASOscillator* self) {
    const JASOscillatorPoint* table;
    const JASOscillatorPoint* point;

    if (self->unk_0x1C == 4) {
        s32 time = self->mDirectRelease & 0x3FFF;

        if (self->unk_0x4 < time) {
            fn_8002DBB4(self, time);
            return;
        }
        self->unk_0x8 = self->unk_0x10;
        self->unk_0x1C = 0;
        return;
    }
    if (self->unk_0x1C == 2) {
        return;
    }
    if (self->unk_0x1C == 1) {
        table = self->mData->mTable;
    } else {
        table = self->mData->mReleaseTable;
    }
    if (table == NULL) {
        self->unk_0x1C = 2;
        return;
    }
    while (self->unk_0x4 >= table[self->unk_0x14].mTime) {
        self->unk_0x4 -= table[self->unk_0x14].mTime;
        self->unk_0x8 = self->unk_0x10;
        self->unk_0x14++;
        self->unk_0xC = self->unk_0x8;
        point = &table[self->unk_0x14];
        switch (point->mMode) {
            case 15:
                self->unk_0x1C = 0;
                return;
            case 14:
                self->unk_0x1C = 2;
                return;
            case 13:
                self->unk_0x14 = point->mValue;
                break;
            default:
                self->unk_0x18 = point->mMode;
                self->unk_0x10 = point->mValue / lbl_8053B158;
                break;
        }
    }
    fn_8002DBB4(self, table[self->unk_0x14].mTime);
}

void fn_8002DBB4(JASOscillator* self, f32 time) {
    const f32* table = lbl_80491970[self->unk_0x18];
    f32 pos = lbl_8053B168 * (self->unk_0x4 / time);
    u32 index = fn_80067334(pos);
    f32 frac = pos - index;
    f32 invFrac = lbl_8053B154 - frac;
    f32 rate = invFrac * table[index] + frac * table[index + 1];

    self->unk_0x8 = self->unk_0xC * rate + self->unk_0x10 * (lbl_8053B154 - rate);
}

void fn_8002DC74(JASSoundParams* __restrict self, const JASSoundParams* __restrict a, const JASSoundParams* __restrict b) {
    self->mVolume = a->mVolume * b->mVolume;
    self->mPitch = a->mPitch * b->mPitch;
    self->mFxMix = a->mFxMix + b->mFxMix;
    self->mPan = a->mPan + b->mPan - lbl_8053B178;
    self->mDolby = a->mDolby + b->mDolby;
}

typedef struct JASWaveGroup JASWaveGroup;

/* JAudio2's JASBasicWaveBank; its fields are in text_8002E90C.c */
typedef struct JASBasicWaveBank {
    /* 0x00 */ u8 unk_0x00[0x2C];
} JASBasicWaveBank; /* size = 0x2C */

JASBasicWaveBank* fn_8002E90C(JASBasicWaveBank* self);              /* JASBasicWaveBank::JASBasicWaveBank */
JASWaveGroup* fn_8002EA3C(JASBasicWaveBank* self, u32 index);       /* JASBasicWaveBank::getWaveGroup */
void fn_8002EA60(JASBasicWaveBank* self, u32 count, JKRHeap* heap); /* JASBasicWaveBank::setGroupCount */
void fn_8002EB40(JASBasicWaveBank* self, s32 count, JKRHeap* heap); /* JASBasicWaveBank::setWaveTableSize */
void fn_8002ED08(JASWaveGroup* self, u32 count, JKRHeap* heap);     /* JASWaveGroup::setWaveCount */

/* what new does with the block it allocated */
static inline JASBasicWaveBank* constructBasicWaveBank(JASBasicWaveBank* self) {
    return self != NULL ? fn_8002E90C(self) : self;
}

/* new (heap, 0) JASBasicWaveBank() */
static inline JASBasicWaveBank* newBasicWaveBank(JKRHeap* heap) {
    JASBasicWaveBank* waveBank = (JASBasicWaveBank*)fn_8008440C(sizeof(JASBasicWaveBank), heap, 0);

    if (waveBank != NULL) {
        waveBank = fn_8002E90C(waveBank);
    }
    return waveBank;
}

#pragma cplusplus on
/* JASWaveGroup::setWaveInfo */
extern "C" void fn_8002EEC4(JASWaveGroup* self, s32 index, u32 waveId, const JASWaveInfo* info);
#pragma cplusplus reset

void* fn_8002DD34(const void* stream, JKRHeap* heap); /* JASWSParser::createBasicWaveBank */
void* fn_8002DF5C(const void* stream, JKRHeap* heap); /* JASWSParser::createSimpleWaveBank */

#pragma cplusplus on
extern "C" void* fn_8002DCD0(const void* stream, JKRHeap* heap) {
    return ((const THeader*)stream)->mCtrlGroupOffset.ptr(stream)->mGroupCount == 1 ? fn_8002DF5C(stream, heap)
                                                                                      : fn_8002DD34(stream, heap);
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void* fn_8002DD34(const void* stream, JKRHeap* heap) {
    if (heap == NULL) {
        heap = lbl_8053A2C0;
    }
    s32 freeSize = fn_80083A3C(heap);
    const THeader* header = (const THeader*)stream;
    void* block = fn_8008440C(sizeof(JASBasicWaveBank), heap, 0);
    if (block != NULL) {
        block = fn_8002E90C((JASBasicWaveBank*)block);
    }
    JASBasicWaveBank* waveBank = (JASBasicWaveBank*)block;
    if (waveBank == NULL) {
        return NULL;
    }

    const TCtrlGroup* ctrlGroup = header->mCtrlGroupOffset.ptr(header);
    fn_8002EA60(waveBank, ctrlGroup->mGroupCount, heap);
    u32 maxWaveId = 0;
    for (u32 i = 0; i < ctrlGroup->mGroupCount; i++) {
        const TCtrl* ctrl = ctrlGroup->mCtrlSceneOffsets[i].ptr(header)->mCtrlOffset.ptr(header);
        JASWaveGroup* waveGroup = fn_8002EA3C(waveBank, i);
        const TWaveArchive* archive = header->mArchiveBankOffset.ptr(header)->mArchiveOffsets[i].ptr(header);
        fn_8002ED08(waveGroup, ctrl->mWaveCount, heap);
        for (u32 j = 0; j < ctrl->mWaveCount; j++) {
            const TWave* wave = archive->mWaveOffsets[j].ptr(header);
            JASWaveInfo waveInfo;
            waveInfo.mFormat = wave->mFormat;
            waveInfo.mBaseKey = wave->mBaseKey;
            waveInfo.unk_0x04 = wave->unk_0x04;
            waveInfo.mOffsetStart = wave->mOffsetStart;
            waveInfo.unk_0x0C = wave->unk_0x0C;
            waveInfo.unk_0x10 = wave->unk_0x10;
            waveInfo.unk_0x14 = wave->unk_0x14;
            waveInfo.unk_0x18 = wave->unk_0x18;
            waveInfo.unk_0x1C = wave->unk_0x1C;
            waveInfo.unk_0x20 = wave->unk_0x20;
            waveInfo.unk_0x22 = wave->unk_0x22;
            u32 waveId = (u16)ctrl->mCtrlWaveOffsets[j].ptr(header)->unk_0x0;
            fn_8002EEC4(waveGroup, j, waveId, &waveInfo);
            if (maxWaveId < waveId) {
                maxWaveId = waveId;
            }
        }
        fn_80031358(waveGroup, archive->mFileName);
    }
    fn_8002EB40(waveBank, maxWaveId + 1, heap);
    lbl_8053A340 += freeSize - fn_80083A3C(heap);
    return waveBank;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void* fn_8002DF5C(const void* stream, JKRHeap* heap) {
    if (heap == NULL) {
        heap = lbl_8053A2C0;
    }
    s32 freeSize = fn_80083A3C(heap);
    const THeader* header = (const THeader*)stream;
    const TCtrlGroup* ctrlGroup = header->mCtrlGroupOffset.ptr(header);
    if (ctrlGroup->mGroupCount != 1) {
        return NULL;
    }

    JASSimpleWaveBank* waveBank = newSimpleWaveBank(heap);
    if (waveBank == NULL) {
        return NULL;
    }

    u32 maxWaveId = 0;
    const TCtrl* ctrl = ctrlGroup->mCtrlSceneOffsets[0].ptr(header)->mCtrlOffset.ptr(header);
    const TWaveArchive* archive = header->mArchiveBankOffset.ptr(header)->mArchiveOffsets[0].ptr(header);
    for (u32 i = 0; i < ctrl->mWaveCount; i++) {
        u32 waveId = (u16)ctrl->mCtrlWaveOffsets[i].ptr(header)->unk_0x0;
        if (maxWaveId < waveId) {
            maxWaveId = waveId;
        }
    }
    fn_80030D1C(waveBank, maxWaveId + 1, heap);

    for (u32 i = 0; i < ctrl->mWaveCount; i++) {
        const TWave* wave = archive->mWaveOffsets[i].ptr(header);
        JASWaveInfo waveInfo;
        waveInfo.mFormat = wave->mFormat;
        waveInfo.mBaseKey = wave->mBaseKey;
        waveInfo.unk_0x04 = wave->unk_0x04;
        waveInfo.mOffsetStart = wave->mOffsetStart;
        waveInfo.unk_0x0C = wave->unk_0x0C;
        waveInfo.unk_0x10 = wave->unk_0x10;
        waveInfo.unk_0x14 = wave->unk_0x14;
        waveInfo.unk_0x18 = wave->unk_0x18;
        waveInfo.unk_0x1C = wave->unk_0x1C;
        waveInfo.unk_0x20 = wave->unk_0x20;
        waveInfo.unk_0x22 = wave->unk_0x22;
        u32 waveId = (u16)ctrl->mCtrlWaveOffsets[i].ptr(header)->unk_0x0;
        fn_80030DCC(waveBank, waveId, &waveInfo);
    }
    fn_80031358(waveBank->mWaveArc, archive->mFileName);
    lbl_8053A340 += freeSize - fn_80083A3C(heap);
    return waveBank;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

#pragma cplusplus reset
u8* fn_8002E170(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E188(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1A0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1B8(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1D0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1E8(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E200(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

HandlerTable* fn_8002E218(HandlerTable* self) {
    self->vtable = lbl_80491994;
    self->unk_0x04 = 0;
    self->vtable = lbl_80491980;
    fn_80027B18(self->handlers, sizeof(self->handlers));
    return self;
}

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class IHandler {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual s32 unk_0x0C(s32 arg1, s32 arg2, s32 arg3);
};

extern "C" s32 fn_8002E270(HandlerTable* self, s32 index, s32 arg2, s32 arg3, s32 arg4) {
    IHandler* handler = (IHandler*)fn_8002E2F0(self, index);

    if (handler == 0) {
        return 0;
    }
    return handler->unk_0x0C(arg2, arg3, arg4);
}
#pragma cplusplus reset

void fn_8002E2E0(HandlerTable* self, s32 index, Handler* handler) {
    self->handlers[index] = handler;
}

Handler* fn_8002E2F0(HandlerTable* self, s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= 240) {
        return NULL;
    }
    return self->handlers[index];
}

HandlerTable* fn_8002E320(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491994;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void dtor_80084580(void* ptr);

HandlerTable* fn_8002E368(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491980;
        if (self != NULL) {
            self->vtable = lbl_80491994;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8002E3C4(void) {
    return 'BSIC';
}

