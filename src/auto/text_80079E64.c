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
extern void fn_80086F44(JSUPtrList* self);
extern void* fn_80079EA8(JSUPtrList* self, s16 flag);

extern DestructorChain lbl_804B9FA0;
extern JSUPtrList lbl_8052E7CC;

// Static initialiser: constructs the global list and registers its destructor.
void fn_80079E64(void) {
    fn_80086F44(&lbl_8052E7CC);
    __register_global_object(&lbl_8052E7CC, fn_80079EA8, &lbl_804B9FA0);
}
__declspec(section ".ctors") extern void (*const fn_80079E64_reference)(void) = fn_80079E64;
