/* Functions from 0x8002E90C to 0x8003046C, found by decomp-toolkit. */
#include "common.h"
typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


#pragma use_lmw_stmw on

/* JSystem's JAudio code, written in C: wave banks and the BNK parser. */
typedef struct JKRHeap JKRHeap;

typedef struct OSMutex {
    /* 0x00 */ u8 unk_0x00[0x18];
} OSMutex; // size 0x18

void fn_80043568(OSMutex* mutex); /* OSLockMutex */
void fn_80043644(OSMutex* mutex); /* OSUnlockMutex */

typedef struct JASHeap {
    /* 0x00 */ u8 unk_0x00[0x38];
    /* 0x38 */ u8* mBase;
} JASHeap;

#pragma cplusplus on
typedef struct JASWaveInfo {
    JASWaveInfo& operator=(const JASWaveInfo& other) {
        unk_0x00 = other.unk_0x00;
        mBaseKey = other.mBaseKey;
        unk_0x04 = other.unk_0x04;
        mOffsetStart = other.mOffsetStart;
        unk_0x0C = other.unk_0x0C;
        unk_0x10 = other.unk_0x10;
        unk_0x14 = other.unk_0x14;
        unk_0x18 = other.unk_0x18;
        unk_0x1C = other.unk_0x1C;
        unk_0x20 = other.unk_0x20;
        unk_0x22 = other.unk_0x22;
        unk_0x24 = other.unk_0x24;
        return *this;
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
    /* 0x2C */ JASHeap* unk_0x2C;
    /* 0x30 */ u32 unk_0x30; /* wave ID */
    /* 0x34 */ struct JASWaveHandle* mNext;
    /* 0x38 */ struct JASWaveHandle* mPrev;
} JASWaveHandle; // size 0x3C

typedef struct UnkStruct_8002F248 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void** unk_0x24;
    /* 0x28 */ u32 unk_0x28;
} UnkStruct_8002F248;

struct JASBasicWaveBank;
struct JASWaveGroup;

typedef struct JASWaveGroupVtable {
    /* 0x00 */ void* unk_0x00[2];
    /* 0x08 */ void (*destroy)(struct JASWaveGroup* self, s16 shouldDelete);
} JASWaveGroupVtable;

typedef struct JASWaveGroup {
    /* 0x00 */ JASWaveGroupVtable* vtable;
    /* 0x04 */ u8 unk_0x04[0x70];
    /* 0x74 */ struct JASBasicWaveBank* mBank;
    /* 0x78 */ JASWaveHandle* unk_0x78; /* wave array */
    /* 0x7C */ u32 unk_0x7C;            /* wave count */
} JASWaveGroup; // size 0x80

u32 fn_8002F0DC(JASWaveGroup* self, s32 index); /* JASWaveGroup::getWaveID */

typedef struct JASBasicWaveBank {
    /* 0x00 */ void* vtable;
    /* 0x04 */ OSMutex mMutex;
    /* 0x1C */ JASWaveHandle** mWaveTable;
    /* 0x20 */ u32 mWaveTableSize;
    /* 0x24 */ JASWaveGroup** mGroupArray;
    /* 0x28 */ u32 mGroupCount;
} JASBasicWaveBank; // size 0x2C

typedef struct JASBNKHeader {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ s32 mVersion;
    /* 0x10 */ u8 unk_0x10[0x10];
    /* version 0's bank chunk; offsets are relative to the header */
    struct {
        /* 0x20 */ u32 unk_0x20;
        /* 0x24 */ u32 mInstOffsets[128];
    } mBank;
} JASBNKHeader;

extern u8 lbl_804919D0[];
extern u8 lbl_804919E4[];
extern s32 lbl_80539BD8[2];
extern JKRHeap* lbl_8053A2C0; /* JASDram */
extern u32 lbl_8053A348;      /* sUsedHeapSize */

void* fn_8002F34C(JASBNKHeader* header, JKRHeap* heap);
void* fn_8002FB90(JASBNKHeader* header, JKRHeap* heap);
s32 fn_80083A3C(JKRHeap* heap);

void* fn_80030FD0(void* self, s16 shouldDelete); /* JASWaveArc::~JASWaveArc */
void fn_80066F08(void* array, void* dtor);       /* __destroy_new_array */
JASWaveHandle* fn_8002ECA8(JASWaveHandle* self, s16 shouldDelete);

extern u8 lbl_804919F8[]; /* JASWaveGroup vtable */
extern u8 lbl_80491A10[]; /* JASBasicWaveBank vtable */
extern u8 lbl_80491A28[]; /* JASWaveBank vtable */

