/* Functions from 0x80027770 to 0x800281FC, found by decomp-toolkit. */
#include "common.h"

typedef s32 (*JASCallbackFunc)(void* arg);

typedef struct JASCallback {
    /* 0x0 */ JASCallbackFunc mFunc;
    /* 0x4 */ void* mArg;
} JASCallback; // size 0x8

typedef struct JASCallbackMgr {
    /* 0x000 */ JASCallback mCallbacks[32];
} JASCallbackMgr; // size 0x100

typedef struct JSUPtrList {
    /* 0x0 */ struct JSUPtrLink* mHead;
    /* 0x4 */ struct JSUPtrLink* mTail;
    /* 0x8 */ u32 mLength;
} JSUPtrList; // size 0xC

typedef struct JSUPtrLink {
    /* 0x0 */ void* mObject;
    /* 0x4 */ JSUPtrList* mList;
    /* 0x8 */ struct JSUPtrLink* mPrev;
    /* 0xC */ struct JSUPtrLink* mNext;
} JSUPtrLink; // size 0x10

/* A callback kept in a JSUPtrList. */
typedef struct UnkCallbackLink_8002811C {
    /* 0x00 */ JSUPtrLink mLink;
    /* 0x10 */ void (*mFunc)(void* arg);
    /* 0x14 */ void* mArg;
} UnkCallbackLink_8002811C;

u8 fn_80087298(JSUPtrList* self, JSUPtrLink* link); /* JSUPtrList::remove */

extern JSUPtrList lbl_8052E184;
extern JSUPtrList lbl_8052E19C;

#pragma cplusplus on
extern "C" {
extern BOOL OSDisableInterrupts(void);
extern BOOL OSRestoreInterrupts(BOOL level);
}

class JASCriticalSection {
public:
    JASCriticalSection() { mLevel = OSDisableInterrupts(); }
    ~JASCriticalSection() { OSRestoreInterrupts(mLevel); }

private:
    BOOL mLevel;
};
#pragma cplusplus reset

#pragma cplusplus on
/* JASCalc::bcopyfast */
static inline void bcopyfast(const u32* src, u32* dst, u32 size) {
    for (size /= 16; size != 0; size--) {
        u32 word0 = *src++;
        u32 word1 = *src++;
        u32 word2 = *src++;
        u32 word3 = *src++;
        *dst++ = word0;
        *dst++ = word1;
        *dst++ = word2;
        *dst++ = word3;
    }
}

extern "C" void fn_80027770(const s16* __restrict s1, const s16* __restrict s2, s16* __restrict dst, u32 n) {
    for (; n != 0; n--) {
        *dst++ = *((s16*)s1)++;
        *dst++ = *((s16*)s2)++;
    }
}

extern "C" void fn_80027844(const void* src, void* dst, u32 size) {
    const u8* src8 = (const u8*)src;
    u8* dst8 = (u8*)dst;
    u8 srcMisalign = (u32)src8 & 3;
    u8 dstMisalign = (u32)dst8 & 3;

    if (srcMisalign == dstMisalign && (size & 0xF) == 0) {
        bcopyfast((const u32*)src, (u32*)dst, size);
    } else if (srcMisalign == dstMisalign && size >= 0x10) {
        if (srcMisalign != 0) {
            for (srcMisalign = 4 - srcMisalign; srcMisalign != 0; srcMisalign--) {
                *dst8++ = *src8++;
                size--;
            }
        }
        const u32* src32 = (const u32*)src8;
        u32* dst32 = (u32*)dst8;
        for (; size >= 4; size -= 4) {
            *dst32++ = *src32++;
        }
        if (size != 0) {
            src8 = (const u8*)src32;
            dst8 = (u8*)dst32;
            for (; size != 0; size--) {
                *dst8++ = *src8++;
            }
        }
    } else {
        for (; size != 0; size--) {
            *dst8++ = *src8++;
        }
    }
}

void fn_80041018(u8* addr, u32 nBytes); /* DCZeroRange */
extern "C" void fn_80041018(u8* addr, u32 nBytes); /* DCZeroRange */
extern "C" void fn_80027B18(void* ptr, u32 size) {
    u8* dst8 = (u8*)ptr;

    if ((size & 0x1F) == 0 && ((u32)ptr & 0x1F) == 0) {
        fn_80041018((u8*)ptr, size);
        return;
    }

    u8 misalign = (u32)dst8 & 3;
    if ((size & 0xF) == 0 && misalign == 0) {
        u32* dst32 = (u32*)ptr;
        for (size /= 16; size != 0; size--, dst32 += 4) {
            dst32[0] = 0;
            dst32[1] = 0;
            dst32[2] = 0;
            dst32[3] = 0;
        }
    } else if (size >= 0x10) {
        if (misalign != 0) {
            for (misalign = 4 - misalign; misalign != 0; misalign--) {
                *dst8++ = 0;
                size--;
            }
        }
        u32* dst32 = (u32*)dst8;
        for (; size >= 4; size -= 4) {
            *dst32++ = 0;
        }
        if (size != 0) {
            for (dst8 = (u8*)dst32; size != 0; size--) {
                *dst8++ = 0;
            }
        }
    } else {
        for (; size != 0; size--) {
            *dst8++ = 0;
        }
    }
}

