/* Functions from 0x8002D78C to 0x8002E3D0, found by decomp-toolkit. */
#include "common.h"

typedef struct Handler {
    /* 0x00 */ void* vtable;
} Handler;

typedef struct HandlerTable {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x04;
    /* 0x008 */ Handler* handlers[240];
} HandlerTable; /* size = 0x3C8 */

typedef struct UnkStruct_8002E200 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u32 unk_0x08;
} UnkStruct_8002E200;

typedef struct UnkStruct_8002DCD0 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ u32 unk_0x14; /* offset of an UnkStruct_8002E200 */
} UnkStruct_8002DCD0;

extern u8 lbl_80491980[];
extern u8 lbl_80491994[];

void fn_80027B18(void* ptr, u32 size);
void* fn_8002DD34(UnkStruct_8002DCD0* self, s32 arg1);
void* fn_8002DF5C(UnkStruct_8002DCD0* self, s32 arg1);
u8* fn_8002E200(u8* base, u32 offset);
Handler* fn_8002E2F0(HandlerTable* self, s32 index);

void* fn_8002DCD0(UnkStruct_8002DCD0* self, s32 arg1) {
    UnkStruct_8002E200* header = (UnkStruct_8002E200*)fn_8002E200((u8*)self, self->unk_0x14);

    if (header->unk_0x08 == 1) {
        return fn_8002DF5C(self, arg1);
    }
    return fn_8002DD34(self, arg1);
}

u8* fn_8002E170(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E188(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1A0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1B8(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1D0(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E1E8(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

u8* fn_8002E200(u8* base, u32 offset) {
    if (offset == 0) {
        return NULL;
    }
    return base + offset;
}

HandlerTable* fn_8002E218(HandlerTable* self) {
    self->vtable = lbl_80491994;
    self->unk_0x04 = 0;
    self->vtable = lbl_80491980;
    fn_80027B18(self->handlers, sizeof(self->handlers));
    return self;
}

/* The original is C++: this is a virtual call, which C function pointers don't reproduce. */
#pragma cplusplus on
class IHandler {
public:
    /* 0x08 */ virtual void unk_0x08();
    /* 0x0C */ virtual s32 unk_0x0C(s32 arg1, s32 arg2, s32 arg3);
};

extern "C" s32 fn_8002E270(HandlerTable* self, s32 index, s32 arg2, s32 arg3, s32 arg4) {
    IHandler* handler = (IHandler*)fn_8002E2F0(self, index);

    if (handler == 0) {
        return 0;
    }
    return handler->unk_0x0C(arg2, arg3, arg4);
}
#pragma cplusplus reset

void fn_8002E2E0(HandlerTable* self, s32 index, Handler* handler) {
    self->handlers[index] = handler;
}

Handler* fn_8002E2F0(HandlerTable* self, s32 index) {
    if (index < 0) {
        return NULL;
    }
    if (index >= 240) {
        return NULL;
    }
    return self->handlers[index];
}

void dtor_80084580(void* ptr);

HandlerTable* fn_8002E368(HandlerTable* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_80491980;
        if (self != NULL) {
            self->vtable = lbl_80491994;
        }
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

s32 fn_8002E3C4(void) {
    return 'BSIC';
}

