/* Functions from 0x8003D488 to 0x8003ED08, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;

/* A set of 256 bits, stored in words */
typedef struct BitSet256 {
    /* 0x00 */ u32 mWords[8];
} BitSet256; // size 0x20

extern u32 lbl_80539BE8;

extern void* fn_8002898C(GlobalObject* object, s16 flag);
extern void dtor_80084580(void* ptr);
void* fn_8003D488(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void* fn_8003D4DC(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void* fn_8003D530(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

void* fn_8003D584(GlobalObject* object, s16 flag) {
    if (object != NULL) {
        fn_8002898C(object, 0);
        if (flag > 0) {
            dtor_80084580(object);
        }
    }
    return object;
}

#pragma cplusplus on
typedef struct JKRHeap JKRHeap;
typedef struct JAUSoundTable JAUSoundTable;
typedef struct JAUSoundNameTable JAUSoundNameTable;

extern "C" {
extern JAUSoundNameTable* lbl_8053A284; /* JASGlobalInstance<JAUSoundNameTable>::sInstance */
extern JAUSoundTable* lbl_8053A288;     /* JASGlobalInstance<JAUSoundTable>::sInstance */

void* fn_80084370(u32 size);                                 /* operator new */
JKRHeap* fn_8008382C(JKRHeap* self);                         /* JKRHeap::becomeCurrentHeap */
void fn_8003C30C(JAUSoundTable* self, const void* data);     /* JAUSoundTable::init */
void fn_8003C5CC(JAUSoundNameTable* self, const void* data); /* JAUSoundNameTable::init */
}

struct JAUSoundTable {
    /* 0x0 */ const void* mHeader;
    /* 0x4 */ const void* mRoot;

    ~JAUSoundTable() {
        if (lbl_8053A288 == this) {
            lbl_8053A288 = 0;
        }
    }
}; // size 0x8

struct JAUSoundNameTable {
    /* 0x0 */ const void* mHeader;
    /* 0x4 */ const void* mRoot;

    ~JAUSoundNameTable() {
        if (lbl_8053A284 == this) {
            lbl_8053A284 = 0;
        }
    }
}; // size 0x8

struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ struct JSUPtrList* mList;
    /* 0x8 */ JSUPtrLink* mPrev;
    /* 0xC */ JSUPtrLink* mNext;
}; // size 0x10

struct JSUPtrList {
    /* 0x0 */ JSUPtrLink* mHead;
    /* 0x4 */ JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
}; // size 0xC

struct JAISoundIDInfo {
    /* 0x0 */ u8 mSectionID;
    /* 0x1 */ u8 mGroupID;
    /* 0x2 */ u16 mWaveID;
}; // size 0x4

struct JAISoundID {
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    union {
        /* 0x0 */ u32 mId;
        /* 0x0 */ JAISoundIDInfo mInfo;
    };
}; // size 0x4

struct JAISeqData;
struct JAISeqDataUser;

struct JAUDynamicSeqDataMgr {
    /* 0x00 */ JSUPtrList mFreeBlocks;
    /* 0x0C */ JSUPtrList mLoadingBlocks;
    /* 0x18 */ JSUPtrList mLoadedBlocks;
    /* 0x24 */ void* unk_0x24;
}; // size 0x28

struct JAUStreamPathTable;

extern "C" {
extern void* lbl_80491870[]; /* JAIStreamDataMgr's vtable */
extern void* lbl_804954C8[]; /* JAUStreamPathMgr's vtable */
extern void* lbl_80495594[]; /* JAUStreamFileTable's vtable */

void* fn_80084478(u32 size);                                     /* operator new[] */
void fn_8003C794(JAUStreamPathTable* self);                      /* constructor */
void fn_8003C7A0(JAUStreamPathTable* self, const void* data);    /* init */
s32 fn_8003C7EC(const JAUStreamPathTable* self);                 /* getNumFiles */
const char* fn_8003C7F8(const JAUStreamPathTable* self, int index); /* getFilePath */
s32 fn_8004810C(const char* path);                               /* DVDConvertPathToEntrynum */
}

/* The paths of the stream files, in a "bsft" resource */
struct JAUStreamPathTable {
    JAUStreamPathTable() { fn_8003C794(this); }
    bool isValid() const { return mData != 0; }

    /* 0x0 */ const void* mData;
}; // size 0x4

struct JAIStreamDataMgr {
    JAIStreamDataMgr() { vtbl = lbl_80491870; }

    /* 0x0 */ void* vtbl;
}; // size 0x4

/* Looks the files up by path */
struct JAUStreamPathMgr : public JAIStreamDataMgr {
    JAUStreamPathMgr() { vtbl = lbl_804954C8; }
    bool isValid() const { return mTable.isValid(); }

    /* 0x4 */ JAUStreamPathTable mTable;
}; // size 0x8

/* The stream manager's table of file entry numbers */
struct JAUStreamFileTable : public JAIStreamDataMgr {
    JAUStreamFileTable(const void* data) {
        vtbl = lbl_80495594;
        JAUStreamPathTable table;
        fn_8003C7A0(&table, data);
        if (!table.isValid()) {
            mNumFiles = 0;
            mEntryNums = 0;
            return;
        }
        mNumFiles = fn_8003C7EC(&table);
        mEntryNums = (s32*)fn_80084478(mNumFiles * sizeof(s32));
        if (mEntryNums == 0) {
            mNumFiles = 0;
            return;
        }
        for (u32 i = 0; i < mNumFiles; i++) {
            mEntryNums[i] = fn_8004810C(fn_8003C7F8(&table, i));
        }
    }
    bool isValid() const { return mNumFiles != 0; }

    /* 0x4 */ u32 mNumFiles;
    /* 0x8 */ s32* mEntryNums;
}; // size 0xC

/* JAIStreamDataMgr, JAUStreamFileTable and JAUStreamPathMgr with virtual functions */
class StreamDataMgrBase {
public:
    virtual ~StreamDataMgrBase();
    virtual s32 getStreamFileEntry(u32 id);
};

class StreamFileTable : public StreamDataMgrBase {
public:
    StreamFileTable(const void* data) {
        JAUStreamPathTable table;
        fn_8003C7A0(&table, data);
        if (!table.isValid()) {
            mNumFiles = 0;
            mEntryNums = 0;
            return;
        }
        mNumFiles = fn_8003C7EC(&table);
        mEntryNums = (s32*)fn_80084478(mNumFiles * sizeof(s32));
        if (mEntryNums == 0) {
            mNumFiles = 0;
            return;
        }
        for (u32 i = 0; i < mNumFiles; i++) {
            mEntryNums[i] = fn_8004810C(fn_8003C7F8(&table, i));
        }
    }
    bool isValid() const { return mNumFiles != 0; }
    virtual ~StreamFileTable();
    virtual s32 getStreamFileEntry(u32 id);

    /* 0x4 */ u32 mNumFiles;
    /* 0x8 */ s32* mEntryNums;
};

class StreamPathMgr : public StreamDataMgrBase {
public:
    StreamPathMgr() {}
    bool isValid() const { return mTable.isValid(); }
    virtual ~StreamPathMgr();
    virtual s32 getStreamFileEntry(u32 id);

    /* 0x4 */ JAUStreamPathTable mTable;
};

/* JAIStreamDataMgr::JAIStreamDataMgr */
static inline JAIStreamDataMgr* JAIStreamDataMgr_ct(JAIStreamDataMgr* self) {
    self->vtbl = lbl_80491870;
    return self;
}

/* JAUStreamPathMgr::JAUStreamPathMgr */
static inline JAUStreamPathMgr* JAUStreamPathMgr_ct(JAUStreamPathMgr* self) {
    self = (JAUStreamPathMgr*)JAIStreamDataMgr_ct(self);
    fn_8003C794(&self->mTable);
    self->vtbl = lbl_804954C8;
    return self;
}

/* The body of JAUStreamFileTable's constructor, after its base class's */
static inline JAUStreamFileTable* JAUStreamFileTable_init(JAUStreamFileTable* self, const void* data) {
    self->vtbl = lbl_80495594;
    JAUStreamPathTable table;
    fn_8003C7A0(&table, data);
    if (!table.isValid()) {
        self->mNumFiles = 0;
        self->mEntryNums = 0;
        return self;
    }
    self->mNumFiles = fn_8003C7EC(&table);
    self->mEntryNums = (s32*)fn_80084478(self->mNumFiles * sizeof(s32));
    if (self->mEntryNums == 0) {
        self->mNumFiles = 0;
        return self;
    }
    for (u32 i = 0; i < self->mNumFiles; i++) {
        self->mEntryNums[i] = fn_8004810C(fn_8003C7F8(&table, i));
    }
    return self;
}

/* JAUStreamFileTable::JAUStreamFileTable */
static inline JAUStreamFileTable* JAUStreamFileTable_ct(JAUStreamFileTable* self, const void* data) {
    return JAUStreamFileTable_init((JAUStreamFileTable*)JAIStreamDataMgr_ct(self), data);
}

struct JASBank;
struct JASHeap;
struct JASWaveArc;

/* Only declares the virtual functions, to call them. */
class JASWaveBank {
public:
    /* 0x08 */ virtual ~JASWaveBank();
    /* 0x0C */ virtual void* getWaveHandle(u32 index) const;
    /* 0x10 */ virtual JASWaveArc* getWaveArc(u32 index);
    /* 0x14 */ virtual u32 getArcCount() const;
};

typedef struct FILE {
    u8 unk_0x00[0x50];
} FILE; // size 0x50

extern "C" {
extern FILE __files[];
extern const char lbl_8045D3F4[]; /* "index out of range of bitset::test" */
extern const char lbl_8045D418[]; /* "index out of range of bitset::set" */
extern u8 lbl_80493660[];         /* JASBankList's vtable */
extern u8 lbl_80495588[];         /* JAUBankTable's vtable */
extern u8 lbl_80495574[];         /* JAUBankTableLink's vtable */

void* memset(void* dst, int val, u32 n);
s32 fn_8006B5F4(FILE* file, const char* format, ...);      /* fprintf */
void fn_80067C9C(void);                                    /* abort */
void* fn_80084478(u32 size);                               /* operator new[] */
void* fn_80086E2C(void* self, void* object);               /* JSUPtrLink::JSUPtrLink */
void fn_8003B288(JSUPtrList* self, JSUPtrLink* link);      /* JAUBankTableDictionary::appendBankTable */
JASWaveBank* fn_8002DCD0(const void* data, JKRHeap* heap); /* JASWSParser::createWaveBank */
bool fn_80031158(JASWaveArc* self, JASHeap* heap);         /* JASWaveArc::load */
void fn_8003EC5C(BitSet256* self, u32 index, u8 value);
u8 fn_8003ECBC(const BitSet256* self, u32 index);
}

inline void* operator new(u32 size) { return fn_80084370(size); }
inline void* operator new[](u32 size) { return fn_80084478(size); }

/* std::bitset<255>::test */
static inline bool testBit(const BitSet256* self, u32 index) {
    if (index >= 255) {
        fn_8006B5F4(&__files[2], lbl_8045D3F4);
        fn_80067C9C();
    }
    return fn_8003ECBC(self, index);
}

/* std::bitset<255>::set */
static inline void setBit(BitSet256* self, u32 index, bool value) {
    if (index >= 255) {
        fn_8006B5F4(&__files[2], lbl_8045D418);
        fn_80067C9C();
    }
    fn_8003EC5C(self, index, value);
}

/* JASPtrTable<JASWaveBank> */
struct JASWaveBankTable {
    JASWaveBank* get(u32 index) {
        if (index >= mSize) {
            return 0;
        }
        return mTable[index];
    }

    /* 0x0 */ JASWaveBank** mTable;
    /* 0x4 */ u32 mSize;
}; // size 0x8

/* JASPtrTable<JASBank> */
struct JASBankPtrTable {
    JASBankPtrTable(JASBank** table, u32 size) {
        mTable = table;
        mSize = size;
        memset(mTable, 0, size * sizeof(JASBank*));
    }

    /* 0x0 */ JASBank** mTable;
    /* 0x4 */ u32 mSize;
}; // size 0x8

struct JASBankList {
    JASBankList() { vtbl = lbl_80493660; }

    /* 0x0 */ void* vtbl;
}; // size 0x4

extern "C" {
extern u8 lbl_80491994[]; /* JASBank's vtable */
extern u8 lbl_80493670[]; /* JASVoiceBank's vtable */
}

struct JASBank {
    JASBank() {
        vtbl = lbl_80491994;
        mWaveBank = 0;
    }

    /* 0x0 */ void* vtbl;
    /* 0x4 */ JASWaveBank* mWaveBank;
}; // size 0x8

struct JASVoiceBank : public JASBank {
    JASVoiceBank() { vtbl = lbl_80493670; }
}; // size 0x8

struct JASBNKHeader {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ u32 mBankNo;
};

struct JASDefaultBankTable : public JASBankList {
    /* 0x4 */ JASBankPtrTable mBanks;
};

extern "C" {
extern JASDefaultBankTable* lbl_8053A2A4; /* JASGlobalInstance<JASDefaultBankTable>::sInstance */

JASBank* fn_8002F274(const JASBNKHeader* header, JKRHeap* heap); /* JASBNKParser::createBank */
}

/* Sets JAUBankTable's vtable before its members are constructed */
struct JAUBankTableBase : public JASBankList {
    JAUBankTableBase() { vtbl = lbl_80495588; }
}; // size 0x4

struct JAUBankTable : public JAUBankTableBase {
    JAUBankTable(u32 id, JASBank** banks, u32 count) : mBanks(banks, count) { mId = id; }

    /* 0x4 */ JASBankPtrTable mBanks;
    /* 0xC */ u32 mId;
}; // size 0x10

struct JAUBankTableListLink : public JSUPtrLink {
    JAUBankTableListLink(JAUBankTable* table) { fn_80086E2C(this, table); }
}; // size 0x10

struct JAUBankTableLink : public JAUBankTableListLink, public JAUBankTable {
    JAUBankTableLink(u32 id, JASBank** banks, u32 count) : JAUBankTableListLink(this), JAUBankTable(id, banks, count) {
        linkVtbl = lbl_80495574;
        vtbl = lbl_80495574 + 8;
    }

    /* 0x20 */ void* linkVtbl;
}; // size 0x24

struct JAUSectionHeapBase {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0xD0]; /* rest of JAUSection */
}; // size 0xD4

/* JAISeqDataMgr, and the empty JASGlobalInstance<JAUSectionHeap> at the same address */
struct JAUSectionHeapInstance {
    /* 0x0D4 */ void* seqDataMgrVtable;
}; // size 0x4

struct JAUSectionHeapMembers {
    /* 0x0D8 */ JKRHeap* mHeap;
    /* 0x0DC */ u32 unk_0x0DC;
    /* 0x0E0 */ JSUPtrList mSectionList; /* of JAUSection */
}; // size 0x14

/* JAUSectionHeap::TSectionHeapData, with its offsets in JAUSectionHeap */
struct JAUSectionHeapData {
    /* 0x0EC */ JASWaveBankTable mWaveBanks;
    /* 0x0F4 */ JASWaveBank* mWaveBankTable[255];
    /* 0x4F0 */ JAISeqDataUser* mSeqDataUser;
    /* 0x4F4 */ JAUDynamicSeqDataMgr mSeqDataMgr;
    /* 0x51C */ struct JAUSeqDataMgr_SeqCollection* mSeqCollection;
    /* 0x520 */ JAIStreamDataMgr* mStreamDataMgr;
    /* 0x524 */ JAUSoundTable* mSoundTable;
    /* 0x528 */ JAUSoundNameTable* mSoundNameTable;
}; // size 0x440

struct JAUSectionHeap : public JAUSectionHeapBase,
                        public JAUSectionHeapInstance,
                        public JAUSectionHeapMembers,
                        public JAUSectionHeapData {}; // size 0x52C

struct JAUSectionBase {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x14]; /* rest of JKRDisposer */
    /* 0x18 */ JSUPtrLink mLink;
    /* 0x28 */ u32 mSectionID;
    /* 0x2C */ bool mIsBuilding;
    /* 0x30 */ JAUSectionHeap* mSectionHeap;
    /* 0x34 */ JAUBankTableLink* mBuildingBankTable;
}; // size 0x38

