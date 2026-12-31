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

// Empty allocator object of the vector below.
typedef struct UnkAllocator {
    /* 0x0 */ u8 unk_0x0;
} UnkAllocator;

typedef struct UnkVector {
    /* 0x0 */ UnkAllocator allocator;
    /* 0x4 */ u32* begin;
    /* 0x8 */ u32* end;
    /* 0xC */ u32* capacity;
} UnkVector;

typedef struct UnkStruct_801192AC {
    /* 0x00 */ u8 unk_0x0;
    /* 0x01 */ u8 unk_0x1;
    /* 0x02 */ u8 unk_0x2;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ UnkVector unk_0xC;
    /* 0x1C */ void* unk_0x1C;
} UnkStruct_801192AC;

extern void* __register_global_object(void* object, void* destructor, void* registration);
extern UnkStruct_801192AC* fn_801192AC(UnkStruct_801192AC* self, s16 shouldDelete);
extern void fn_80087AB4(void);

extern DestructorChain lbl_804BC534;
extern UnkStruct_801192AC lbl_804BC540;
extern UnkAllocator lbl_8053AA90;
extern s8 lbl_8053AA92;

static inline void UnkVector_init(UnkVector* self, const UnkAllocator* allocator) {
    self->allocator = *allocator;
    self->begin = NULL;
    self->end = NULL;
    self->capacity = NULL;
}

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
        mBegin = NULL;
        mEnd = NULL;
        mCapacity = NULL;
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
#pragma cplusplus reset

UnkStruct_801192AC* fn_8011921C(void) {
    if (!lbl_8053AA92) {
        UnkAllocator allocator = lbl_8053AA90;

        lbl_804BC540.unk_0x0 = 0;
        lbl_804BC540.unk_0x1 = 0;
        lbl_804BC540.unk_0x2 = 0;
        lbl_804BC540.unk_0x4 = 0x13;
        lbl_804BC540.unk_0x8 = 0;
        UnkVector_init(&lbl_804BC540.unk_0xC, &allocator);
        lbl_804BC540.unk_0x1C = fn_80087AB4;
        __register_global_object(&lbl_804BC540, fn_801192AC, &lbl_804BC534);
        lbl_8053AA92 = 1;
    }
    return &lbl_804BC540;
}
