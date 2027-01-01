// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on

extern "C" {
void* fn_80084370(u32 size);   /* operator new */
void dtor_80084580(void* ptr); /* operator delete */
}

/* returns the capacity to grow to */
typedef u32 (*UnkVectorExtendFunc)(u32 capacity, u32 size, u32 count);

struct UnkAllocator {
    s32* allocate(u32 count) { return (s32*)fn_80084370(count * sizeof(s32)); }
    void deallocate(s32* ptr) { dtor_80084580(ptr); }

    /* 0x0 */ u32 unk_0x0;
};

/* frees the array it holds when it goes out of scope */
struct UnkDeallocator {
    UnkDeallocator(UnkAllocator& allocator, s32* ptr) : mAllocator(&allocator), mPtr(ptr) {}
    ~UnkDeallocator() { mAllocator->deallocate(mPtr); }
    void set(s32* ptr) { mPtr = ptr; }

    /* 0x0 */ UnkAllocator* mAllocator;
    /* 0x4 */ s32* mPtr;
};

static inline s32* copyForward(s32* first, s32* last, s32* result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

static inline s32* copyBackward(s32* first, s32* last, s32* result) {
    while (last > first) {
        *--result = *--last;
    }
    return result;
}

/* same vector as in text_801188E0.c */
struct UnkVector {
    u32 size() const { return begin == NULL ? 0 : (end - begin); }

    u32 getExtendedSize(u32 count) const {
        u32 oldSize = size();
        u32 needed = oldSize + count;
        u32 extended = extend(capacity, oldSize, count);

        return needed > extended ? needed : extended;
    }

    void destroyElements(s32* first, s32* last) {
        for (; first != last; ++first) {
        }
    }

    /* 0x00 */ UnkAllocator allocator;
    /* 0x04 */ s32* begin;
    /* 0x08 */ s32* end;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ UnkVectorExtendFunc extend;
};

extern "C" s32* fn_801189B0(UnkVector* self, s32* pos, u32 count);
