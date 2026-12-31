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

BOOL fn_801F8448(ListOwner* self, ListNode* node) {
    u8 removed = FALSE;

    if (node->mPrev != NULL) {
        node->mPrev->mNext = node->mNext;
        if (node->mNext != NULL) {
            node->mNext->mPrev = node->mPrev;
        }
        removed = TRUE;
    } else if (node == self->mHead) {
        self->mHead = node->mNext;
        if (self->mHead != NULL) {
            self->mHead->mPrev = NULL;
        }
        removed = TRUE;
    }

    if (removed) {
        node->mPrev = NULL;
        node->mNext = NULL;
    }
    return removed;
}

BOOL fn_801F84C4(ListOwner* self, ListNode* node) {
    u8 added = FALSE;

    if (self->mHead != NULL) {
        ListNode* current = self->mHead;
        ListNode* next;

        while (TRUE) {
            next = current->mNext;
            if (current == node) {
                node->unk_0x165 = 1;
                break;
            }
            if (next == NULL) {
                break;
            }
            current = next;
        }

        if (current != node) {
            current->mNext = node;
            node->mPrev = current;
            node->unk_0x165 = 1;
            added = TRUE;
        }
    } else {
        self->mHead = node;
        node->mPrev = NULL;
        node->mNext = NULL;
        node->unk_0x165 = 1;
        added = TRUE;
    }
    return added;
}

