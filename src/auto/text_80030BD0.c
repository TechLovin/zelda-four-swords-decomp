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

extern u8 lbl_80491B10[]; /* JASWaveArc vtable */
extern u8 lbl_80491B28[]; /* JASDisposer vtable */

JASHeap* fn_80028374(JASHeap* self, void* disposer);
void fn_80043530(void* mutex);
void dtor_80084580(void* ptr);
void* fn_80086E44(JSUPtrLink* self, s16 shouldDelete);
JSUPtrList* fn_80086EDC(JSUPtrList* self, s16 shouldDelete);

static inline void JASDisposer_ct(JASDisposer* self) {
    self->vtable = lbl_80491B28;
}

static inline void JASDisposer_dt(JASDisposer* self) {
    if (self != NULL) {
        self->vtable = lbl_80491B28;
    }
}

static inline void JSUTree_dt(JSUTree* self) {
    if (self != NULL) {
        if (&self->mLink != NULL) {
            fn_80086E44(&self->mLink, 0);
        }
        if (&self->mList != NULL) {
            fn_80086EDC(&self->mList, 0);
        }
    }
}

static inline void JASHeap_dt(JASHeap* self) {
    if (self != NULL) {
        JSUTree_dt(&self->mTree);
    }
}

extern u8 lbl_804919E4[];
extern u8 lbl_80491A88[];
extern s32 lbl_80539BD8[2];
extern char lbl_80491AD0[];

void* fn_80030C30(void* self, s16 flag);
char* fn_8006D9C0(char* dst, const char* src);
u32 strlen(const char* str);

u8* fn_80030E60(u8* self, u32 index) {
    if (index != 0) {
        return NULL;
    }
    if (self != NULL) {
        self += 4;
    }
    return self;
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
    return fn_80030C30(self - 4, flag);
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

