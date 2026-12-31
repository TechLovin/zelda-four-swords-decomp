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
extern JSUPtrList* fn_80086EA4(JSUPtrList* self, u8 shouldInitiate);
extern void* fn_800E6540(JSUPtrList* self, s16 flag);
extern DestructorChain lbl_804BA5C8;
extern JSUPtrList lbl_80539BA0;
void fn_800E64F8(void) {
    fn_80086EA4(&lbl_80539BA0, FALSE);
    __register_global_object(&lbl_80539BA0, fn_800E6540, &lbl_804BA5C8);
}