/* JAUSection::TSectionData, with its offsets in JAUSection */
struct JAUSectionData {
    /* 0x38 */ JAUDynamicSeqDataMgr mSeqDataMgr;
    /* 0x60 */ JSUPtrList unk_0x60;
    /* 0x6C */ BitSet256 mRegisteredWaveBanks;
    /* 0x8C */ BitSet256 mRegisteredBanks;
    /* 0xAC */ JSUPtrList mBankTables; /* JAUBankTableDictionary */
    /* 0xB8 */ struct JAUSeqDataMgr_SeqCollection* mSeqCollection;
    /* 0xBC */ const void* mBst;
    /* 0xC0 */ const void* mBstn;
    /* 0xC4 */ JSUPtrList unk_0xC4;
}; // size 0x98

struct JAUSection : public JAUSectionBase, public JAUSectionData {
    /* 0xD0 */ s32 mFreeSize;
}; // size 0xD4

extern "C" {
extern void* lbl_804955A4[]; /* JAUSection's vtable */

void* fn_8007E75C(void* self, s16 flag);             /* JKRDisposer::~JKRDisposer */
JSUPtrLink* fn_80086E44(JSUPtrLink* self, s16 flag); /* JSUPtrLink::~JSUPtrLink */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 flag); /* JSUPtrList::~JSUPtrList */
}

