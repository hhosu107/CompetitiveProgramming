struct ListNode {
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};
int gcd (int a, int b) {
  if (a % b == 0) return b;
  else if (a < b) return gcd(b, a);
  return gcd(b, a % b);
}
class Solution {
  public:
    ListNode* insertGreatestCommonDivisors(ListNode* head) {
      ListNode* curr = head;
      while (curr->next != nullptr) {
        int gcd_btwn = gcd(curr->val, curr->next->val);
        ListNode* btwn = new ListNode(gcd_btwn, curr->next);
        ListNode* next = curr->next;
        curr->next = btwn;
        curr = next;
      }
      return head;
    }
};
