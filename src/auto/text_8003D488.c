/* Functions from 0x8003D488 to 0x8003ED08, found by decomp-toolkit. */
#include "common.h"
typedef struct GlobalObject {
    u8 unk_0x0[0x10];
} GlobalObject;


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

/* JASGlobalInstance<JAUSoundTable> */
struct JAUSoundTableInstance {
    JAUSoundTableInstance(bool setInstance) {
        if (setInstance) {
            lbl_8053A288 = (JAUSoundTable*)this;
        }
    }
};

struct JAUSoundTable : public JAUSoundTableInstance {
    /* 0x0 */ const void* mHeader;
    /* 0x4 */ const void* mRoot;

    JAUSoundTable(bool setInstance) : JAUSoundTableInstance(setInstance) {
        mHeader = 0;
        mRoot = 0;
    }
    ~JAUSoundTable() {
        if (lbl_8053A288 == this) {
            lbl_8053A288 = 0;
        }
    }
    void* operator new(u32 size) { return fn_80084370(size); }
}; // size 0x8

struct JAUSoundNameTable {
    /* 0x0 */ const void* mHeader;
    /* 0x4 */ const void* mRoot;

    JAUSoundNameTable(bool setInstance) {
        if (setInstance) {
            lbl_8053A284 = this;
        }
        mHeader = 0;
        mRoot = 0;
    }
    ~JAUSoundNameTable() {
        if (lbl_8053A284 == this) {
            lbl_8053A284 = 0;
        }
    }
    void* operator new(u32 size) { return fn_80084370(size); }
}; // size 0x8

typedef struct JAUSectionHeap {
    /* 0x000 */ u8 unk_0x000[0xD8];
    /* 0x0D8 */ JKRHeap* mHeap;
    /* 0x0DC */ u8 unk_0x0DC[0x524 - 0xDC];
    /* 0x524 */ JAUSoundTable* mSoundTable;
    /* 0x528 */ JAUSoundNameTable* mSoundNameTable;
} JAUSectionHeap;

typedef struct JAUSection {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ JAUSectionHeap* mSectionHeap;
    /* 0x34 */ u8 unk_0x34[0xBC - 0x34];
    /* 0xBC */ const void* mBst;
    /* 0xC0 */ const void* mBstn;
} JAUSection;

/* Makes a heap current for the enclosing scope */
struct TPushCurrentHeap {
    TPushCurrentHeap(JKRHeap* heap) { mPrevious = fn_8008382C(heap); }
    ~TPushCurrentHeap() { fn_8008382C(mPrevious); }

    /* 0x0 */ JKRHeap* mPrevious;
};

/* JAUSection::newCopy */
extern "C" void* fn_8003DD3C(JAUSection* self, const void* data, u32 size, s32 alignment);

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
#pragma cplusplus reset

s32 fn_8003E804(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x524);
}

s32 fn_8003E80C(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x4F0) = arg1;
    return 1;
}

s32 fn_8003E9FC(void) {
    return 0;
}

extern void* lbl_80495594[];
void* fn_80026FD8(void* self, s16 flag);
void* fn_8003EBD4(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495594;
        fn_80026FD8(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