/* JSUList<T>::~JSUList */
static inline void JSUList_dt(JSUPtrList* self) {
    if (self != NULL) {
        fn_80086EDC(self, 0);
    }
}

/* Destructor of the classes that only hold a JSUList (JAUBankTableDictionary, JAUDynamicSeqDataBlocks) */
static inline void JSUListHolder_dt(JSUPtrList* self) {
    if (self != NULL) {
        JSUList_dt(self);
    }
}

/* JAUDynamicSeqDataMgr::~JAUDynamicSeqDataMgr */
static inline void JAUDynamicSeqDataMgr_dt(JAUDynamicSeqDataMgr* self) {
    if (self != NULL) {
        JSUListHolder_dt(&self->mLoadedBlocks);
        JSUListHolder_dt(&self->mLoadingBlocks);
        JSUListHolder_dt(&self->mFreeBlocks);
    }
}

/* JAUSection::TSectionData::~TSectionData */
static inline void JAUSectionData_dt(JAUSectionData* self) {
    if (self != NULL) {
        JSUList_dt(&self->unk_0xC4);
        JSUListHolder_dt(&self->mBankTables);
        JSUList_dt(&self->unk_0x60);
        JAUDynamicSeqDataMgr_dt(&self->mSeqDataMgr);
    }
}

