/* Functions from 0x8003EE14 to 0x8003F504, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio code: JAUSoundObject, a set of sound handles tied to a position. */
/* The original is C++: virtual calls need a real class, C function pointers don't reproduce them. */
#pragma cplusplus on
typedef struct JKRHeap JKRHeap;
typedef struct JAISound JAISound;

typedef struct JAISoundHandle {
    JAISound* operator->() { return mSound; }

    /* 0x00 */ JAISound* mSound;
} JAISoundHandle; // size 0x4

typedef struct JAUSoundObject {
    s32 getNumHandles() const { return mNumHandles; }
    JAISoundHandle* getHandle(s32 index) { return &mHandles[index]; }

    /* 0x00 */ JAISoundHandle* mHandles;
    /* 0x04 */ u32 mNumHandles;
    /* 0x08 */ void* vtable;
    /* 0x0C */ u8 unk_0x0C;
    /* 0x10 */ u32 unk_0x10;
    /* 0x14 */ void* mPosition;
} JAUSoundObject; // size 0x18

extern "C" {
extern u8 lbl_804955B8[]; /* JAUSoundObject's vtable */

void fn_80025474(JAISoundHandle* self);
void fn_80025784(JAISound* self);
void* fn_8003B2D0(JAISoundHandle* self, s16 shouldDelete);
JAISoundHandle* fn_8003B320(JAISoundHandle* self);
void fn_80066F08(void* array, void* dtor);
void* fn_800671B0(void* block, void* ctor, void* dtor, u32 size, u32 count);
void* fn_80084514(u32 size, JKRHeap* heap, s32 alignment);
void dtor_80084580(void* ptr);
JAUSoundObject* fn_8003EE34(JAUSoundObject* self, void* position, u8 numHandles, JKRHeap* heap);
JAUSoundObject* dtor_8003EEE0(JAUSoundObject* self, s16 shouldDelete);
void fn_8003EF58(JAUSoundObject* self);
}

class JAISoundHandles {
public:
    /* 0x00 */ JAISoundHandle* mHandles;
    /* 0x04 */ u32 mNumHandles;
};

class IJAUSoundObject : public JAISoundHandles {
public:
    /* 0x08 */ virtual void process();
    /* 0x0C */ virtual void dispose();
    /* 0x10 */ virtual bool stopOK(JAISoundHandle* handle);
};

class JAISoundID {
public:
    /* 0x00 */ u32 mId;
};

extern "C" void fn_800256C8(JAISound* self, u32 fadeCount);

struct JAISound {
    void stop(u32 fadeCount) { fn_800256C8(this, fadeCount); }
    void updateLifeTime(u32 lifeTime) {
        if (mLifeTime < lifeTime) {
            mLifeTime = lifeTime;
        }
    }
    void setLifeTime(u32 lifeTime) {
        mLifeTime = lifeTime;
        unk_0x1D_7 = 1;
        unk_0x1D_6 = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ u32 mLifeTime;
    /* 0x14 */ u8 unk_0x14[0x4];
    /* 0x18 */ JAISoundID mSoundID;
    /* 0x1C */ u8 unk_0x1C;
    /* 0x1D */ u8 unk_0x1D_7 : 1;
    /* 0x1D */ u8 unk_0x1D_6 : 1;
    /* 0x1D */ u8 unk_0x1D_0 : 6;
};

class JAISoundInfo;
extern "C" JAISoundInfo* lbl_8053A294; /* JAISoundInfo's global instance */

class JAISoundInfo {
public:
    static JAISoundInfo* getInstance() { return lbl_8053A294; }

