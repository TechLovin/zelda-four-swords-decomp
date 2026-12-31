// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#define BANK_TABLE_SIZE 256

typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

/* JSystem's JASGenericMemPool */
typedef struct JASGenericMemPool {
    /* 0x0 */ void* mFreeList;
    /* 0x4 */ s32 mFreeCount;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} JASGenericMemPool; /* size: 0x10 */

#pragma cplusplus on
struct JASBank;
struct JASDefaultBankTable;

extern "C" {
extern u8 lbl_80493660[]; /* JASBankList's vtable */
extern u8 lbl_80493654[]; /* JASBankTable's vtable */
extern u8 lbl_80493648[]; /* JASDefaultBankTable's vtable */

extern JASDefaultBankTable* lbl_8053A2A4; /* JASGlobalInstance<JASDefaultBankTable>::sInstance */

void* memset(void* dst, int val, u32 n);
void* __register_global_object(void* object, void* destructor, void* registration);
void fn_80028974(JASGenericMemPool* self);              /* JASGenericMemPool::JASGenericMemPool */
void* fn_80021D0C(JASGenericMemPool* self, s16 flag);   /* destructors */
void* fn_80021CB8(JASGenericMemPool* self, s16 flag);
void* fn_80021C64(JASGenericMemPool* self, s16 flag);
void* fn_80039704(void* self, s16 flag);
JASDefaultBankTable* fn_8003975C(JASDefaultBankTable* self, s16 flag);
}

struct JASBankList {
    JASBankList() { vtable = lbl_80493660; }

    /* 0x0 */ void* vtable;
}; /* size: 0x4 */

/* JASPtrTable<JASBank> */
struct JASBankPtrTable {
    JASBankPtrTable(JASBank** table, u32 size) {
        mTable = table;
        mSize = size;
        memset(mTable, 0, size * sizeof(JASBank*));
    }

    /* 0x0 */ JASBank** mTable;
    /* 0x4 */ u32 mSize;
}; /* size: 0x8 */

/* Sets JASBankTable's vtable before its members are constructed */
struct JASBankTableBase : public JASBankList {
    JASBankTableBase() { vtable = lbl_80493654; }
};

/* JASBankTable<256> */
struct JASBankTable : public JASBankTableBase {
    JASBankTable() : mBanks(mTable, BANK_TABLE_SIZE) {}

    /* 0x004 */ JASBankPtrTable mBanks;
    /* 0x00C */ JASBank* mTable[BANK_TABLE_SIZE];
}; /* size: 0x40C */

template <typename T>
struct JASGlobalInstance {
    JASGlobalInstance(bool setInstance) {
        if (setInstance) {
            lbl_8053A2A4 = static_cast<T*>(this);
        }
    }
};

struct JASDefaultBankTable : public JASBankTable, public JASGlobalInstance<JASDefaultBankTable> {
    JASDefaultBankTable() : JASGlobalInstance<JASDefaultBankTable>(true) { vtable = lbl_80493648; }
};

/* JSystem's JGadget::TLinkListNode */
struct TLinkListNode {
    TLinkListNode() : mNext(0), mPrev(0) {}

    /* 0x0 */ TLinkListNode* mNext;
    /* 0x4 */ TLinkListNode* mPrev;
}; /* size: 0x8 */

/* JSystem's JGadget::TNodeLinkList */
struct TNodeLinkList {
    TNodeLinkList() { Initialize_(); }

    void Initialize_() {
        mCount = 0;
        mEnd.mNext = &mEnd;
        mEnd.mPrev = &mEnd;
    }

    /* 0x0 */ u32 mCount;
    /* 0x4 */ TLinkListNode mEnd;
}; /* size: 0xC */

/* JSystem's JASTrack::TList */
struct TTrackList : public TNodeLinkList {
    TTrackList() : mCallbackRegistered(false) {}

    /* 0xC */ u8 mCallbackRegistered;
}; /* size: 0x10 */

extern "C" {
extern JASDefaultBankTable lbl_8052E330;
extern TTrackList lbl_8052E77C; /* JASTrack::sTrackList */
extern JASGenericMemPool lbl_804B21AC;
extern JASGenericMemPool lbl_804B21BC;
extern JASGenericMemPool lbl_804B21CC;
extern s8 lbl_8053A2AC;
extern s8 lbl_8053A2AD;
extern s8 lbl_8053A2AE;
}

static DestructorChain lbl_804B2940;
static DestructorChain lbl_804B294C;
static DestructorChain lbl_804B2958;
static DestructorChain lbl_804B2964;
static DestructorChain lbl_804B2970;
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80039578(void) {
    JASDefaultBankTable* bankTable = &lbl_8052E330;

    bankTable->__ct();
    __register_global_object(bankTable, (void*)fn_8003975C, &lbl_804B2940);
    lbl_8052E77C.__ct();
    __register_global_object(&lbl_8052E77C, (void*)fn_80039704, &lbl_804B294C);
    if (!lbl_8053A2AC) {
        fn_80028974(&lbl_804B21AC);
        __register_global_object(&lbl_804B21AC, (void*)fn_80021D0C, &lbl_804B2958);
        lbl_8053A2AC = 1;
    }
    if (!lbl_8053A2AD) {
        fn_80028974(&lbl_804B21BC);
        __register_global_object(&lbl_804B21BC, (void*)fn_80021CB8, &lbl_804B2964);
        lbl_8053A2AD = 1;
    }
    if (!lbl_8053A2AE) {
        fn_80028974(&lbl_804B21CC);
        __register_global_object(&lbl_804B21CC, (void*)fn_80021C64, &lbl_804B2970);
        lbl_8053A2AE = 1;
    }
}
#pragma cplusplus reset
__declspec(section ".ctors") extern void (*const fn_80039578_reference)(void) = fn_80039578;