/* JAUSection::~JAUSection, as a base class */
static inline void JAUSection_dt(JAUSection* self) {
    if (self != NULL) {
        self->vtable = lbl_804955A4;
        JAUSectionData_dt(&static_cast<JAUSectionData&>(*self));
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        fn_8007E75C(self, 0);
    }
}

extern "C" {
extern u8 lbl_80495540[];            /* JAUSectionHeap's vtables */
extern JAUSectionHeap* lbl_8053A280; /* JASGlobalInstance<JAUSectionHeap>::sInstance */

void* fn_80024B98(void* self, s16 flag); /* JAISeqDataMgr::~JAISeqDataMgr */
}

/* JASGlobalInstance<JAUSectionHeap>::~JASGlobalInstance */
static inline void JAUSectionHeapInstance_dt(JAUSectionHeapInstance* self) {
    if (self != NULL) {
        if (lbl_8053A280 == static_cast<JAUSectionHeap*>(self)) {
            lbl_8053A280 = 0;
        }
    }
}

/* JAUSectionHeap::TSectionHeapData::~TSectionHeapData */
static inline void JAUSectionHeapData_dt(JAUSectionHeapData* self) {
    if (self != NULL) {
        JAUDynamicSeqDataMgr_dt(&self->mSeqDataMgr);
    }
}

/* JASGlobalInstance<JAUSectionHeap>::~JASGlobalInstance, self is the base at 0xD4 */
static inline void JAUSectionHeapInstance_dt(void** self) {
    if (self != NULL) {
        JAUSectionHeap* sectionHeap = self != NULL ? (JAUSectionHeap*)((u8*)self - 0xD4) : 0;
        if (lbl_8053A280 == sectionHeap) {
            lbl_8053A280 = 0;
        }
    }
}

/* JAUSectionHeap::TSectionHeapData::~TSectionHeapData */
static inline void JAUSectionHeapData_dt(JAUSectionHeap* self) {
    if (&self->mWaveBanks != NULL) {
        JAUDynamicSeqDataMgr_dt(&self->mSeqDataMgr);
    }
}

extern "C" {
extern JKRHeap* lbl_8053A2C0; /* JASDram */

s32 fn_80083A3C(JKRHeap* heap);                                  /* JKRHeap::getFreeSize */
JKRHeap* fn_80084BAC(u32 size, JKRHeap* parent, bool errorFlag); /* JKRSolidHeap::create */
void fn_8003BA9C(JAUDynamicSeqDataMgr* self, void* arg1);
s32 fn_8003BAA4(JAUDynamicSeqDataMgr* self, JAISoundID id, JAISeqDataUser* user, JAISeqData* seqData, bool releaseIdle);
/* JAUSectionHeap::JAUSectionHeap */
JAUSectionHeap* fn_8003E4F8(JAUSectionHeap* self, JKRHeap* heap, bool setInstance, s32 freeSize);

extern const char lbl_8045D3D0[]; /* "index out of range of bitset::reset" */
extern u8 lbl_80491790[];         /* JAISeqDataMgr's vtable */

void* fn_8007E6F4(void* self);                                 /* JKRDisposer::JKRDisposer */
void fn_80086F44(JSUPtrList* self);                            /* JSUPtrList::initiate */
JAUDynamicSeqDataMgr* fn_8003BA54(JAUDynamicSeqDataMgr* self); /* JAUDynamicSeqDataMgr::JAUDynamicSeqDataMgr */
void fn_8003EC9C(BitSet256* self, u32 index);
BitSet256* fn_8003ECE4(BitSet256* self);
}

/* std::bitset<255>::reset */
static inline void resetBit(BitSet256* self, u32 index) {
    if (index >= 255) {
        fn_8006B5F4(&__files[2], lbl_8045D3D0);
        fn_80067C9C();
    }
    fn_8003EC9C(self, index);
}

static inline void resetAllBits(BitSet256* self) {
    for (u32 i = 0; i < 255; i++) {
        resetBit(self, i);
    }
}

/* JAUSection::TSectionData::TSectionData */
static inline void JAUSectionData_ct(JAUSectionData* self) {
    fn_8003BA54(&self->mSeqDataMgr);
    fn_80086F44(&self->unk_0x60);
    fn_8003ECE4(&self->mRegisteredWaveBanks);
    fn_8003ECE4(&self->mRegisteredBanks);
    fn_80086F44(&self->mBankTables);
    fn_80086F44(&self->unk_0xC4);
    resetAllBits(&self->mRegisteredWaveBanks);
    resetAllBits(&self->mRegisteredBanks);
    self->mBst = 0;
    self->mBstn = 0;
    self->mSeqCollection = 0;
}

