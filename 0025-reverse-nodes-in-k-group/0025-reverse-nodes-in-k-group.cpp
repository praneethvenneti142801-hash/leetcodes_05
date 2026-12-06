class Solution {
public:
    ListNode* reverseKGroup(ListNode* head, int k) {
        ListNode dummy(0);
        dummy.next = head;
        ListNode* prevGroup = &dummy;

        while (true) {
            ListNode* kth = prevGroup;
            for (int i = 0; i < k && kth != nullptr; ++i) {
                kth = kth->next;
            }
            if (kth == nullptr) break;

            ListNode* nextGroup = kth->next;
            ListNode* curr = prevGroup->next;
            ListNode* prev = nextGroup;

            while (curr != nextGroup) {
                ListNode* next = curr->next;
                curr->next = prev;
                prev = curr;
                curr = next;
            }

            ListNode* oldGroupStart = prevGroup->next;
            prevGroup->next = kth;
            prevGroup = oldGroupStart;
        }

        return dummy.next;
    }
};