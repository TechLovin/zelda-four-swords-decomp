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
inline void* operator new(u32 size, void* ptr) { return ptr; }

/* the vtables belong to other files, so the constructors store them by hand */
struct UnkAudienceBase {
    UnkAudienceBase() { vtable = lbl_804916A0; }

    /* 0x00 */ void* vtable;
};

struct UnkAudienceParam : public UnkAudienceBase {
    UnkAudienceParam() {
        vtable = lbl_80495450;
        unk_0x4 = 7000.0f;
        unk_0x8 = 800.0f;
        unk_0xC = 0.005f;
        unk_0x14 = 8000.0f;
        unk_0x10 = -4000.0f;
        unk_0x28 = 0.1f;
        unk_0x24 = 0.0f;
        unk_0x18 = 1.0f;
        unk_0x1C = 0.8f;
        unk_0x20 = 0.0f;
        unk_0x2C = 0.5f;
        unk_0x38 = 0xFF;
        unk_0x30 = 3000.0f;
        unk_0x34 = 1.5f;
        calc();
    }

    void calc() {
        unk_0x3C = (unk_0x20 - unk_0x1C) / unk_0x10;
        unk_0x40 = (unk_0x18 - unk_0x1C) / unk_0x14;
        unk_0x44 = (unk_0xC - 1.0f) / (unk_0x4 - unk_0x8);
        unk_0x48 = unk_0x38 / (unk_0x4 - unk_0x8);
        unk_0x4C = (unk_0x28 - unk_0x24) / (unk_0x4 - unk_0x8);
    }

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

typedef struct AudibleChannel {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ Vec3f mRelPos;
    /* 0x20 */ f32 mDistance;
} AudibleChannel;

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
    return self->unk_0x48 * (distance - self->unk_0x8);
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
u32 fn_8003CE20(UnkAudience* self, UnkStruct_8003CE04* audible) {
    u32 priorities[1];
    AudibleChannel* channel;
    u32 minPriority;
    s32 i;

    if (!audible->mCalcPriority) {
        for (i = 0; i < self->mNumPlayers; i++) {
            channel = audible->unk_0x18[i];
            if (channel != NULL) {
                fn_80046E84(self->mMics[i].mViewMtx, &audible->mPos, &channel->mRelPos);
                channel->mDistance = fn_80047090(&channel->mRelPos);
            }
        }
        return 0;
    }

    minPriority = -1;
    for (i = 0; i < self->mNumPlayers; i++) {
        channel = audible->unk_0x18[i];
        if (channel != NULL) {
            fn_80046E84(self->mMics[i].mViewMtx, &audible->mPos, &channel->mRelPos);
            channel->mDistance = fn_80047090(&channel->mRelPos);
            priorities[i] = UnkAudienceParam_calcPriority(&self->mParam, channel->mDistance, audible->unk_0x10_7 != 0);
            if (priorities[i] < minPriority) {
                minPriority = priorities[i];
            }
        }
    }
    return minPriority;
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