/* JAUSection::JAUSection */
static inline JAUSection* JAUSection_ct(JAUSection* self, JAUSectionHeap* sectionHeap, u32 sectionID, s32 freeSize) {
    fn_8007E6F4(self);
    fn_80086E2C(&self->mLink, self);
    self->vtable = lbl_804955A4;
    self->mSectionID = sectionID;
    self->mSectionHeap = sectionHeap;
    JAUSectionData_ct(&static_cast<JAUSectionData&>(*self));
    self->mBuildingBankTable = 0;
    self->mIsBuilding = true;
    self->mFreeSize = freeSize;
    if ((JAUSectionHeap*)self != self->mSectionHeap) {
        fn_8003BA9C(&self->mSeqDataMgr, self->mSectionHeap->mSeqDataMgr.unk_0x24);
    }
    return self;
}

/* JASGlobalInstance<JAUSectionHeap>::JASGlobalInstance */
static inline void JAUSectionHeapInstance_ct(JAUSectionHeapInstance* self, bool setInstance) {
    if (setInstance) {
        lbl_8053A280 = static_cast<JAUSectionHeap*>(self);
    }
}

/* JASPtrTable<JASWaveBank>::JASPtrTable */
static inline void JASWaveBankTable_ct(JASWaveBankTable* self, JASWaveBank** table, u32 size) {
    self->mTable = table;
    self->mSize = size;
    memset(self->mTable, 0, size * sizeof(JASWaveBank*));
}

/* JAUSectionHeap::TSectionHeapData::TSectionHeapData */
static inline void JAUSectionHeapData_ct(JAUSectionHeapData* self) {
    JASWaveBankTable_ct(&self->mWaveBanks, self->mWaveBankTable, 255);
    fn_8003BA54(&self->mSeqDataMgr);
    self->mSeqCollection = 0;
    self->mStreamDataMgr = 0;
    self->mSoundTable = 0;
    self->mSoundNameTable = 0;
}

/* A section as the link it derives from */
static inline JSUPtrLink* JAUSection_getLink(JAUSection* self) {
    JSUPtrLink* link = (JSUPtrLink*)self;
    if (self != NULL) {
        link = &self->mLink;
    }
    return link;
}

/* Makes a heap current for the enclosing scope */
struct TPushCurrentHeap {
    TPushCurrentHeap(JKRHeap* heap) { mPrevious = fn_8008382C(heap); }
    ~TPushCurrentHeap() { fn_8008382C(mPrevious); }

    /* 0x0 */ JKRHeap* mPrevious;
};

/* JAUSection::newCopy */
extern "C" void* fn_8003DD3C(JAUSection* self, const void* data, u32 size, s32 alignment);

/* JKRDvdRipper::EAllocDirection */
enum EAllocDirection {
    ALLOC_DIRECTION_FORWARD = 1,
    ALLOC_DIRECTION_BACKWARD = 2
};

class JAISoundInfo {
public:
    /* 0x08 */ virtual s32 getSoundType(JAISoundID id) = 0;
    /* 0x0C */ virtual s32 getCategory(JAISoundID id) = 0;
};

struct JAUSeqCollection {
    /* 0x0 */ u16 mNumGroups;
    /* 0x4 */ const u32* mGroupOffsets;
    /* 0x8 */ const void* mData;
    /* 0xC */ u32 mSize;
}; // size 0x10

struct JAUSeqDataMgr_SeqCollection {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JAUSeqCollection mCollection;
    /* 0x14 */ JAISeqDataUser* mUser;
}; // size 0x18

extern "C" {
extern JAISoundInfo* lbl_8053A28C; /* JASGlobalInstance<JAISoundInfo>::sInstance */

void* memcpy(void* dst, const void* src, u32 n);
u32 fn_80029050(void* archive, s32 resourceId);
void fn_8003B85C(JAUSeqCollection* self, const void* data); /* JAUSeqCollection::init */
JAUSeqDataMgr_SeqCollection* fn_8003B8AC(JAUSeqDataMgr_SeqCollection* self);
bool fn_8003BC98(JAUDynamicSeqDataMgr* self, JAISoundID id, bool releaseIdle, JAISeqDataUser* user);
/* JKRDvdRipper::loadToMainRAM */
void* fn_80080774(const char* path, u8* dst, s32 expandSwitch, u32 dstLength, JKRHeap* heap, s32 allocDirection,
                  u32 offset, s32* compression, u32* returnSize);
}

struct JAISeqDataRegion {
    void set(void* addr, u32 size) {
        mAddr = addr;
        mSize = size;
    }

    /* 0x0 */ void* mAddr;
    /* 0x4 */ u32 mSize;
}; // size 0x8

struct JAUSeqDataBlock {
    /* 0x00 */ JSUPtrLink mLink;
    /* 0x10 */ JAISoundID mSoundID; /* 0xFFFFFFFF: none */
    /* 0x14 */ JAISeqDataRegion mRegion;
    /* 0x1C */ s32 mLoadStatus;
}; // size 0x20

extern "C" {
BOOL OSDisableInterrupts(void);
s32 OSRestoreInterrupts(s32 level);
void* fn_800844C4(u32 size, s32 alignment);                             /* operator new[] */
u8 fn_80086F58(JSUPtrList* self, JSUPtrLink* link);                     /* JSUPtrList::append */
JAUSeqDataBlock* fn_8003BA20(JAUSeqDataBlock* self);                    /* JAUSeqDataBlock::JAUSeqDataBlock */
u8 fn_8003BC0C(JAUDynamicSeqDataMgr* self, JAUSeqDataBlock* block);     /* JAUDynamicSeqDataBlocks::appendDynamicSeqDataBlock */
}

/* JSULink<JAUSeqDataBlock> */
struct JAUSeqDataBlockLink : public JSUPtrLink {
    JAUSeqDataBlockLink(JAUSeqDataBlock* block) { fn_80086E2C(this, block); }
}; // size 0x10

