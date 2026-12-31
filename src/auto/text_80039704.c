/* Functions from 0x80039704 to 0x80039B24, found by decomp-toolkit. */
#include "common.h"
typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;
typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable;


#define TRACK_PORT_MAX 16

typedef struct PointerTable {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ void** mEntries;
    /* 0x8 */ u32 mCount;
} PointerTable;

/* JSystem's JASTrackPort */
typedef struct JASTrackPort {
    /* 0x00 */ u16 unk_0x00;
    /* 0x02 */ u16 unk_0x02;
    /* 0x04 */ u16 mValues[TRACK_PORT_MAX];
} JASTrackPort; /* size: 0x24 */

/* JSystem's JASGenericMemPool */
typedef struct JASGenericMemPool {
    /* 0x0 */ void* mFreeList;
    /* 0x4 */ s32 mFreeCount;
    /* 0x8 */ s32 unk_0x8;
    /* 0xC */ s32 unk_0xC;
} JASGenericMemPool; /* size: 0x10 */

/* JSystem's JASOscillator::Data */
typedef struct JASOscillatorData {
    /* 0x00 */ s32 mTarget;
    /* 0x04 */ f32 unk_0x04;
    /* 0x08 */ const void* unk_0x08;
    /* 0x0C */ const void* unk_0x0C;
    /* 0x10 */ f32 mScale;
    /* 0x14 */ f32 unk_0x14;
} JASOscillatorData; /* size: 0x18 */

/* JSystem's JASInstParam */
typedef struct JASInstParam {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ const JASOscillatorData** mOscData;
    /* 0x20 */ u32 mOscCount;
} JASInstParam;

extern const JASOscillatorData lbl_8045D398;
extern const JASOscillatorData* lbl_8053A398;

#define BANK_TABLE_SIZE 256

#pragma cplusplus on
template <typename T>
struct JASGlobalInstance {
    T* getInstance() { return (T*)this; }
};

struct JASBankTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ void** mEntries;
    /* 0x008 */ u32 mCount;
    /* 0x00C */ void* mBanks[BANK_TABLE_SIZE];
}; /* size: 0x40C */

/* JSystem's JASDefaultBankTable */
struct JASDefaultBankTable : public JASBankTable, public JASGlobalInstance<JASDefaultBankTable> {};
#pragma cplusplus reset

extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);

extern JASGenericMemPool lbl_804B21BC;
extern struct JASDefaultBankTable* lbl_8053A2A4; /* JASGlobalInstance<JASDefaultBankTable>::sInstance */
extern void* lbl_80493648[];                     /* JASDefaultBankTable vtable */

void dtor_80084580(void* ptr);
void fn_80028AD8(JASGenericMemPool* pool, void* ptr, u32 size); /* JASGenericMemPool::free */

#pragma cplusplus on
class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    /* 0x0 */ BOOL mLevel;
};

extern "C" void* fn_80087868(void* self, s16 shouldDelete);
extern "C" void* fn_80039704(void* self, s16 shouldDelete) {
    if (self != NULL) {
        if (self != NULL) {
            fn_80087868(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" JASDefaultBankTable* fn_8003975C(JASDefaultBankTable* self, s16 shouldDelete) {
    if (self != NULL) {
        JASGlobalInstance<JASDefaultBankTable>& instance = *self;

        self->vtable = lbl_80493648;
        if (&instance != NULL && lbl_8053A2A4 == self->getInstance()) {
            lbl_8053A2A4 = 0;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

extern "C" void fn_800397D0(JASGenericMemPool* pool, void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(pool, ptr, size);
}

extern "C" void fn_80039830(JASGenericMemPool* pool, void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(pool, ptr, size);
}

extern "C" void fn_80039890(void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(&lbl_804B21BC, ptr, size);
}

extern JASGenericMemPool lbl_804B21AC;
extern "C" void fn_800398E8(void* ptr, u32 size) {
    JASCriticalSection cs;
    fn_80028AD8(&lbl_804B21AC, ptr, size);
}

#pragma cplusplus reset

void* fn_80039940(PointerTable* table, u32 index) {
    if (index >= table->mCount) {
        return NULL;
    }
    return table->mEntries[index];
}

void fn_80039964(JASTrackPort* port) {
    u32 i;

    for (i = 0; i < TRACK_PORT_MAX; i++) {
        port->mValues[i] = 0;
    }
    port->unk_0x00 = 0;
    port->unk_0x02 = 0;
}

u16 fn_800399B4(JASTrackPort* port, u32 index) {
    port->unk_0x00 &= ~(1 << index);
    return port->mValues[index];
}

u16 fn_800399D8(JASTrackPort* port, u32 index) {
    port->unk_0x02 &= ~(1 << index);
    return port->mValues[index];
}

void fn_800399FC(JASTrackPort* port, u32 index, u16 value) {
    port->unk_0x00 |= 1 << index;
    port->mValues[index] = value;
}

void fn_80039A20(JASTrackPort* port, u32 index, u16 value) {
    port->unk_0x02 |= 1 << index;
    port->mValues[index] = value;
}

BOOL fn_80039A44(const u16* flags, s32 bit) {
    return (*flags & (1 << bit)) != 0;
}

BOOL fn_80039A64(const JASTrackPort* port, u32 index) {
    return (port->unk_0x02 & (1 << index)) != 0;
}

BOOL fn_80039A84(void* self, s32 program, s32 key, s32 velocity, JASInstParam* param) {
    if (program < 0) {
        return FALSE;
    }
    lbl_8053A398 = &lbl_8045D398;
    param->unk_0x18 = program;
    param->mOscCount = 1;
    param->mOscData = &lbl_8053A398;
    return TRUE;
}

extern u8 lbl_80493670[];
extern u8 lbl_80491994[];
HandlerTable* fn_80039ABC(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80493670;
        if (self != NULL) {
            self->vtable = lbl_80491994;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_80039B18(void) {
    return 0x564F4943;
}

