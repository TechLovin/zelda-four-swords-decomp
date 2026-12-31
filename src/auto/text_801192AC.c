// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
extern "C" void dtor_80084580(void* ptr); /* operator delete */

struct UnkActor;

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
    void deallocate(T* elements) { dtor_80084580(elements); }

    /* 0x00 */ u8 unk_0x00;
};

template <typename T>
class TVector {
public:
    ~TVector() {
        clear();
        mAllocator.deallocate(mBegin);
    }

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

class UnkClass_801192AC {
public:
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ TVector<UnkActor*> mActors;
};
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" UnkClass_801192AC* fn_801192AC(UnkClass_801192AC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->mActors.clear();
        self->mActors.~TVector();
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
