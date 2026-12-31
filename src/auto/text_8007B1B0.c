// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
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
} JSUPtrList;


extern void* __register_global_object(void* object, void* destructor, void* registration);
extern void fn_80086F44(JSUPtrList* self);
extern void* fn_8007B1F4(JSUPtrList* self, s16 flag);
extern DestructorChain lbl_804B9FC8;
extern JSUPtrList lbl_8052E7D8;
void fn_8007B1B0(void) {
    fn_80086F44(&lbl_8052E7D8);
    __register_global_object(&lbl_8052E7D8, fn_8007B1F4, &lbl_804B9FC8);
}