struct JASCriticalSection {
    JASCriticalSection() { mInterruptState = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mInterruptState); }

    /* 0x0 */ s32 mInterruptState;
}; // size 0x4

/* JAUSection::newStaticSeqDataBlock_ */
extern "C" void* fn_8003DA30(JAUSection* self, JAISoundID id, u32 size);

extern "C" void fn_8003D5D8(JAUSection* self) {
    if (self->mBst != NULL) {
        if (self->mSectionHeap->mSoundTable != NULL) {
            self->mSectionHeap->mSoundTable->~JAUSoundTable();
        }
        self->mSectionHeap->mSoundTable = 0;
    }
    if (self->mBstn != NULL) {
        if (self->mSectionHeap->mSoundNameTable != NULL) {
            self->mSectionHeap->mSoundNameTable->~JAUSoundNameTable();
        }
        self->mSectionHeap->mSoundNameTable = 0;
    }
}

/* JAUSection::newSoundTable */
extern "C" JAUSoundTable* fn_8003D65C(JAUSection* self, const void* bst, u32 size, bool setInstance) {
    {
        TPushCurrentHeap push(self->mSectionHeap->mHeap);
        JAUSoundTable* table;
        const void* data = bst;
        if (size != 0) {
            data = fn_8003DD3C(self, bst, size, 4);
        }
        table = (JAUSoundTable*)fn_80084370(sizeof(JAUSoundTable));
        if (table != NULL) {
            if (setInstance) {
                lbl_8053A288 = table;
            }
            table->mHeader = 0;
            table->mRoot = 0;
        }
        fn_8003C30C(table, data);
        self->mSectionHeap->mSoundTable = table;
        self->mBst = data;
    }
    return self->mSectionHeap->mSoundTable;
}

/* JAUSection::newSoundNameTable */
extern "C" JAUSoundNameTable* fn_8003D728(JAUSection* self, const void* bstn, u32 size, bool setInstance) {
    {
        TPushCurrentHeap push(self->mSectionHeap->mHeap);
        JAUSoundNameTable* table;
        const void* data = bstn;
        if (size != 0) {
            data = fn_8003DD3C(self, bstn, size, 4);
        }
        table = (JAUSoundNameTable*)fn_80084370(sizeof(JAUSoundNameTable));
        if (table != NULL) {
            if (setInstance) {
                lbl_8053A284 = table;
            }
            table->mHeader = 0;
            table->mRoot = 0;
        }
        fn_8003C5CC(table, data);
        self->mSectionHeap->mSoundNameTable = table;
        self->mBstn = data;
    }
    return self->mSectionHeap->mSoundNameTable;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JAIStreamDataMgr* fn_8003D7F4(JAUSection* self, const void* bsft, bool convertPaths) {
    {
        TPushCurrentHeap push(self->mSectionHeap->mHeap);
        JAIStreamDataMgr* dataMgr = 0;
        if (convertPaths) {
            JAUStreamFileTable* fileTable = (JAUStreamFileTable*)fn_80084370(sizeof(JAUStreamFileTable));
            if (fileTable != NULL) {
                fileTable = JAUStreamFileTable_ct(fileTable, bsft);
            }
            if (fileTable->isValid()) {
                dataMgr = fileTable;
            }
        } else {
            JAUStreamPathMgr* pathMgr = (JAUStreamPathMgr*)fn_80084370(sizeof(JAUStreamPathMgr));
            if (pathMgr != NULL) {
                JAUStreamPathMgr_ct(pathMgr);
            }
            fn_8003C7A0(&pathMgr->mTable, bsft);
            if (pathMgr->isValid()) {
                dataMgr = pathMgr;
            }
        }
        self->mSectionHeap->mStreamDataMgr = dataMgr;
    }
    return self->mSectionHeap->mStreamDataMgr;
}
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" JAUSeqDataMgr_SeqCollection* fn_8003D990(JAUSection* self, const void* bsc, u32 size) {
    if (size != 0) {
        bsc = fn_8003DD3C(self, bsc, size, 4);
    }
    {
        TPushCurrentHeap push(self->mSectionHeap->mHeap);
        JAUSeqDataMgr_SeqCollection* collection =
            (JAUSeqDataMgr_SeqCollection*)fn_80084370(sizeof(JAUSeqDataMgr_SeqCollection));
        if (collection != NULL) {
            collection = fn_8003B8AC(collection);
        }
        fn_8003B85C(&collection->mCollection, bsc);
        self->mSectionHeap->mSeqCollection = collection;
        self->mSeqCollection = collection;
    }
    return self->mSectionHeap->mSeqCollection;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" void* fn_8003DA30(JAUSection* self, JAISoundID id, u32 size) {
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    JSUPtrLink* link;
    JAUSeqDataBlock* block = (JAUSeqDataBlock*)fn_80084370(sizeof(JAUSeqDataBlock));
    if (block != NULL) {
        block = fn_8003BA20(block);
    }
    if (block == NULL) {
        return 0;
    }
    link = (JSUPtrLink*)fn_80084370(sizeof(JSUPtrLink));
    if (link != NULL) {
        fn_80086E2C(link, block);
    }
    if (link == NULL) {
        return 0;
    }
    void* data = fn_800844C4(size, 0x20);
    if (data == NULL) {
        return 0;
    }
    block->mRegion.mAddr = data;
    block->mSoundID = id;
    block->mRegion.mSize = size;
    {
        JASCriticalSection criticalSection;
        if (fn_8003BC0C(&self->mSeqDataMgr, block)) {
            fn_80086F58(&self->unk_0x60, link);
            return data;
        }
    }
    return 0;
}
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" BOOL fn_8003DB58(JAUSection* self, JAISoundID id, const void* data, u32 size) {
    JAISoundID soundID = id;
    void* block = fn_8003DA30(self, soundID, size);
    if (block != NULL) {
        memcpy(block, data, size);
        return TRUE;
    }
    return FALSE;
}
#pragma cplusplus reset
extern "C" BOOL fn_8003DBC0(JAUSection* self, JAISoundID id) {
    void* archive = self->mSeqDataMgr.unk_0x24;
    JAISoundInfo* soundInfo = lbl_8053A28C;
    if (soundInfo == NULL) {
        return FALSE;
    }
    s32 resourceId = soundInfo->getCategory(id);
    u32 size = fn_80029050(archive, resourceId);
    if (fn_8003DA30(self, JAISoundID(0xFFFFFFFF), size) != NULL) {
        fn_8003BC98(&self->mSeqDataMgr, id, true, self->mSectionHeap->mSeqDataUser);
        return TRUE;
    }
    return FALSE;
}

