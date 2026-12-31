// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JAISoundHandle JAISoundHandle;
typedef struct JKRHeap JKRHeap;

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
typedef struct UnkSoundObject_8045787C {
    /* 0x00 */ JAUSoundObject mSoundObject;
    /* 0x18 */ JKRDisposer mDisposer;
} UnkSoundObject_8045787C; // size 0x30 or more

extern u8 lbl_804B1E28[]; /* the class's vtable; JKRDisposer's part is at 0x24 */

JKRDisposer* fn_8007E75C(JKRDisposer* self, s16 shouldDelete); // JKRDisposer's destructor
JAUSoundObject* dtor_8003EEE0(JAUSoundObject* self, s16 shouldDelete);
void dtor_80084580(void* ptr); /* operator delete */

UnkSoundObject_8045787C* fn_8045787C(UnkSoundObject_8045787C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mSoundObject.vtable = lbl_804B1E28;
        self->mDisposer.vtbl = lbl_804B1E28 + 0x24;
        fn_8007E75C(&self->mDisposer, 0);
        dtor_8003EEE0(&self->mSoundObject, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