extern f32 lbl_80539D3C[];          /* __float_huge */
extern const f32 lbl_8045CAB8[6];   /* 2^x polynomial */
extern const f32 lbl_8053B038;      /* 0.5f */
extern const f32 lbl_8053B048;      /* 0.0f */
extern const f32 lbl_8053B04C[2];   /* { 0.0f, 0.5f } */
extern const f32 lbl_8053B054[2];   /* { 1.0f, 0.70710677f } */
extern const f32 lbl_8053B05C;      /* 0.75f */
extern const f32 lbl_8053B060;      /* 0.25f */
extern "C" f32 fn_80027D8C(f32 x) {
    s32 whole;
    s32 index = 0;
    f32 frac;
    union {
        s32 i;
        f32 f;
    } scale;

    if (x >= 0.0f) {
        whole = (s32)(x - 0.5f);
    } else {
        whole = (s32)(0.5f + x);
    }
    scale.i = whole;
    x -= scale.i;
    if (scale.i > 128) {
        return lbl_80539D3C[0];
    }
    scale.i += 127;
    scale.i <<= 23;
    if (x < 0.0f) {
        index = 1;
    }
    frac = x + lbl_8053B04C[index];
    frac *= lbl_8045CAB8[0] + frac * (lbl_8045CAB8[1] + frac * (lbl_8045CAB8[2] + frac * (lbl_8045CAB8[3] + frac * (lbl_8045CAB8[4] + frac * lbl_8045CAB8[5]))));
    return scale.f * (0.75f * lbl_8053B054[index] + (0.25f + frac) * lbl_8053B054[index]);
}

#pragma cplusplus reset
s16 fn_80027E9C(s32 value) {
    s16 result;

    if (value <= -0x8000) {
        return -0x8000;
    }
    if (value >= 0x7FFF) {
        result = 0x7FFF;
    } else {
        result = value;
    }
    return result;
}

#pragma cplusplus on
extern "C" BOOL fn_80027EC4(JASCallbackMgr* self, JASCallbackFunc func, void* arg) {
    JASCriticalSection cs;

    for (int i = 0; i < 32; i++) {
        if (self->mCallbacks[i].mFunc == NULL) {
            self->mCallbacks[i].mFunc = func;
            self->mCallbacks[i].mArg = arg;
            return TRUE;
        }
    }
    return FALSE;
}

#pragma cplusplus on
extern "C" s32 fn_80027F60(JASCallbackMgr* self, JASCallbackFunc func, void* arg) {
    s32 count = 0;
    JASCriticalSection cs;

    for (int i = 0; i < 32; i++) {
        if (self->mCallbacks[i].mFunc == func && self->mCallbacks[i].mArg == arg) {
            self->mCallbacks[i].mFunc = 0;
            self->mCallbacks[i].mArg = 0;
            count++;
        }
    }
    return count;
}
#pragma cplusplus reset

#pragma cplusplus reset

void fn_80028070(JASCallbackMgr* self) {
    s32 i;

    for (i = 0; i < 32; i++) {
        if (self->mCallbacks[i].mFunc != 0) {
            if (self->mCallbacks[i].mFunc(self->mCallbacks[i].mArg) < 0) {
                self->mCallbacks[i].mFunc = 0;
                self->mCallbacks[i].mArg = 0;
            }
        }
    }
}

void fn_8002811C(JSUPtrList* list);
void fn_8002819C(JSUPtrList* list);
void fn_800280E8(void) {
    fn_8002811C(&lbl_8052E184);
    fn_8002819C(&lbl_8052E19C);
}

#pragma cplusplus on
extern "C" void fn_8002811C(JSUPtrList* list) {
    JASCriticalSection cs;
    JSUPtrLink* next;

    for (JSUPtrLink* link = list->mHead; link != NULL; link = next) {
        UnkCallbackLink_8002811C* callback = (UnkCallbackLink_8002811C*)link->mObject;
        next = link->mNext;
        callback->mFunc(callback->mArg);
        fn_80087298(list, link);
    }
}

#pragma cplusplus on
extern "C" void fn_8002819C(JSUPtrList* list) {
    JASCriticalSection cs;

    for (JSUPtrLink* link = list->mHead; link != NULL; link = link->mNext) {
        UnkCallbackLink_8002811C* callback = (UnkCallbackLink_8002811C*)link->mObject;
        callback->mFunc(callback->mArg);
    }
}
#pragma cplusplus reset

#pragma cplusplus reset

