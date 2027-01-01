/* Functions from 0x8003C794 to 0x8003D264, found by decomp-toolkit. */
#include "common.h"

/* JAUStreamFileTable: a "bsft" block listing the stream file paths by offset */
typedef struct UnkStreamFileTableData {
    /* 0x0 */ u8 magic[4];
    /* 0x4 */ s32 count;
    /* 0x8 */ u32 offsets[1];
} UnkStreamFileTableData;

#pragma cplusplus on
struct UnkStreamFileTable {
    const char* getFilePath(int index) const {
        if (data == 0) {
            return 0;
        }
        return (const char*)data + ((const u32*)data)[index + 2]; /* the offsets follow magic and count */
    }

    /* 0x0 */ UnkStreamFileTableData* data;
};

struct UnkStreamFileMgr {
    /* 0x0 */ void* vtable;
    /* 0x4 */ UnkStreamFileTable table;
};
#pragma cplusplus reset

typedef struct UnkSoundID {
    /* 0x0 */ u8 section;
    /* 0x1 */ u8 group;
    /* 0x2 */ u16 index;
} UnkSoundID;

extern void* lbl_804916A0[];
extern void* lbl_80495450[];

#pragma cplusplus on
struct UnkAudienceParam {
    void calc() {
        unk_0x3C = (unk_0x20 - unk_0x1C) / unk_0x10;
        unk_0x40 = (unk_0x18 - unk_0x1C) / unk_0x14;
        unk_0x44 = (unk_0xC - 1.0f) / (unk_0x4 - unk_0x8);
        unk_0x48 = unk_0x38 / (unk_0x4 - unk_0x8);
        unk_0x4C = (unk_0x28 - unk_0x24) / (unk_0x4 - unk_0x8);
    }

    /* 0x00 */ void* vtable;
    /* 0x04 */ f32 unk_0x4;
    /* 0x08 */ f32 unk_0x8;
    /* 0x0C */ f32 unk_0xC;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ f32 unk_0x18;
    /* 0x1C */ f32 unk_0x1C;
    /* 0x20 */ f32 unk_0x20;
    /* 0x24 */ f32 unk_0x24;
    /* 0x28 */ f32 unk_0x28;
    /* 0x2C */ f32 unk_0x2C;
    /* 0x30 */ f32 unk_0x30;
    /* 0x34 */ f32 unk_0x34;
    /* 0x38 */ u32 unk_0x38;
    /* 0x3C */ f32 unk_0x3C;
    /* 0x40 */ f32 unk_0x40;
    /* 0x44 */ f32 unk_0x44;
    /* 0x48 */ f32 unk_0x48;
    /* 0x4C */ f32 unk_0x4C;
};
#pragma cplusplus reset
typedef struct UnkAudienceParam UnkAudienceParam;

/* JSystem's JAudio2. */
typedef struct JASGenericMemPool {
    /* 0x00 */ u8 unk_0x0[0x10];
} JASGenericMemPool; // size 0x10

#pragma cplusplus on
class UnkClass_8003CF84 {
public:
    /* 0x08 */ virtual ~UnkClass_8003CF84();
};
#pragma cplusplus reset

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef f32 Mtx[3][4];

typedef struct JASSoundParams {
    /* 0x00 */ f32 mVolume;
    /* 0x04 */ f32 mFxMix;
    /* 0x08 */ f32 mPitch;
    /* 0x0C */ f32 mPan;
    /* 0x10 */ f32 mDolby;
} JASSoundParams; // size 0x14

typedef struct AudibleChannel {
    /* 0x00 */ JASSoundParams mParams;
    /* 0x14 */ Vec3f mRelPos;
    /* 0x20 */ f32 mDistance;
} AudibleChannel; // size 0x24

/* JAIAudible */
typedef struct UnkStruct_8003CE04 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ u8 unk_0x10_0 : 4;
    /* 0x10 */ u8 mCalcPriority : 1;
    /* 0x10 */ u8 mCalcVolume : 1;
    /* 0x10 */ u8 mCalcFxMix : 1;
    /* 0x10 */ u8 unk_0x10_7 : 1; /* too far away: lowest priority */
    /* 0x11 */ u8 unk_0x11[7];
    /* 0x18 */ AudibleChannel* unk_0x18[1]; /* length unknown */
} UnkStruct_8003CE04;

