// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

extern "C" {
extern const f32 lbl_8053C798;
extern const f32 lbl_8053C79C;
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

class UnkActor {
public:
    virtual void vfunc_0x08();
    virtual void vfunc_0x0C();
    virtual void vfunc_0x10();
    virtual void vfunc_0x14();
    virtual void vfunc_0x18();
    virtual void vfunc_0x1C();
    virtual void vfunc_0x20();
    virtual void vfunc_0x24();
    virtual void vfunc_0x28();
    virtual void vfunc_0x2C();
    virtual void vfunc_0x30();
    virtual void vfunc_0x34();
    virtual void vfunc_0x38();
    virtual void vfunc_0x3C();
    virtual void vfunc_0x40();
    virtual void vfunc_0x44();
    virtual void vfunc_0x48();
    virtual void vfunc_0x4C();
    virtual void vfunc_0x50();
    virtual void vfunc_0x54();
    virtual void vfunc_0x58();
    virtual u8 vfunc_0x5C();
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

struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDD];
    /* 0xDD */ u8 unk_0xDD; // bit per player
};

struct UnkStruct_8053AB10_0x30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ s32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ UnkStruct_8053AB10_0x30* unk_0x30;
};

extern "C" {
extern DestructorChain lbl_804BC4F8;
extern UnkStruct_80119E5C lbl_804BC504;
extern s8 lbl_8053AA91;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */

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

// Same code as fn_801184F0, inlined here.
static inline BOOL reset(UnkClass_801192AC* self, u8 resetInstance) {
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

#pragma cplusplus on
extern "C" void fn_80118E20(UnkClass_801192AC* self) {
    if (self->unk_0x00) {
        lbl_8053AED0->unk_0xDD &= ~1;
        lbl_8053AED0->unk_0xDD &= ~2;
        lbl_8053AED0->unk_0xDD &= ~4;
        lbl_8053AED0->unk_0xDD &= ~8;

        if (self->unk_0x02) {
            UnkStruct_8053AB10_0x30* obj = lbl_8053AB10->unk_0x30;
            if (!obj->unk_0x284) {
                obj->unk_0x284 = 1;
                obj->unk_0x28C = lbl_8053C79C;
            }
        }

        if (!self->unk_0x01) {
            u8 allDone = TRUE;

            for (UnkActor** it = self->mActors.begin(); it != self->mActors.end(); ++it) {
                UnkActor* actor = *it;
                if (actor != NULL) {
                    actor->vfunc_0x54();
                    if (!actor->vfunc_0x5C()) {
                        allDone = FALSE;
                    }
                }
            }
            if (allDone && self->unk_0x04 < 14) {
                reset(self, TRUE);
            }
            self->unk_0x08++;
        }
    }
}
#pragma cplusplus reset
