// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma cplusplus on
struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x1A0];
    /* 0x1A0 */ u32 unk_0x1A0; /* four-character id */
};

/* Follows JGadget::TVector (inferred) */
template <typename T>
class TVector {
public:
    T* end() { return mEnd; }
    u32 size() const { return mBegin == NULL ? 0 : (s32)(mEnd - mBegin); }
    bool empty() const { return size() == 0; }

    /* 0x00 */ u8 mAllocator;
    /* 0x04 */ T* mBegin;
    /* 0x08 */ T* mEnd;
};

class UnkActorIdEqual {
public:
    UnkActorIdEqual(u32 id) : mId(id) {}
    bool operator()(const UnkActor* actor) const { return mId == actor->unk_0x1A0; }

    /* 0x00 */ u32 mId;
};

template <typename Iterator, typename Predicate>
inline Iterator find_if(Iterator first, Iterator last, Predicate predicate) {
    while (first != last && !predicate(*first)) {
        ++first;
    }
    return first;
}

class UnkClass_8011871C {
public:
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ TVector<UnkActor*> mActors;
};
#pragma cplusplus reset

#pragma cplusplus on
#pragma exceptions on
extern "C" UnkActor** fn_8011871C(UnkClass_8011871C* self, UnkActor** first, u32 id) {
    if (self->mActors.empty()) {
        return self->mActors.end();
    }
    if (first == self->mActors.end()) {
        return self->mActors.end();
    }
    return find_if(first, self->mActors.end(), UnkActorIdEqual(id));
}