typedef struct JAIAudible JAIAudible; /* its base class */

static inline AudibleChannel* UnkAudible_getChannel(UnkStruct_8003CE04* self, s32 index) {
    return self->unk_0x18[index];
}

typedef struct UnkAudienceMic {
    /* 0x00 */ Mtx mViewMtx;
} UnkAudienceMic; // size 0x30

typedef struct UnkAudience {
    /* 0x00 */ UnkAudienceParam mParam;
    /* 0x50 */ s32 mNumPlayers;
    /* 0x54 */ UnkAudienceMic mMics[1]; /* length unknown */
} UnkAudience;

void fn_80046E84(const Mtx m, const Vec3f* src, Vec3f* dst); /* PSMTXMultVec */
f32 fn_80047090(const Vec3f* vec);                           /* PSVECMag */
u32 fn_80067334(f64 value);                                  /* __cvt_fp2unsigned */

static inline u32 UnkAudienceParam_calcPriority(const UnkAudienceParam* self, f32 distance, u32 dropWhenFar) {
    if (distance > self->unk_0x4) {
        if (dropWhenFar) {
            return -1;
        }
        return self->unk_0x38;
    }
    if (distance < self->unk_0x8) {
        return 0;
    }
    return fn_80067334(self->unk_0x48 * (distance - self->unk_0x8));
}

extern void* lbl_80495450[];
extern void* lbl_80495480[];
extern void* lbl_804954F8[];
extern void* lbl_80495518[];
extern void* lbl_8049552C[];
extern JASGenericMemPool lbl_804B21DC;

void* fn_80021D60(void* self, s16 shouldDelete);
void* fn_80027654(void* self, s16 flag);
void fn_80028AD8(JASGenericMemPool* self, void* ptr, u32 size); /* JASGenericMemPool::free */

#pragma cplusplus on
struct JAISoundID {
    /* 0x0 */ u32 mId;
};

/* JAUAudibleParam */
struct UnkAudibleParam {
    UnkAudibleParam() {}
    UnkAudibleParam(u16 flags) {
        mHalf.mFlags = flags;
        mHalf.unk_0x2 = 0xFFFF;
    }

    union {
        struct {
            /* 0x0 */ u16 mFlags;
            /* 0x2 */ u16 unk_0x2;
        } mHalf;
        /* 0x0 */ u32 mRaw;
    };
};

/* JAUSoundInfo */
class UnkSoundInfo {
public:
    /* 0x08 */ virtual u16 getAudibleSw(JAISoundID id) = 0;
};

/* JAUAudible<1> */
struct UnkAudible {
    void setParam(UnkAudibleParam param) { mParam.mRaw = param.mRaw; }

    /* 0x00 */ void* vtable;
    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ UnkAudibleParam mParam;
    /* 0x14 */ u8 unk_0x14[4];
    /* 0x18 */ AudibleChannel* mChannels[1]; /* NULL: the player doesn't hear it */
    /* 0x1C */ AudibleChannel mChannelData[1];
}; // size 0x40

extern "C" {
extern void* lbl_80491880[];
extern UnkSoundInfo* lbl_8053A28C; /* JASGlobalInstance<JAUSoundInfo>::sInstance */

void* fn_80028A8C(JASGenericMemPool* self, u32 size);                         /* JASGenericMemPool::alloc */
void fn_8003B0B0(JASSoundParams* self);                                       /* JASSoundParams::JASSoundParams */
void* fn_80066FFC(void* array, void* ctor, void* dtor, u32 size, u32 count); /* __construct_array */
}

static inline void JASSoundParams_init(JASSoundParams* self) {
    self->mVolume = 1.0f;
    self->mPitch = 1.0f;
    self->mFxMix = 0.0f;
    self->mPan = 0.5f;
    self->mDolby = 0.0f;
}

