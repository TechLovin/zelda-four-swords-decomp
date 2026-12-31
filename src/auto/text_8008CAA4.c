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
extern void* fn_8008CAEC(JSUPtrList* self, s16 flag);

extern DestructorChain lbl_804BA1C4;
extern JSUPtrList lbl_8052E894;

// Static initialiser: constructs the global list and registers its destructor.
void fn_8008CAA4(void) {
    fn_80086EA4(&lbl_8052E894, FALSE);
    __register_global_object(&lbl_8052E894, fn_8008CAEC, &lbl_804BA1C4);
}
__declspec(section ".ctors") extern void (*const fn_8008CAA4_reference)(void) = fn_8008CAA4;
