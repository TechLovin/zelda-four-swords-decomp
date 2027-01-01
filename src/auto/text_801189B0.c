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
    void** allocate(u32 count) { return (void**)fn_80084370(count * sizeof(void*)); }
    void deallocate(void** ptr) { dtor_80084580(ptr); }

    /* 0x0 */ u32 unk_0x0;
};

/* frees the array it holds when it goes out of scope */
struct UnkDeallocator {
    UnkDeallocator(UnkAllocator& allocator, void** ptr) : mAllocator(&allocator), mPtr(ptr) {}
    ~UnkDeallocator() { mAllocator->deallocate(mPtr); }
    void set(void** ptr) { mPtr = ptr; }

    /* 0x0 */ UnkAllocator* mAllocator;
    /* 0x4 */ void** mPtr;
};

static inline void** copyForward(void** first, void** last, void** result) {
    for (; first < last; ++first, ++result) {
        *result = *first;
    }
    return result;
}

static inline void** copyBackward(void** first, void** last, void** result) {
    while (last > first) {
        *--result = *--last;
    }
    return result;
}

/* same vector as in text_801188E0.c, with untyped elements */
struct UnkVector {
    u32 size() const { return begin == NULL ? 0 : (end - begin); }

    u32 getExtendedSize(u32 count) const {
        u32 oldSize = size();
        u32 needed = oldSize + count;
        u32 extended = extend(capacity, oldSize, count);

        return needed > extended ? needed : extended;
    }

    void destroyElements(void** first, void** last) {
        for (; first != last; ++first) {
        }
    }

    /* 0x00 */ UnkAllocator allocator;
    /* 0x04 */ void** begin;
    /* 0x08 */ void** end;
    /* 0x0C */ u32 capacity;
    /* 0x10 */ UnkVectorExtendFunc extend;
};

extern "C" s32* fn_801189B0(UnkVector* self, s32* pos, u32 count);

/* makes room for count elements at pos; returns end when out of memory */
s32* fn_801189B0(UnkVector* self, s32* pos, u32 count) {
    void** first = (void**)pos;

    if (count == 0) {
        return pos;
    }

    if (count + self->size() <= self->capacity) {
        void** newEnd = first + count;

        if (newEnd < self->end) {
            void** src = self->end - count;

            copyForward(src, self->end, self->end);
            copyBackward(first, src, self->end);
            self->destroyElements(first, newEnd);
            self->end += count;
            return pos;
        } else {
            copyForward(first, self->end, newEnd);
            self->destroyElements(first, self->end);
            self->end += count;
            return pos;
        }
    }

    u32 newCapacity = self->getExtendedSize(count);
    void** data = self->allocator.allocate(newCapacity);

    if (data == NULL) {
        return (s32*)self->end;
    }

    UnkDeallocator deallocator(self->allocator, data);
    s32* gap = (s32*)copyForward(self->begin, first, data);

    copyForward(first, self->end, (void**)gap + count);
    self->destroyElements(self->begin, self->end);
    deallocator.set(self->begin);
    self->end = data + (count + (self->end - self->begin));
    self->begin = data;
    self->capacity = newCapacity;
    return gap;
}