static inline void UnkAudibleBase_ct(UnkAudible* self, const Vec3f* pos, u32 dropMask) {
    self->vtable = lbl_80491880;
    self->vtable = lbl_80495518;
    fn_80066FFC(self->mChannelData, (void*)fn_8003B0B0, 0, sizeof(AudibleChannel), 1);
    self->mParam.mRaw = 0xFFFFFFFF;
    self->mPos.x = pos->x;
    self->mPos.y = pos->y;
    self->mPos.z = pos->z;
    for (int i = 0; i < 1; i++) {
        if (!(dropMask & (1 << i))) {
            JASSoundParams_init(&self->mChannelData[i].mParams);
            self->mChannels[i] = &self->mChannelData[i];
        } else {
            self->mChannels[i] = 0;
        }
    }
}

static inline void UnkAudible_ct(UnkAudible* self, const Vec3f* pos, u32 dropMask) {
    UnkAudibleBase_ct(self, pos, dropMask);
    self->vtable = lbl_8049552C;
}

extern "C" {
extern f32 lbl_8053B2C8; /* 0.0f */
extern f32 lbl_8053B2CC; /* 1.0f */
extern f32 lbl_8053B2D4; /* 0.5f */
}

static inline void JASSoundParams_reset(JASSoundParams* self) {
    self->mVolume = lbl_8053B2CC;
    self->mPitch = lbl_8053B2CC;
    self->mFxMix = lbl_8053B2C8;
    self->mPan = lbl_8053B2D4;
    self->mDolby = lbl_8053B2C8;
}

struct UnkAudibleVtbl {
    UnkAudibleVtbl() { vtable = lbl_80491880; }

    /* 0x0 */ void* vtable;
};

/* JAUAudible<1> */
struct UnkAudibleChannels : public UnkAudibleVtbl {
    UnkAudibleChannels(const Vec3f& pos, u32 dropMask) {
        vtable = lbl_80495518;
        init(this, pos, dropMask);
    }

    static void init(void* ptr, const Vec3f& pos, u32 dropMask) {
        UnkAudibleChannels* self = (UnkAudibleChannels*)ptr;
        fn_80066FFC(self->mChannelData, (void*)fn_8003B0B0, 0, sizeof(AudibleChannel), 1);
        self->mParam.mRaw = 0xFFFFFFFF;
        self->mPos.x = pos.x;
        self->mPos.y = pos.y;
        self->mPos.z = pos.z;
        for (int i = 0; i < 1; i++) {
            if (!(dropMask & (1 << i))) {
                JASSoundParams_reset(&self->mChannelData[i].mParams);
                self->mChannels[i] = &self->mChannelData[i];
            } else {
                self->mChannels[i] = 0;
            }
        }
    }

    void setParam(UnkAudibleParam param) { mParam.mRaw = param.mRaw; }

    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ UnkAudibleParam mParam;
    /* 0x14 */ u8 unk_0x14[4];
    /* 0x18 */ AudibleChannel* mChannels[1]; /* NULL: the player doesn't hear it */
    /* 0x1C */ AudibleChannel mChannelData[1];
}; // size 0x40

struct UnkPooledAudible : public UnkAudibleChannels {
    UnkPooledAudible(const Vec3f& pos, u32 dropMask) : UnkAudibleChannels(pos, dropMask) { vtable = lbl_8049552C; }

    void* operator new(unsigned long size) { return fn_80028A8C(&lbl_804B21DC, size); }
}; // size 0x40
#pragma cplusplus reset

