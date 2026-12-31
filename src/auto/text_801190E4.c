// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
extern "C" void* fn_80084370(u32 size);   /* operator new */
extern "C" void dtor_80084580(void* ptr); /* operator delete */

struct UnkActor;

template <typename Iterator, typename Output>
inline Output copy(Iterator first, Iterator last, Output result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

template <typename T>
inline T** uninitialized_copy(T** first, T** last, T** result) {
    return (T**)copy((const void* const*)first, (const void* const*)last, (const void**)result);
}

/* Follows JGadget::TVector (inferred) */
template <typename T>
class TAllocator {
public:
    static void* allocateRaw(u32 size) {
        void* ptr = fn_80084370(size);
        return ptr;
    }
    static void deallocateRaw(void* ptr) { dtor_80084580(ptr); }

    T* allocate(u32 count) { return (T*)allocateRaw(count * sizeof(T)); }
    void deallocate(T* ptr) { deallocateRaw(ptr); }
    void destroy(T* element) {}

    /* 0x00 */ u8 unk_0x00;
};

template <typename T>
class TDestructedDeallocate {
public:
    TDestructedDeallocate(TAllocator<T>& allocator, T* ptr) : mAllocator(allocator), mPtr(ptr) {}
    ~TDestructedDeallocate() { mAllocator.deallocate(mPtr); }
    void set(T* ptr) { mPtr = ptr; }

    /* 0x00 */ TAllocator<T>& mAllocator;
    /* 0x04 */ T* mPtr;
};

template <typename T>
class TVector {
public:
    u32 capacity() const { return mCapacity; }

    void reserve(u32 count) {
        if (capacity() >= count) {
            return;
        }

        T* newBegin = mAllocator.allocate(count);
        if (newBegin == NULL) {
            return;
        }

        TDestructedDeallocate<T> deallocator(mAllocator, newBegin);
        uninitialized_copy(mBegin, mEnd, newBegin);
        destroyElements(mBegin, mEnd);
        deallocator.set(mBegin);
        mEnd = newBegin + (mEnd - mBegin);
        mBegin = newBegin;
        mCapacity = count;
    }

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

/* Follows JGadget::TVector_pointer (inferred) */
template <typename T>
class TVectorPointer : public TVector<void*> {
public:
    void reserve(u32 count) { TVector<void*>::reserve(count); }
};

class UnkClass_801190E4 {
public:
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ TVectorPointer<UnkActor*> mActors;
};
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" void fn_801190E4(UnkClass_801190E4* self) {
    self->mActors.reserve(20);
}
