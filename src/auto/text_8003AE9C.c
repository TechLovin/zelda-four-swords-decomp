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

JAISoundMgr* fn_8003AF6C(JAISoundMgr* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtbl = lbl_804954B8;
        if (&self->mStreamMgr != NULL) {
            JSUList_dtor(&self->mStreamMgr.mStreamList);
            if (&self->mStreamMgr != NULL) {
                if (lbl_8053A290 == &self->mStreamMgr) {
                    lbl_8053A290 = NULL;
                }
            }
        }
        if (&self->mSeqMgr != NULL) {
            self->mSeqMgr.vtbl = lbl_804917C0;
            JSUList_dtor(&self->mSeqMgr.mSeqList);
            fn_80024B50(&self->mSeqMgr, 0);
            if (&self->mSeqMgr != NULL) {
                if (lbl_8053A298 == &self->mSeqMgr) {
                    lbl_8053A298 = NULL;
                }
            }
        }
        if (&self->mSeMgr != NULL) {
            self->mSeMgr.vtbl = lbl_80491718;
            fn_80066F84(self->mSeMgr.mCategories, fn_80022D44, sizeof(JAISeCategoryMgr), 16);
            fn_80024B50(&self->mSeMgr, 0);
            if (&self->mSeMgr != NULL) {
                if (lbl_8053A29C == &self->mSeMgr) {
                    lbl_8053A29C = NULL;
                }
            }
        }
        fn_80026428(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003B0B0(JASSoundParams* self) {
    self->mVolume = 1.0f;
    self->mPitch = 1.0f;
    self->mFxMix = 0.0f;
    self->mPan = 0.5f;
    self->mDolby = 0.0f;
}

