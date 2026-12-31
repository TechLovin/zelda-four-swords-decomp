// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

// Node of the runtime's global destructor chain.
typedef struct DestructorChain {
    struct DestructorChain* next;
    void* destructor;
    void* object;
} DestructorChain;

#pragma cplusplus on
/* Follows JGadget::TVector (inferred) */
template <typename T>
class TAllocator {
public:
    /* 0x00 */ u8 unk_0x00;
};

template <typename T>
class TVector {
public:
    typedef void (*ExtendFunc)(void);

    void construct(const TAllocator<T>& allocator, ExtendFunc extend) {
        mAllocator = allocator;
        mBegin = 0;
        mEnd = 0;
        mCapacity = 0;
        mExtend = extend;
    }

    /* 0x00 */ TAllocator<T> mAllocator;
    /* 0x04 */ T* mBegin;
    /* 0x08 */ T* mEnd;
    /* 0x0C */ T* mCapacity;
    /* 0x10 */ ExtendFunc mExtend;
};

class UnkClass_8011921C {
public:
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ TVector<void*> unk_0xC;
};

extern "C" {
extern void* __register_global_object(void* object, void* destructor, void* registration);
extern UnkClass_8011921C* fn_801192AC(UnkClass_8011921C* self, s16 shouldDelete);
extern void fn_80087AB4(void);

extern DestructorChain lbl_804BC534;
extern UnkClass_8011921C lbl_804BC540;
extern TAllocator<void*> lbl_8053AA90;
extern s8 lbl_8053AA92;
}

extern "C" UnkClass_8011921C* fn_8011921C(void) {
    if (!lbl_8053AA92) {
        lbl_804BC540.unk_0x0 = 0;
        lbl_804BC540.unk_0x1 = 0;
        lbl_804BC540.unk_0x2 = 0;
        lbl_804BC540.unk_0x4 = 0x13;
        lbl_804BC540.unk_0x8 = 0;
        lbl_804BC540.unk_0xC.construct(TAllocator<void*>(lbl_8053AA90), fn_80087AB4);
        __register_global_object(&lbl_804BC540, (void*)fn_801192AC, &lbl_804BC534);
        lbl_8053AA92 = 1;
    }
    return &lbl_804BC540;
}
