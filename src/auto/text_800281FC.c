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
extern void* fn_80028268(void* self, s16 flag);

extern DestructorChain lbl_804B2498;
extern DestructorChain lbl_804B24A4;
extern JSUPtrList lbl_8052E184;
extern JSUPtrList lbl_8052E19C;

void fn_800281FC(void) {
    fn_80086F44(&lbl_8052E184);
    __register_global_object(&lbl_8052E184, fn_80028268, &lbl_804B2498);
    fn_80086F44(&lbl_8052E19C);
    __register_global_object(&lbl_8052E19C, fn_80028268, &lbl_804B24A4);
}
__declspec(section ".ctors") extern void (*const fn_800281FC_reference)(void) = fn_800281FC;