void fn_80027B18(void* ptr, u32 size);                      /* JASCalc::bzero */
void* fn_8008440C(u32 size, JKRHeap* heap, s32 alignment);  /* operator new */
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment);  /* operator new[] */
void dtor_80084580(void* ptr);                              /* operator delete */
void fn_800845A4(void* ptr);                                /* operator delete[] */

/* The original is C++: deleting a wave group needs a real class with a virtual destructor. */
#pragma cplusplus on
class JASWaveArc {
public:
    /* 0x08 */ virtual ~JASWaveArc();
};
#pragma cplusplus reset

JASWaveGroup* fn_8002EBDC(JASWaveGroup* self, JASBasicWaveBank* bank);

static inline JASWaveInfo* JASWaveInfo_ct(JASWaveInfo* self) {
    self->mBaseKey = 60;
    self->unk_0x24 = lbl_80539BD8;
    return self;
}

#pragma cplusplus on
extern "C" void fn_80043530(OSMutex* mutex); /* OSInitMutex */
extern "C" JASBasicWaveBank* fn_8002E90C(JASBasicWaveBank* self) {
    self->vtable = lbl_80491A28;
    self->vtable = lbl_80491A10;
    self->mWaveTable = 0;
    self->mWaveTableSize = 0;
    self->mGroupArray = 0;
    self->mGroupCount = 0;
    fn_80043530(&self->mMutex);
    return self;
}