#pragma cplusplus on
extern "C" void* fn_8003DC90(JAUSection* self, const char* path, bool fromTail, s32 expandSwitch) {
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    JKRHeap* heap = self->mSectionHeap->mHeap;
    void* data = fn_80080774(path, 0, expandSwitch, 0, heap,
                             fromTail ? ALLOC_DIRECTION_BACKWARD : ALLOC_DIRECTION_FORWARD, 0, 0, 0);
    return data;
}
#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment); /* operator new[] */
extern "C" void* memcpy(void* dst, const void* src, u32 n);
extern "C" void* fn_8003DD3C(JAUSection* self, const void* data, u32 size, s32 alignment) {
    void* copy = fn_80084514(size, self->mSectionHeap->mHeap, alignment);
    if (copy != NULL) {
        memcpy(copy, data, size);
    }
    return copy;
}

extern "C" JASWaveBank* fn_8003DDA4(JAUSection* self, u32 bankNo, const void* data) {
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    JASWaveBank* waveBank = fn_8002DCD0(data, self->mSectionHeap->mHeap);
    if (waveBank != NULL) {
        self->mSectionHeap->mWaveBanks.mTable[bankNo] = waveBank;
        setBit(&self->mRegisteredWaveBanks, bankNo, true);
        return waveBank;
    }
    return 0;
}

extern "C" bool fn_8003DE70(JAUSection* self, u32 bankNo, u32 arcMask) {
    if (testBit(&self->mRegisteredWaveBanks, bankNo)) {
        JASWaveBank* waveBank = self->mSectionHeap->mWaveBanks.get(bankNo);
        if (waveBank != NULL) {
            for (u32 i = 0; i < waveBank->getArcCount(); i++) {
                if (arcMask & (1 << i)) {
                    fn_80031158(waveBank->getWaveArc(i), 0);
                }
            }
            return true;
        }
    }
    return false;
}

extern "C" bool fn_8003DF84(JAUSection* self, u32 bankNo) {
    if (testBit(&self->mRegisteredWaveBanks, bankNo)) {
        JASWaveBank* waveBank = self->mSectionHeap->mWaveBanks.get(bankNo);
        if (waveBank != NULL) {
            for (u32 i = 0; i < waveBank->getArcCount(); i++) {
                fn_80031158(waveBank->getWaveArc(i), 0);
            }
            return true;
        }
    }
    return false;
}

extern "C" JASBank* fn_8003E074(JAUSection* self, const JASBNKHeader* data, u32 waveBankNo) {
    JASWaveBank* waveBank = self->mSectionHeap->mWaveBanks.get(waveBankNo);
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    u32 bankNo = data->mBankNo;
    JASBank* bank = fn_8002F274(data, self->mSectionHeap->mHeap);
    if (bank != NULL) {
        if (self->mBuildingBankTable != NULL) {
            self->mBuildingBankTable->mBanks.mTable[bankNo] = bank;
        } else {
            lbl_8053A2A4->mBanks.mTable[bankNo] = bank;
            setBit(&self->mRegisteredBanks, bankNo, true);
        }
        bank->mWaveBank = waveBank;
        return bank;
    }
    return 0;
}

extern "C" JASBank* fn_8003E188(JAUSection* self, u32 bankNo, u32 waveBankNo) {
    JASWaveBank* waveBank = self->mSectionHeap->mWaveBanks.get(waveBankNo);
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    JASBank* voiceBank = new JASVoiceBank();
    if (voiceBank != NULL) {
        if (self->mBuildingBankTable != NULL) {
            self->mBuildingBankTable->mBanks.mTable[bankNo] = voiceBank;
        } else {
            lbl_8053A2A4->mBanks.mTable[bankNo] = voiceBank;
            setBit(&self->mRegisteredBanks, bankNo, true);
        }
        voiceBank->mWaveBank = waveBank;
        return voiceBank;
    }
    return 0;
}

#pragma use_lmw_stmw on
extern "C" bool fn_8003E2BC(JAUSection* self, u32 id, u32 count) {
    JAUBankTableLink* bankTable = 0;
    {
        TPushCurrentHeap push(self->mSectionHeap->mHeap);
        JASBank** banks = new JASBank*[count];
        if (banks != NULL) {
            bankTable = new JAUBankTableLink(id, banks, count);
            if (bankTable != NULL) {
                self->mBuildingBankTable = bankTable;
            }
        }
    }
    return bankTable != NULL;
}
#pragma use_lmw_stmw reset
extern "C" JAUBankTable* fn_8003E3A4(JAUSection* self) {
    JAUBankTable* bankTable = 0;
    if (self->mBuildingBankTable != NULL) {
        fn_8003B288(&self->mBankTables, self->mBuildingBankTable);
        self->mBuildingBankTable = 0;
        bankTable = self->mBuildingBankTable;
    }
    return bankTable;
}

extern "C" void fn_8003E3FC(JAUSectionHeap* self, void* arg1) {
    fn_8003BA9C(&self->mSeqDataMgr, arg1);
    for (JSUPtrLink* link = self->mSectionList.mHead; link != 0; link = link->mNext) {
        fn_8003BA9C(&((JAUSection*)link->mObject)->mSeqDataMgr, arg1);
    }
}

