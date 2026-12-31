/* Functions from 0x80131EC0 to 0x80131F0C, found by decomp-toolkit. */
#include "common.h"
typedef struct UnkObject_80128398 {
    /* 0x000 */ u8 unk_0x0[0x198];
    /* 0x198 */ void* unk_0x198;
} UnkObject_80128398;
typedef struct UnkList_80128398 {
    /* 0x00 */ s32 mCount;
    /* 0x04 */ void* mEntries[8];
} UnkList_80128398;

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink;
typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList;


void fn_80131EE4(JSUPtrList* self);
void fn_80131EC0(UnkList_80128398* self, UnkObject_80128398* object) {
    self->mEntries[self->mCount] = object->unk_0x198;
    self->mCount++;
}

void fn_80131EE4(JSUPtrList* self) {
    self->mHead = NULL;
    self->mTail = NULL;
    self->mLength = 0;
}

void fn_80131EF8(JSUPtrList* self);
void fn_80131EF8(JSUPtrList* self) {
    self->mHead = NULL;
    self->mTail = NULL;
    self->mLength = 0;
}

