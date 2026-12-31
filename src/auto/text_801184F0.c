// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct UnkActor;

extern "C" {
extern const f32 lbl_8053C798;
}

template <typename Iterator, typename Output>
inline Output copy(Iterator first, Iterator last, Output result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

/* Follows JGadget::TVector (inferred) */
template <typename T>
class TAllocator {
public:
    void destroy(T* element) {}

    /* 0x00 */ u8 unk_0x00;
};

template <typename T>
class TVector {
public:
    T* begin() { return mBegin; }
    T* end() { return mEnd; }

    T* erase(T* first, T* last) {
        T* newEnd = copy(last, mEnd, first);
        destroyElements(newEnd, mEnd);
        mEnd = newEnd;
        return first;
    }
    void clear() { erase(begin(), end()); }

    void destroyElements(T* first, T* last) {
        for (; first != last; ++first) {
            mAllocator.destroy(first);
        }
    }

    /* 0x00 */ TAllocator<T> mAllocator;
    /* 0x04 */ T* mBegin;
    /* 0x08 */ T* mEnd;
    /* 0x0C */ u32 mCapacity;
};

// Node of the runtime's global destructor chain.
struct DestructorChain {
    DestructorChain* next;
    void* destructor;
    void* object;
};

struct UnkStruct_80119E5C {
    // Same code as fn_80119958
    void reset() {
        unk_0x0 = 0;
        unk_0x1 = 0;
        unk_0x2 = 0;
        unk_0x4 = 0;
        unk_0x8 = 0;
        unk_0xC = 0;
        unk_0x14 = lbl_8053C798;
        unk_0x18 = lbl_8053C798;
        unk_0x1C = 0;
        unk_0x20 = 0;
        unk_0x24 = 0;
        unk_0x28 = 0;
        unk_0x10 = 0;
    }

    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ void* unk_0x2C;
};

// The singleton returned by fn_8011921C
class UnkClass_801192AC {
public:
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ s32 unk_0x08;
    /* 0x0C */ TVector<UnkActor*> mActors;
};

extern "C" {
extern DestructorChain lbl_804BC4F8;
extern UnkStruct_80119E5C lbl_804BC504;
extern s8 lbl_8053AA91;

void* __register_global_object(void* object, void* destructor, void* registration);
UnkStruct_80119E5C* fn_80119E5C(UnkStruct_80119E5C* self, s16 shouldDelete);
void* fn_801F856C(void); /* actor manager */
void fn_801F6884(void* self);
}

// Same code as fn_80119DD0, inlined here.
static inline UnkStruct_80119E5C* getInstance() {
    if (!lbl_8053AA91) {
        lbl_804BC504.unk_0x0 = 0;
        lbl_804BC504.unk_0x1 = 0;
        lbl_804BC504.unk_0x2 = 0;
        lbl_804BC504.unk_0x8 = 0;
        lbl_804BC504.unk_0xC = 0;
        lbl_804BC504.unk_0x10 = 0;
        lbl_804BC504.unk_0x14 = lbl_8053C798;
        lbl_804BC504.unk_0x18 = lbl_8053C798;
        lbl_804BC504.unk_0x1C = 0;
        lbl_804BC504.unk_0x20 = 0;
        lbl_804BC504.unk_0x24 = 0;
        lbl_804BC504.unk_0x28 = 0;
        lbl_804BC504.unk_0x2C = 0;
        __register_global_object(&lbl_804BC504, (void*)fn_80119E5C, &lbl_804BC4F8);
        lbl_8053AA91 = 1;
    }
    return &lbl_804BC504;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" BOOL fn_801184F0(UnkClass_801192AC* self, u8 resetInstance) {
    fn_801F6884(fn_801F856C());
    self->unk_0x00 = 0;
    if (resetInstance) {
        getInstance()->reset();
    }
    self->mActors.clear();
    self->unk_0x00 = 0;
    self->unk_0x01 = 0;
    self->unk_0x02 = 0;
    self->unk_0x04 = 0x13;
    self->unk_0x08 = 0;
    return TRUE;
}
#pragma cplusplus reset
