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
extern "C" void fn_80027770(const s16* __restrict s1, const s16* __restrict s2, s16* __restrict dst, u32 n) {
    for (; n != 0; n--) {
        *dst++ = *((s16*)s1)++;
        *dst++ = *((s16*)s2)++;
    }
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

