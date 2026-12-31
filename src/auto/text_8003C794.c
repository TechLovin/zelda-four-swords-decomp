/* Functions from 0x8003C794 to 0x8003D264, found by decomp-toolkit. */
#include "common.h"

/* JSystem's JAudio2. */
typedef struct JASGenericMemPool {
    /* 0x00 */ u8 unk_0x0[0x10];
} JASGenericMemPool; // size 0x10

typedef struct UnkVirtual_8003CF84 UnkVirtual_8003CF84;

typedef struct UnkVirtual_8003CF84_VTable {
    /* 0x00 */ void* unk_0x0[2];
    /* 0x08 */ void* (*dtor)(UnkVirtual_8003CF84* self, s16 shouldDelete);
} UnkVirtual_8003CF84_VTable;

struct UnkVirtual_8003CF84 {
    /* 0x00 */ UnkVirtual_8003CF84_VTable* vtbl;
};

typedef struct UnkStruct_8003CE04 {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ void* unk_0x18[1]; /* length unknown */
} UnkStruct_8003CE04;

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

s32 fn_8003C7EC(void **arg0) {
    return M2C_FIELD(*arg0, s32 *, 4);
}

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

void fn_8003CF84(void* self, UnkVirtual_8003CF84* obj) {
    if (obj != NULL) {
        obj->vtbl->dtor(obj, 1);
    }
}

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
