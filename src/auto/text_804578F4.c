// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JAISoundHandle JAISoundHandle;
typedef struct JKRHeap JKRHeap;

typedef struct UnkVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec3f; // size 0xC

typedef struct JAISoundID {
    /* 0x0 */ u32 mId;
} JAISoundID; // size 0x4

typedef struct JSUPtrLink {
    /* 0x00 */ void* mObject;
    /* 0x04 */ struct JSUPtrList* mList;
    /* 0x08 */ struct JSUPtrLink* mPrev;
    /* 0x0C */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

typedef struct JKRDisposer {
    /* 0x00 */ void* vtbl;
    /* 0x04 */ JKRHeap* mHeap;
    /* 0x08 */ JSUPtrLink mLink;
} JKRDisposer; // size 0x18

typedef struct JAUSoundObject {
    /* 0x00 */ JAISoundHandle* mHandles;
    /* 0x04 */ u32 mNumHandles;
    /* 0x08 */ void* vtable;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x10 */ u32 unk_0x10;
    /* 0x14 */ void* mPosition;
} JAUSoundObject; // size 0x18

/* A JAUSoundObject with JKRDisposer as its second base. */
typedef struct UnkSoundObject_804578F4 {
    /* 0x00 */ JAUSoundObject mSoundObject;
    /* 0x18 */ JKRDisposer mDisposer;
    /* 0x30 */ u8 unk_0x30;
    /* 0x31 */ u8 unk_0x31;
    /* 0x34 */ const UnkVec3f* mSourcePosition;
    /* 0x38 */ UnkVec3f mPositionCopy;
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ u8 unk_0x50;
    /* 0x51 */ u8 unk_0x51;
    /* 0x52 */ u8 unk_0x52;
    /* 0x54 */ JAISoundID unk_0x54;
    /* 0x58 */ JAISoundID unk_0x58;
} UnkSoundObject_804578F4; // size 0x5C

extern u8 lbl_804B1E28[]; /* the class's vtable; JKRDisposer's part is at 0x24 */
extern const f32 lbl_80543E68; /* 0.0f */
extern const f32 lbl_80543E70; /* 1.0f */

JAUSoundObject* fn_8003EE34(JAUSoundObject* self, void* position, u8 numHandles, JKRHeap* heap);
JKRDisposer* fn_8007E6F4(JKRDisposer* self); // JKRDisposer's constructor

static inline void setSoundIDs(UnkSoundObject_804578F4* self, JAISoundID id1, JAISoundID id2) {
    self->unk_0x54 = id1;
    self->unk_0x58 = id2;
}

UnkSoundObject_804578F4* fn_804578F4(UnkSoundObject_804578F4* self, const UnkVec3f* pos, JKRHeap* heap, u8 numHandles) {
    JAISoundID id1;
    JAISoundID id2;

    fn_8003EE34(&self->mSoundObject, (void*)pos, numHandles, heap);
    fn_8007E6F4(&self->mDisposer);
    self->mSoundObject.vtable = lbl_804B1E28;
    self->mDisposer.vtbl = lbl_804B1E28 + 0x24;
    self->unk_0x31 = 1;
    self->mSourcePosition = pos;
    if (pos != NULL) {
        self->mPositionCopy.x = pos->x;
        self->mPositionCopy.y = pos->y;
        self->mPositionCopy.z = pos->z;
        self->mSoundObject.mPosition = &self->mPositionCopy;
    } else {
        self->mSoundObject.mPosition = NULL;
    }
    self->unk_0x44 = 0;
    self->unk_0x45 = 0;
    self->unk_0x50 = 0;
    self->unk_0x51 = 0;
    self->unk_0x52 = 0;
    self->unk_0x4C = lbl_80543E70;
    self->unk_0x48 = lbl_80543E68;
    id1.mId = 0x400A5;
    self->unk_0x54 = id1;
    id2.mId = 0x3006D;
    self->unk_0x58 = id2;
    self->unk_0x30 = 0;
    return self;
}
