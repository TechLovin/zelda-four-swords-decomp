/* Functions from 0x8002C308 to 0x8002C4CC, found by decomp-toolkit. */
#include "common.h"

typedef struct QueueEntry {
    /* 0x0 */ u32 unk_0x0;
    /* 0x4 */ u32 unk_0x4;
} QueueEntry;

typedef struct Queue {
    /* 0x000 */ QueueEntry entries[32];
} Queue; // size 0x100

static Queue lbl_804B2550;
static Queue lbl_804B2650;
static Queue lbl_804B2750;
extern u16 lbl_80539BD0;
extern u32 lbl_80539BD4;

BOOL fn_80027EC4(Queue* queue, u32 arg1, u32 arg2);
int fn_80027F60(Queue* queue, u32 arg1, u32 arg2);

void fn_8002CE2C(void);
void fn_8002C308(void) {
    fn_8002CE2C();
}

u16 fn_8002C328(void) {
    return lbl_80539BD0;
}

void fn_8002CE58(void);
void fn_8002C330(void) {
    fn_8002CE58();
}

void fn_8002C350(u32 arg0) {
    lbl_80539BD4 = arg0;
}

s32 fn_8002C358(void) {
    return lbl_80539BD4;
}

int fn_8002C360(u32 arg0, u32 arg1) {
    int count;

    count = fn_80027F60(&lbl_804B2550, arg0, arg1);
    count += fn_80027F60(&lbl_804B2650, arg0, arg1);
    count += fn_80027F60(&lbl_804B2750, arg0, arg1);
    return count;
}

BOOL fn_8002C3EC(u32 arg0, u32 arg1) {
    return fn_80027EC4(&lbl_804B2550, arg0, arg1);
}

BOOL fn_8002C420(u32 arg0, u32 arg1) {
    return fn_80027EC4(&lbl_804B2650, arg0, arg1);
}

void fn_80028070(Queue* queue);
void fn_8002C454(void) {
    fn_80028070(&lbl_804B2650);
}

void fn_8002C47C(void) {
    fn_80028070(&lbl_804B2550);
}

void fn_8002C4A4(void) {
    fn_80028070(&lbl_804B2750);
}