#pragma cplusplus on
struct JAUVec3 {
    JAUVec3() {}
    void set(const Vec3f& other) {
        f32 otherX = other.x;
        f32 otherY = other.y;
        f32 otherZ = other.z;
        x = otherX;
        y = otherY;
        z = otherZ;
    }
    void set(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct JAUChannelParams {
    JAUChannelParams();
    void init() {
        mVolume = 1.0f;
        mPitch = 1.0f;
        mFxMix = 0.0f;
        mPan = 0.5f;
        mDolby = 0.0f;
    }

    f32 mVolume;
    f32 mFxMix;
    f32 mPitch;
    f32 mPan;
    f32 mDolby;
};

struct JAUChannel {
    JAUChannel();

    JAUChannelParams mParams;
    Vec3f mRelPos;
    f32 mDistance;
};

class JAUAudibleBase {
public:
    JAUAudibleBase() {}
    virtual ~JAUAudibleBase();
};

class JAUAudibleChannels : public JAUAudibleBase {
public:
    JAUAudibleChannels(const Vec3f& pos, u32 dropMask) {
        mParam.mRaw = 0xFFFFFFFF;
        mPos.set(pos);
        for (int i = 0; i < 1; i++) {
            if (!(dropMask & (1 << i))) {
                mChannelData[i].mParams.init();
                mChannels[i] = &mChannelData[i];
            } else {
                mChannels[i] = 0;
            }
        }
    }
    virtual ~JAUAudibleChannels();
    JAUChannel* getChannel(int index) { return mChannels[index]; }
    void setParam(UnkAudibleParam param) { mParam.mRaw = param.mRaw; }

    JAUVec3 mPos;
    UnkAudibleParam mParam;
    u8 unk_0x14[4];
    JAUChannel* mChannels[1];
    JAUChannel mChannelData[1];
};

class JAUPooledAudible : public JAUAudibleChannels {
public:
    JAUPooledAudible(const Vec3f& pos, u32 dropMask) : JAUAudibleChannels(pos, dropMask) {}
    virtual ~JAUPooledAudible();
    void* operator new(unsigned long size) { return fn_80028A8C(&lbl_804B21DC, size); }
};
#pragma cplusplus reset

void fn_8003C794(s32 *arg0) {
    *arg0 = 0;
}

#pragma cplusplus on
extern "C" void fn_8003C7A0(UnkStreamFileTable* self, UnkStreamFileTableData* data) {
    if (data == 0) {
        self->data = 0;
        return;
    }
    if (data->magic[0] == 'b' && data->magic[1] == 's' && data->magic[2] == 'f' && data->magic[3] == 't') {
        self->data = data;
    }
}
#pragma cplusplus reset
s32 fn_8003C7EC(void **arg0) {
    return M2C_FIELD(*arg0, s32 *, 4);
}

#pragma cplusplus on
extern "C" s32 fn_8004810C(const char* path); /* DVDConvertPathToEntrynum */

extern "C" const char* fn_8003C7F8(UnkStreamFileTable* self, int index) {
    return self->getFilePath(index);
}

extern "C" s32 fn_8003C820(UnkStreamFileMgr* self, UnkSoundID id) {
    const char* path = self->table.getFilePath(id.index);
    if (path == 0) {
        return -1;
    }
    return fn_8004810C(path);
}
#pragma cplusplus reset
extern void* lbl_804954C8[];
void* fn_80026FD8(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8003C878(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_804954C8;
        fn_80026FD8(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003C8D8(UnkAudienceParam* self) {
    self->unk_0x3C = (self->unk_0x20 - self->unk_0x1C) / self->unk_0x10;
    self->unk_0x40 = (self->unk_0x18 - self->unk_0x1C) / self->unk_0x14;
    self->unk_0x44 = (self->unk_0xC - 1.0f) / (self->unk_0x4 - self->unk_0x8);
    self->unk_0x48 = self->unk_0x38 / (self->unk_0x4 - self->unk_0x8);
    self->unk_0x4C = (self->unk_0x28 - self->unk_0x24) / (self->unk_0x4 - self->unk_0x8);
}

extern void* lbl_804916A0[];
#pragma cplusplus on
extern "C" UnkAudienceParam* fn_8003C984(UnkAudienceParam* self) {
    self->vtable = lbl_804916A0;
    self->vtable = lbl_80495450;
    self->unk_0x4 = 7000.0f;
    self->unk_0x8 = 800.0f;
    self->unk_0xC = 0.005f;
    self->unk_0x14 = 8000.0f;
    self->unk_0x10 = -4000.0f;
    self->unk_0x28 = 0.1f;
    self->unk_0x24 = 0.0f;
    self->unk_0x18 = 1.0f;
    self->unk_0x1C = 0.8f;
    self->unk_0x20 = 0.0f;
    self->unk_0x2C = 0.5f;
    self->unk_0x38 = 0xFF;
    self->unk_0x30 = 3000.0f;
    self->unk_0x34 = 1.5f;
    self->calc();
    return self;
}
#pragma cplusplus reset
extern void* lbl_804954D8[];
void* fn_8003CAB0(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_804954D8;
        if (self != NULL) {
            *self = lbl_804954F8;
            if (self != NULL) {
                *self = lbl_80495480;
                if (self != NULL) {
                    *self = lbl_80495450;
                    fn_80021D60(self, 0);
                }
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void* fn_8003CB40(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_804954F8;
        if (self != NULL) {
            *self = lbl_80495480;
            if (self != NULL) {
                *self = lbl_80495450;
                fn_80021D60(self, 0);
            }
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8003CBC0(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x50);
}

void* fn_8003CE04(UnkStruct_8003CE04* self, s32 index) {
    if (self->unk_0x18[index] == NULL) {
        return NULL;
    }
    return self->unk_0x18[index];
}

#pragma use_lmw_stmw on
/* JAIAudience::calcPriority */
u32 fn_8003CE20(UnkAudience* self, JAIAudible* base) {
    UnkStruct_8003CE04* audible = (UnkStruct_8003CE04*)base;

    if (!audible->mCalcPriority) {
        s32 i;
        for (i = 0; i < self->mNumPlayers; i++) {
            AudibleChannel* channel = UnkAudible_getChannel(audible, i);
            if (channel != NULL) {
                fn_80046E84(self->mMics[i].mViewMtx, &audible->mPos, &channel->mRelPos);
                channel->mDistance = fn_80047090(&channel->mRelPos);
            }
        }
        return 0;
    } else {
        u32 priorities[1];
        u32 minPriority = -1;
        s32 i;
        for (i = 0; i < self->mNumPlayers; i++) {
            AudibleChannel* channel = UnkAudible_getChannel(audible, i);
            if (channel != NULL) {
                fn_80046E84(self->mMics[i].mViewMtx, &audible->mPos, &channel->mRelPos);
                channel->mDistance = fn_80047090(&channel->mRelPos);
                priorities[i] =
                    UnkAudienceParam_calcPriority(&self->mParam, channel->mDistance, audible->unk_0x10_7 != 0);
                if (priorities[i] < minPriority) {
                    minPriority = priorities[i];
                }
            }
        }
        return minPriority;
    }
}
#pragma use_lmw_stmw reset

#pragma cplusplus on
extern "C" void fn_8003CF84(void* self, UnkClass_8003CF84* obj) {
    delete obj;
}
#pragma cplusplus reset
void* fn_8003CFC0(void** self, s16 shouldDelete) {
    if (self != NULL) {
        *self = lbl_8049552C;
        if (self != NULL) {
            *self = lbl_80495518;
            fn_80027654(self, 0);
        }
        if (shouldDelete > 0) {
            fn_80028AD8(&lbl_804B21DC, self, 0x40);
        }
    }
    return self;
}

#pragma cplusplus on
#pragma use_lmw_stmw on
extern "C" JAUAudibleChannels* fn_8003D03C(UnkAudience* self, const Vec3f& pos, JAISoundID id, const Vec3f* velocity, u32 dropMask) {
    dropMask |= ~((1 << self->mNumPlayers) - 1);
    if (dropMask == 0xFFFFFFFF) {
        return 0;
    }
    JAUPooledAudible* audible = new JAUPooledAudible(pos, dropMask);
    if (audible == 0) {
        return 0;
    }
    for (int i = 0; i < self->mNumPlayers; i++) {
        JAUChannel* channel = audible->getChannel(i);
        if (channel != 0) {
            fn_80046E84(self->mMics[i].mViewMtx, (Vec3f*)&audible->mPos, &channel->mRelPos);
            channel->mDistance = fn_80047090(&channel->mRelPos);
        }
    }
    UnkSoundInfo* soundInfo = lbl_8053A28C;
    if (soundInfo != 0) {
        UnkAudibleParam param(soundInfo->getAudibleSw(id));
        audible->setParam(param);
    }
    return audible;
}
#pragma use_lmw_stmw reset
#pragma cplusplus reset

extern void* lbl_80495518[];
void* fn_80027654(void* self, s16 flag);
void dtor_80084580(void* ptr);
void* fn_8003D200(void** self, s16 flag) {
    if (self != NULL) {
        *self = lbl_80495518;
        fn_80027654(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8003D260(void) {

}