extern "C" JASBasicWaveBank* fn_8002E96C(JASBasicWaveBank* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_80491A10;
        fn_800845A4(self->mWaveTable);
        for (u32 i = 0; i < self->mGroupCount; i++) {
            delete (JASWaveArc*)self->mGroupArray[i];
        }
        fn_800845A4(self->mGroupArray);
        if (self != 0) {
            self->vtable = lbl_80491A28;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset

JASWaveGroup* fn_8002EA3C(JASBasicWaveBank* self, u32 index) {
    if (index >= self->mGroupCount) {
        return NULL;
    }
    return self->mGroupArray[index];
}

#pragma cplusplus on
extern "C" void fn_8002EA60(JASBasicWaveBank* self, u32 count, JKRHeap* heap) {
    for (u32 i = 0; i < self->mGroupCount; i++) {
        delete (JASWaveArc*)self->mGroupArray[i];
    }
    fn_800845A4(self->mGroupArray);
    self->mGroupCount = count;
    self->mGroupArray = (JASWaveGroup**)fn_80084514(count * sizeof(JASWaveGroup*), heap, 0);
    for (u32 i = 0; i < self->mGroupCount; i++) {
        JASWaveGroup* group = (JASWaveGroup*)fn_8008440C(sizeof(JASWaveGroup), heap, 0);
        if (group != 0) {
            group = fn_8002EBDC(group, self);
        }
        self->mGroupArray[i] = group;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8002EB40(JASBasicWaveBank* self, s32 count, JKRHeap* heap) {
    fn_800845A4(self->mWaveTable);
    self->mWaveTable = (JASWaveHandle**)fn_80084514(count * sizeof(JASWaveHandle*), heap, 0);
    fn_80027B18(self->mWaveTable, count * 4);
    self->mWaveTableSize = count;
}

extern "C" void fn_80043530(OSMutex* mutex);              /* OSInitMutex */
extern "C" JASWaveGroup* fn_80030F58(JASWaveGroup* self); /* JASWaveArc::JASWaveArc */
extern "C" JASWaveHandle* fn_8002EBAC(JASBasicWaveBank* self, u32 index) {
    if (index >= self->mWaveTableSize) {
        return 0;
    }
    JASWaveHandle* handle = self->mWaveTable[index];
    if (handle == 0) {
        return 0;
    }
    return handle;
}

extern "C" JASWaveGroup* fn_8002EBDC(JASWaveGroup* self, JASBasicWaveBank* bank) {
    fn_80030F58(self);
    self->vtable = (JASWaveGroupVtable*)lbl_804919F8;
    self->mBank = bank;
    self->unk_0x78 = 0;
    self->unk_0x7C = 0;
    return self;
}

extern "C" JASWaveGroup* fn_8002EC34(JASWaveGroup* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = (JASWaveGroupVtable*)lbl_804919F8;
        fn_80066F08(self->unk_0x78, (void*)fn_8002ECA8);
        fn_80030FD0(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" JASWaveHandle* fn_8002ECA8(JASWaveHandle* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self != NULL) {
            self->vtable = lbl_804919D0;
            if (self != NULL) {
                self->vtable = lbl_804919E4;
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count); /* __construct_new_array */
extern "C" JASWaveHandle* fn_8002F1A4(JASWaveHandle* self);
extern "C" void fn_8002ED08(JASWaveGroup* self, u32 count, JKRHeap* heap) {
    fn_80066F08(self->unk_0x78, (void*)fn_8002ECA8);
    self->unk_0x7C = count;
    self->unk_0x78 = (JASWaveHandle*)fn_800671B0(fn_80084514(count * sizeof(JASWaveHandle) + 0x10, heap, 0),
                                                 (void*)fn_8002F1A4, (void*)fn_8002ECA8, sizeof(JASWaveHandle), count);
    for (u32 i = 0; i < count; i++) {
        self->unk_0x78[i].unk_0x2C = (JASHeap*)self->unk_0x04;
        self->unk_0x78[i].mWaveInfo.unk_0x24 = (s32*)&self->unk_0x04[0x44];
    }
}

extern "C" void fn_8002EEC4(JASWaveGroup* self, s32 index, u32 waveId, const JASWaveInfo* info) {
    self->unk_0x78[index].unk_0x30 = waveId;
    self->unk_0x78[index].mWaveInfo = *info;
    self->unk_0x78[index].mWaveInfo.unk_0x24 = (s32*)&self->unk_0x04[0x44];
}

#pragma cplusplus reset

#pragma cplusplus on
/* JSystem's scoped lock. */
class JASCriticalSection {
public:
    JASCriticalSection(OSMutex* mutex) {
        mMutex = mutex;
        fn_80043568(mMutex);
    }
    ~JASCriticalSection() { fn_80043644(mMutex); }

private:
    /* 0x00 */ OSMutex* mMutex;
};

/* JASBasicWaveBank::incWaveTable */
static inline void incWaveTable(JASBasicWaveBank* self, const JASWaveGroup* group) {
    JASCriticalSection lock(&self->mMutex);

    for (u32 i = 0; i < group->unk_0x7C; i++) {
        JASWaveHandle** table = &self->mWaveTable[fn_8002F0DC((JASWaveGroup*)group, i)];
        JASWaveHandle* handle = &group->unk_0x78[i];

        handle->mPrev = 0;
        handle->mNext = *table;
        if (*table != 0) {
            (*table)->mPrev = handle;
        }
        *table = handle;
    }
}

/* JASBasicWaveBank::decWaveTable */
static inline void decWaveTable(JASBasicWaveBank* self, const JASWaveGroup* group) {
    JASCriticalSection lock(&self->mMutex);

    for (u32 i = 0; i < group->unk_0x7C; i++) {
        JASWaveHandle** table = &self->mWaveTable[fn_8002F0DC((JASWaveGroup*)group, i)];
        JASWaveHandle* target = &group->unk_0x78[i];

        for (JASWaveHandle* handle = *table; handle != 0; handle = handle->mNext) {
            if (handle == target) {
                if (handle->mPrev == 0) {
                    *table = handle->mNext;
                } else {
                    handle->mPrev->mNext = handle->mNext;
                }
                if (handle->mNext != 0) {
                    handle->mNext->mPrev = handle->mPrev;
                }
                break;
            }
        }
    }
}

extern "C" void fn_8002EF54(JASWaveGroup* self) {
    incWaveTable(self->mBank, self);
}

extern "C" void fn_8002EFF4(JASWaveGroup* self) {
    decWaveTable(self->mBank, self);
}
#pragma cplusplus reset


u32 fn_8002F0DC(JASWaveGroup* self, s32 index) {
    return self->unk_0x78[index].unk_0x30;
}

void* fn_8002F0F0(JASWaveHandle* self) {
    u8* base = self->unk_0x2C->mBase;

    if (base == NULL) {
        return NULL;
    }
    return base + self->mWaveInfo.mOffsetStart;
}

void* fn_8002F114(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_80491A28;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_8002F15C(void* self, s16 flag) {
    if (self != NULL) {
        *(void**)self = lbl_804919E4;
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JASWaveHandle* fn_8002F1A4(JASWaveHandle* self) {
    self->vtable = lbl_804919E4;
    self->vtable = lbl_804919D0;
    JASWaveInfo_ct(&self->mWaveInfo);
    self->unk_0x2C = NULL;
    self->unk_0x30 = 0;
    self->mNext = NULL;
    self->mPrev = NULL;
    return self;
}

HandlerTable* fn_8002F1E4(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804919D0;
        if (self != NULL) {
            self->vtable = lbl_804919E4;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JASWaveInfo* fn_8002F240(JASWaveHandle* self) {
    return &self->mWaveInfo;
}

JASWaveGroup* fn_8002F248(JASBasicWaveBank* self, u32 index) {
    if (index >= self->mGroupCount) {
        return NULL;
    }
    return self->mGroupArray[index];
}

u32 fn_8002F26C(UnkStruct_8002F248* self) {
    return self->unk_0x28;
}

extern u8 lbl_804919F8[]; /* JASWaveGroup vtable */
void* fn_80030FD0(void* self, s16 shouldDelete); /* JASWaveArc::~JASWaveArc */
void fn_80066F08(void* array, void* dtor);       /* __destroy_new_array */
JASWaveHandle* fn_8002ECA8(JASWaveHandle* self, s16 shouldDelete);
void* fn_8002F294(JASBNKHeader* header, JKRHeap* heap);
void* fn_8002F274(JASBNKHeader* header, JKRHeap* heap) {
    return fn_8002F294(header, heap);
}

void* fn_8002F294(JASBNKHeader* header, JKRHeap* heap) {
    s32 freeSize;
    void* bank;

    if (heap == NULL) {
        heap = lbl_8053A2C0;
    }
    freeSize = fn_80083A3C(heap);
    bank = NULL;
    switch (header->mVersion) {
        case 0:
            bank = fn_8002FB90(header, heap);
            break;
        case 1:
            bank = fn_8002F34C(header, heap);
            break;
    }
    lbl_8053A348 += freeSize - fn_80083A3C(heap);
    return bank;
}

extern const f32 lbl_8053B188; /* 1.0f */
extern const f32 lbl_8053B18C; /* 0.0f */
extern const f32 lbl_8053B1A8; /* 0.5f */

#pragma cplusplus on
struct JASSoundParams {
    JASSoundParams() {
        mVolume = lbl_8053B188;
        mPitch = lbl_8053B188;
        unk_0x04 = lbl_8053B18C;
        mPan = lbl_8053B1A8;
        unk_0x10 = lbl_8053B18C;
    }

    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 unk_0x10;
}; // size 0x14

class JASInstParam : public JASSoundParams {
public:
    JASInstParam()
        : unk_0x14(0), mWaveId(0), mOscData(0), mOscCount(0), mIsPercussion(false), mDirectRelease(0) {}

    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u32 mWaveId;
    /* 0x1C */ const void** mOscData;
    /* 0x20 */ u32 mOscCount;
    /* 0x24 */ bool mIsPercussion;
    /* 0x26 */ u16 mDirectRelease;
}; // size 0x28

/* This only declares the virtual functions, to call them. */
class JASInst {
public:
    /* 0x08 */ virtual ~JASInst();
    /* 0x0C */ virtual bool getParam(int key, int velocity, JASInstParam* param) const;
};

extern "C" Handler* fn_8002E2F0(HandlerTable* self, s32 index); /* JASBasicBank::getInst */
extern "C" u8* fn_8003043C(u8* base, u32 offset);
extern "C" u8* fn_80030454(u8* base, u32 offset);

struct JASBNKInst;

/* Offsets in the file, relative to its header. */
struct JASBNKInstOffset {
    JASBNKInst* ptr(const void* base) const { return (JASBNKInst*)fn_80030454((u8*)base, mOffset); }

    /* 0x0 */ u32 mOffset;
};

struct JASBNKOscOffset {
    u8* ptr(const void* base) const { return fn_8003043C((u8*)base, mOffset); }

    /* 0x0 */ u32 mOffset;
};

/* The bank chunk of a version 0 BNK file. */
struct JASBNKBankChunk {
    JASBNKInst* getInst(const void* base, int index) const { return mInstOffsets[index].ptr(base); }

    /* 0x000 */ u32 unk_0x000;
    /* 0x004 */ JASBNKInstOffset mInstOffsets[128];
};

struct JASBNKInst {
    u8* getOsc(const void* base, int index) const { return mOscOffsets[index].ptr(base); }

    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ JASBNKOscOffset mOscOffsets[2];
};

/* Finds the oscillator data an instrument of the bank already built from the same part of the file. */
extern "C" const void* fn_8003026C(HandlerTable* bank, JASBNKHeader* header, const u8* osc) {
    for (s32 i = 0; i < 128; i++) {
        u8* instData = (u8*)((JASBNKBankChunk*)&header->mBank)->getInst(header, i);
        if (instData != 0) {
            for (s32 j = 0; j < 2; j++) {
                if (((JASBNKInst*)instData)->getOsc(header, j) == osc) {
                    JASInst* inst = (JASInst*)fn_8002E2F0(bank, i);
                    if (inst != 0) {
                        JASInstParam param;
                        inst->getParam(60, 127, &param);
                        if (j < param.mOscCount) {
                            return param.mOscData[j];
                        }
                    }
                }
            }
        }
    }
    return 0;
}
#pragma cplusplus reset

s16* fn_80030380(s16* table) {
    s16 mode;

    do {
        mode = table[0];
        table += 3;
    } while (mode <= 10);
    return table;
}

u8* fn_80030394(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800303AC(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800303C4(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800303DC(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_800303F4(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8003040C(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_80030424(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8003043C(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_80030454(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

