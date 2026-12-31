// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

typedef struct JSUPtrLink JSUPtrLink;

typedef struct JSUPtrList {
    /* 0x00 */ JSUPtrLink* mHead;
    /* 0x04 */ JSUPtrLink* mTail;
    /* 0x08 */ u32 mLength;
} JSUPtrList; // size 0xC

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern JSUPtrList* fn_80086EA4(JSUPtrList* self, u8 shouldInitiate);
extern void fn_80086F44(JSUPtrList* self);
extern void* fn_80085968(void* self, s16 flag);
extern void* fn_800859BC(void* self, s16 flag);

extern DestructorChain lbl_804BA058;
extern DestructorChain lbl_804BA064;
extern JSUPtrList lbl_8052E850; // JKRThread::sThreadList
extern JSUPtrList lbl_8052E888;

// Static initialiser: constructs the global lists and registers their destructors.
void fn_800858F8(void) {
    fn_80086EA4(&lbl_8052E850, FALSE);
    __register_global_object(&lbl_8052E850, fn_800859BC, &lbl_804BA058);
    fn_80086F44(&lbl_8052E888);
    __register_global_object(&lbl_8052E888, fn_80085968, &lbl_804BA064);
}
__declspec(section ".ctors") extern void (*const fn_800858F8_reference)(void) = fn_800858F8;
