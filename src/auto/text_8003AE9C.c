/* Functions from 0x8003AE9C to 0x8003B0D4, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2: the sound manager, which owns the sound effect, sequence and stream managers. */
typedef struct JSUPtrList {
    /* 0x00 */ void* mHead;
    /* 0x04 */ void* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; // size 0x14

typedef struct JAISeCategoryMgr {
    /* 0x00 */ u8 unk_0x0[0x6C];
} JAISeCategoryMgr; // size 0x6C

typedef struct JAISeMgr {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ u8 unk_0x4[0x10];
    /* 0x014 */ JAISeCategoryMgr mCategories[16];
    /* 0x6D4 */ u8 unk_0x6D4[0x50];
} JAISeMgr; // size 0x724

typedef struct JAISeqMgr {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ u8 unk_0x4[0x60];
    /* 0x64 */ JSUPtrList mSeqList;
    /* 0x70 */ u8 unk_0x70[4];
} JAISeqMgr; // size 0x74

typedef struct JAIStreamMgr {
    /* 0x00 */ u8 unk_0x0[0x58];
    /* 0x58 */ JSUPtrList mStreamList;
} JAIStreamMgr;

typedef struct JAISoundMgr {
    /* 0x000 */ void* vtbl;
    /* 0x004 */ JAISeMgr mSeMgr;
    /* 0x728 */ JAISeqMgr mSeqMgr;
    /* 0x79C */ JAIStreamMgr mStreamMgr;
} JAISoundMgr;

extern void* lbl_80491718[]; /* JAISeMgr's vtable */
extern void* lbl_804917C0[]; /* JAISeqMgr's vtable */
extern void* lbl_80495450[];
extern void* lbl_80495480[];
extern void* lbl_804954B8[]; /* JAISoundMgr's vtable */

/* JASGlobalInstance<T>::sInstance */
extern JAIStreamMgr* lbl_8053A290;
extern JAISeqMgr* lbl_8053A298;
extern JAISeMgr* lbl_8053A29C;

void* fn_80021D60(void* self, s16 shouldDelete);
JAISeCategoryMgr* fn_80022D44(JAISeCategoryMgr* self, s16 shouldDelete);
void* fn_80024B50(void* self, s16 shouldDelete);
void* fn_80026428(void* self, s16 shouldDelete);
void fn_80066F84(void* array, void* dtor, u32 size, u32 count);     /* __destroy_arr */
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete);        /* JSUPtrList::~JSUPtrList */
void dtor_80084580(void* ptr);                                      /* operator delete */

static inline void JAIStreamMgr_dtor(JAIStreamMgr* self) {
    if (self != NULL) {
        if (&self->mStreamList != NULL) {
            fn_80086EDC(&self->mStreamList, 0);
        }
        if (self != NULL) {
            if (lbl_8053A290 == self) {
                lbl_8053A290 = NULL;
            }
        }
    }
}

static inline void JAISeqMgr_dtor(JAISeqMgr* self) {
    if (self != NULL) {
        self->vtbl = lbl_804917C0;
        if (&self->mSeqList != NULL) {
            fn_80086EDC(&self->mSeqList, 0);
        }
        fn_80024B50(self, 0);
        if (self != NULL) {
            if (lbl_8053A298 == self) {
                lbl_8053A298 = NULL;
            }
        }
    }
}

static inline void JAISeMgr_dtor(JAISeMgr* self) {
    if (self != NULL) {
        self->vtbl = lbl_80491718;
        fn_80066F84(self->mCategories, fn_80022D44, sizeof(JAISeCategoryMgr), 16);
        fn_80024B50(self, 0);
        if (self != NULL) {
            if (lbl_8053A29C == self) {
                lbl_8053A29C = NULL;
            }
        }
    }
}

void* dtor_8003AE9C(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_80495480;
        if (self != NULL) {
            *self = lbl_80495450;
            fn_80021D60(self, 0);
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_8003AF0C(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_80495450;
        fn_80021D60(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

JAISoundMgr* fn_8003AF6C(JAISoundMgr* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_804954B8;
        JAIStreamMgr_dtor(&self->mStreamMgr);
        JAISeqMgr_dtor(&self->mSeqMgr);
        JAISeMgr_dtor(&self->mSeMgr);
        fn_80026428(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003B0B0(JASSoundParams* self) {
    /* 1.0f, 0.0f and 0.5f: this file's .sdata2 is still in a shared data unit. */
    extern const f32 lbl_8053B298;
    extern const f32 lbl_8053B29C;
    extern const f32 lbl_8053B2A0;

    self->mVolume = lbl_8053B298;
    self->mPitch = lbl_8053B298;
    self->mFxMix = lbl_8053B29C;
    self->mPan = lbl_8053B2A0;
    self->mDolby = lbl_8053B29C;
}

