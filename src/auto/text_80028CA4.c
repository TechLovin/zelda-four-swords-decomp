// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

/* JSystem's JAudio code, written in C: the class layouts below are its members. */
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

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

extern void* __register_global_object(void* object, void* destructor, void* registration);
void* fn_80028D24(void* self, s16 flag); /* JASHeap's destructor */
void fn_80043530(void* mutex);           /* OSInitMutex */
void fn_80086E2C(JSUPtrLink* self, void* object);
void fn_80086F44(JSUPtrList* self);

extern DestructorChain lbl_804B24B0;

#pragma cplusplus on
inline void* operator new(u32 size, void* ptr) { return ptr; }

class JSUList {
public:
    JSUList() { fn_80086F44(&mList); }

    /* 0x00 */ JSUPtrList mList;
}; // size 0xC

class JSULink {
public:
    JSULink(void* object) { fn_80086E2C(&mLink, object); }

    /* 0x00 */ JSUPtrLink mLink;
}; // size 0x10

class JSUTree : public JSUList, public JSULink {
public:
    JSUTree(void* owner) : JSUList(), JSULink(owner) {}
}; // size 0x1C

class JASHeap {
public:
    JASHeap(void* disposer) : mTree(this) {
        mDisposer = disposer;
        mBase = 0;
        mSize = 0;
        unk_0x40 = 0;
        fn_80043530(mMutex);
    }

    /* 0x00 */ JSUTree mTree;
    /* 0x1C */ u8 mMutex[0x18];
    /* 0x34 */ void* mDisposer;
    /* 0x38 */ u8* mBase;
    /* 0x3C */ u32 mSize;
    /* 0x40 */ u32 unk_0x40;
}; // size 0x44

extern "C" JASHeap lbl_804B24BC; /* JASKernel's ARAM heap */
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80028CA4(void) {
    __register_global_object(lbl_804B24BC.__ct(0), (void*)fn_80028D24, &lbl_804B24B0);
}
#pragma cplusplus reset
