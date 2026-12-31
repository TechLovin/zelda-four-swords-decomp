/* Functions from 0x801F8448 to 0x801F8544, found by decomp-toolkit. */
#include "common.h"

typedef struct ListNode {
    /* 0x000 */ u8 unk_0x0[0x15C];
    /* 0x15C */ struct ListNode* mPrev;
    /* 0x160 */ struct ListNode* mNext;
    /* 0x164 */ u8 unk_0x164;
    /* 0x165 */ u8 unk_0x165;
} ListNode;

typedef struct ListOwner {
    /* 0x0000 */ u8 unk_0x0[0x2018];
    /* 0x2018 */ ListNode* mHead;
} ListOwner;