extern "C" JAUSectionHeap* fn_8003E45C(bool setInstance) {
    s32 freeSize = fn_80083A3C(lbl_8053A2C0);
    JKRHeap* heap = fn_80084BAC(freeSize, lbl_8053A2C0, true);
    TPushCurrentHeap push(heap);
    freeSize = fn_80083A3C(heap);
    JAUSectionHeap* sectionHeap = (JAUSectionHeap*)fn_80084370(sizeof(JAUSectionHeap));
    if (sectionHeap != 0) {
        sectionHeap = fn_8003E4F8(sectionHeap, heap, setInstance, freeSize);
    }
    return sectionHeap;
}

#pragma use_lmw_stmw on
extern "C" JAUSectionHeap* fn_8003E4F8(JAUSectionHeap* self, JKRHeap* heap, bool setInstance, s32 freeSize) {
    JAUSection_ct((JAUSection*)self, self, 0, freeSize);
    JAUSectionHeapInstance_ct(self, setInstance);
    self->seqDataMgrVtable = lbl_80491790;
    self->vtable = lbl_80495540;
    self->seqDataMgrVtable = lbl_80495540 + 0x10;
    self->mHeap = heap;
    fn_80086F44(&self->mSectionList);
    JAUSectionHeapData_ct(&static_cast<JAUSectionHeapData&>(*self));
    self->mSeqDataUser = 0;
    self->unk_0x0DC = 0;
    fn_80086F58(&self->mSectionList, JAUSection_getLink((JAUSection*)self));
    return self;
}
#pragma use_lmw_stmw reset

extern "C" JAUSection* fn_8003E6F8(JAUSection* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804955A4;
        JAUSectionData_dt(&static_cast<JAUSectionData&>(*self));
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        fn_8007E75C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" {
extern void* lbl_80495594[]; /* JAUStreamFileTable's vtable */

void* fn_80026FD8(void* self, s16 flag);
void fn_8003EC9C(BitSet256* self, u32 index);
BitSet256* fn_8003ECE4(BitSet256* self);
}

extern "C" JAUSoundTable* fn_8003E804(JAUSectionHeap* self) {
    return self->mSoundTable;
}

extern "C" s32 fn_8003E80C(JAUSectionHeap* self, JAISeqDataUser* user) {
    self->mSeqDataUser = user;
    return 1;
}

#pragma cplusplus on
extern "C" bool fn_8003E818(JAUSection* self, u32 size) {
    TPushCurrentHeap push(self->mSectionHeap->mHeap);
    JAUSeqDataBlock* block = (JAUSeqDataBlock*)fn_80084370(sizeof(JAUSeqDataBlock));
    if (block != NULL) {
        block = fn_8003BA20(block);
    }
    if (block == NULL) {
        return false;
    }
    JAUSeqDataBlockLink* link = new JAUSeqDataBlockLink(block);
    if (link == NULL) {
        return false;
    }
    void* data = fn_800844C4(size, 0x20);
    if (data == NULL) {
        return false;
    }
    block->mRegion.set(data, size);
    block->mSoundID = 0xFFFFFFFF;
    {
        JASCriticalSection criticalSection;
        if (fn_8003BC0C(&self->mSectionHeap->mSeqDataMgr, block)) {
            return true;
        }
    }
    return false;
}
#pragma cplusplus reset

extern "C" s32 fn_8003E94C(JAUSectionHeap* self, JAISoundID id, JAISeqData* seqData) {
    for (JSUPtrLink* link = self->mSectionList.mHead; link != 0; link = link->mNext) {
        if (fn_8003BAA4(&((JAUSection*)link->mObject)->mSeqDataMgr, id, self->mSeqDataUser, seqData, false) == 2) {
            return 2;
        }
    }
    return fn_8003BAA4(&self->mSeqDataMgr, id, self->mSeqDataUser, seqData, true);
}

extern "C" s32 fn_8003E9FC(void) {
    return 0;
}

extern "C" JAUSectionHeap* fn_8003EA04(JAUSectionHeap* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80495540;
        self->seqDataMgrVtable = lbl_80495540 + 0x10;
        JAUSectionHeapData_dt(&static_cast<JAUSectionHeapData&>(*self));
        JSUList_dt(&self->mSectionList);
        fn_80024B98(&self->seqDataMgrVtable, 0);
        JAUSectionHeapInstance_dt(&static_cast<JAUSectionHeapInstance&>(*self));

        /* JAUSection::~JAUSection */
        if (self != NULL) {
            self->vtable = lbl_804955A4;
            JAUSectionData_dt(&static_cast<JAUSectionData&>(*(JAUSection*)self));
            if (&((JAUSection*)self)->mLink != NULL) {
                fn_80086E44(&((JAUSection*)self)->mLink, 0);
            }
            fn_8007E75C(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void* fn_8003EBD4(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495594;
        fn_80026FD8(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" s32 fn_8003EC34(JAUStreamFileTable* self, JAISoundID id) {
    u32 index = id.mInfo.mWaveID;
    if (index >= self->mNumFiles) {
        return -1;
    }
    return self->mEntryNums[index];
}

void fn_8003EC5C(BitSet256* self, u32 index, u8 value) {
    u32 word = index / 32;
    u32 mask = 1 << (index % 32);
    if (value) {
        self->mWords[word] |= mask;
    } else {
        self->mWords[word] &= ~mask;
    }
}

void fn_8003EC9C(BitSet256* self, u32 index) {
    self->mWords[index / 32] &= ~(1 << (index % 32));
}

u8 fn_8003ECBC(const BitSet256* self, u32 index) {
    return (self->mWords[index / 32] & (1 << (index % 32))) != 0;
}

BitSet256* fn_8003ECE4(BitSet256* self) {
    u32* word;
    for (word = self->mWords; word != self->mWords + 8; word++) {
        u32 value = lbl_80539BE8;
        *word = value;
    }
    return self;
}

