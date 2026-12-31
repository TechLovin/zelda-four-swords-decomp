// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
};

template <typename Iterator, typename Predicate>
inline Iterator find_if(Iterator first, Iterator last, Predicate predicate) {
    while (first != last && !predicate(*first)) {
        ++first;
    }
    return first;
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
    T* erase(T* position) { return erase(position, position + 1); }

    void destroyElements(T* first, T* last) {
        for (; first != last; ++first) {
            mAllocator.destroy(first);
        }
    }

    /* 0x00 */ TAllocator<T> mAllocator;
    /* 0x04 */ T* mBegin;
    /* 0x08 */ T* mEnd;
};

class UnkActorIdEqual {
public:
    UnkActorIdEqual(s32 id) : mId(id) {}
    bool operator()(const UnkActor* actor) const { return mId == actor->unk_0x198; }

    /* 0x00 */ s32 mId;
};

class UnkClass_80118798 {
public:
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ TVector<UnkActor*> mActors;
};
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" void fn_80118798(UnkClass_80118798* self, UnkActor* actor) {
    UnkActor** it = find_if(self->mActors.begin(), self->mActors.end(), UnkActorIdEqual(actor->unk_0x198));
    if (it != self->mActors.end()) {
        self->mActors.erase(it);
    }
}