    /* 0x08 */ virtual s32 getSoundType(JAISoundID id);
    /* 0x0C */ virtual s32 getCategory(JAISoundID id);
    /* 0x10 */ virtual u32 getPriority(JAISoundID id);
};

class JAISeMgr;

extern "C" {
extern JAISeMgr* lbl_8053A29C; /* JAISeMgr's global instance */

bool fn_80023750(JAISeMgr* self, JAISoundID id, JAISoundHandle* handle, const void* position);
}

class JAISoundStarter {
public:
    /* 0x08 */ virtual ~JAISoundStarter();
    /* 0x0C */ virtual bool startSound(JAISoundID id, JAISoundHandle* handle, const void* position);
};

extern "C" {
extern JAISoundStarter* lbl_8053A2A0; /* JAISoundStarter's global instance */

JAISoundHandle* fn_80026060(JAUSoundObject* self, JAISoundID id);
void fn_80026100(JAUSoundObject* self, const void* position);
void fn_8003F00C(JAUSoundObject* self);
JAISoundHandle* fn_8003F03C(JAUSoundObject* self, JAISoundID id);
JAISoundHandle* fn_8003F110(JAUSoundObject* self, JAISoundID id, u8 index);
JAISoundHandle* fn_8003F3C8(JAUSoundObject* self, JAISoundID id);
JAISoundHandle* fn_8003F4A8(JAUSoundObject* self);
}

static inline void JAISoundHandles_ct(JAUSoundObject* self, JAISoundHandle* handles, s32 numHandles) {
    self->mHandles = handles;
    self->mNumHandles = numHandles;
}

JAUSoundObject* fn_8003EE34(JAUSoundObject* self, void* position, u8 numHandles, JKRHeap* heap) {
    /* new (heap, 0) JAISoundHandle[numHandles] */
    u32 count = numHandles;
    void* block = fn_80084514(count * sizeof(JAISoundHandle) + 0x10, heap, 0);

    JAISoundHandles_ct(self,
                       (JAISoundHandle*)fn_800671B0(block, (void*)fn_8003B320, (void*)fn_8003B2D0,
                                                    sizeof(JAISoundHandle), count),
                       numHandles);
    self->vtable = lbl_804955B8;
    self->unk_0x10 = 0;
    self->mPosition = position;
    self->unk_0x0C = 1;
    return self;
}

JAUSoundObject* dtor_8003EEE0(JAUSoundObject* self, s16 shouldDelete) {
    if (self != 0) {
        self->vtable = lbl_804955B8;
        ((IJAUSoundObject*)self)->dispose();
        fn_80066F08(self->mHandles, (void*)fn_8003B2D0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003EF58(JAUSoundObject* self) {
    u32 i;

    for (i = 0; i < self->mNumHandles; i++) {
        if (self->mHandles[i].mSound != 0) {
            if (((IJAUSoundObject*)self)->stopOK(&self->mHandles[i])) {
                fn_80025784(self->mHandles[i].mSound);
            } else {
                fn_80025474(&self->mHandles[i]);
            }
        }
    }
    self->unk_0x0C = 0;
}

#pragma cplusplus on
extern "C" bool fn_8003F004(JAUSoundObject* self, JAISoundHandle* handle) {
    return true;
}

#pragma cplusplus on
extern "C" void fn_8003F00C(JAUSoundObject* self) {
    if (self->unk_0x0C) {
        fn_80026100(self, self->mPosition);
    }
}

#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F03C(JAUSoundObject* self, JAISoundID id) {
    if (!self->unk_0x0C) {
        return 0;
    }

    JAISoundStarter* starter = lbl_8053A2A0;
    JAISoundHandle* handle = fn_80026060(self, id);
    if (handle == 0) {
        handle = fn_8003F4A8(self);
    }
    if (handle == 0) {
        handle = fn_8003F3C8(self, id);
    }
    if (handle != 0) {
        starter->startSound(id, handle, self->mPosition);
    }
    return handle;
}

#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F110(JAUSoundObject* self, JAISoundID id, u8 index) {
    if (!self->unk_0x0C) {
        return 0;
    }

    JAISoundHandle* handle = &self->mHandles[index];
    lbl_8053A2A0->startSound(id, handle, self->mPosition);
    return handle;
}

#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F184(JAUSoundObject* self, JAISoundID id) {
    if (!self->unk_0x0C) {
        return 0;
    }

    JAISeMgr* seMgr = lbl_8053A29C;
    JAISoundHandle* handle = fn_80026060(self, id);
    if (handle != 0) {
        (*handle)->updateLifeTime(1);
    } else {
        handle = fn_8003F4A8(self);
        if (handle == 0) {
            handle = fn_8003F3C8(self, id);
        }
        if (handle != 0) {
            fn_80023750(seMgr, id, handle, self->mPosition);
            if (handle->mSound != 0) {
                (*handle)->setLifeTime(1);
            }
        }
    }
    return handle;
}

#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F290(JAUSoundObject* self, JAISoundID id, u8 index) {
    if (!self->unk_0x0C) {
        return 0;
    }

    JAISeMgr* seMgr = lbl_8053A29C;
    JAISoundHandle* playing = fn_80026060(self, id);
    if (playing != 0) {
        playing->mSound->updateLifeTime(1);
        return playing;
    }

    JAISoundHandle* handle = &self->mHandles[index];
    fn_80023750(seMgr, id, handle, self->mPosition);
    if (handle->mSound != 0) {
        handle->mSound->setLifeTime(1);
    }
    return handle;
}
#pragma cplusplus on
extern "C" void fn_8003F37C(JAUSoundObject* self, JAISoundID id, u32 fadeCount) {
    JAISoundHandle* handle = fn_80026060(self, id);
    if (handle != 0) {
        (*handle)->stop(fadeCount);
    }
}
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F3C8(JAUSoundObject* self, JAISoundID id) {
    u32 lowestPriority = 0xFFFF;
    JAISoundHandle* lowestHandle = 0;
    JAISoundInfo* soundInfo = JAISoundInfo::getInstance();

    for (s32 i = 0; i < self->getNumHandles(); i++) {
        if (!(self->unk_0x10 & (1 << i))) {
            JAISoundHandle* handle = self->getHandle(i);
            u32 priority = soundInfo->getPriority((*handle)->mSoundID);
            if (priority < lowestPriority) {
                lowestPriority = priority;
                lowestHandle = handle;
            }
        }
    }

    if (soundInfo->getPriority(id) >= lowestPriority) {
        return lowestHandle;
    }
    return 0;
}

#pragma cplusplus on
extern "C" JAISoundHandle* fn_8003F4A8(JAUSoundObject* self) {
    for (s32 i = 0; i < self->getNumHandles(); i++) {
        if (!(self->unk_0x10 & (1 << i))) {
            JAISoundHandle* handle = self->getHandle(i);
            if (handle->mSound == 0) {
                return handle;
            }
        }
    }
    return 0;
}
#pragma cplusplus reset

#pragma cplusplus reset
#pragma use_lmw_stmw reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset

#pragma cplusplus reset
