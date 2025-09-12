#include <iostream>
using namespace std;

struct ListNode
{
    int val;
    ListNode *next;
    ListNode() : val(0), next(nullptr) {}
    ListNode(int x) : val(x), next(nullptr) {}
    ListNode(int x, ListNode *next) : val(x), next(next) {}
};

class Solution
{
public:
    /*
        ListNode* append_front(ListNode* new_data, ListNode* head)
        {
            new_data->next = head;
            head = new_data;
            return head;
        }*/

    void append_front(ListNode *new_data, ListNode *head)
    {
        new_data->next = head;
        head = new_data;
    }

    ListNode *invert(ListNode *head)
    {
        ListNode *l2 = new ListNode();
        ListNode *temp = head;
        while (temp != nullptr)
        {
            append_front(new ListNode(temp->val), head);
            temp = temp->next;
        }
        return l2;
    }

    void iterate_list(ListNode *head)
    {
        ListNode *temp = head;
        while (temp != nullptr)
        {
            cout << temp->val << " ";
            temp = temp->next;
        }
        cout << endl;
    }
    bool isPalindrome(ListNode *head)
    {
        ListNode *head2 = invert(head);
        ListNode *temp = head;
        ListNode *temp2 = head2;
        while (temp != nullptr && temp2 != nullptr)
        {
            if (temp->val != temp2->val)
                return false;
            temp = temp->next;
            temp2 = temp2->next;
        }
        return true;
    }
};

int main()
{
    ListNode *l1 = new ListNode(1);
    ListNode *l2 = new ListNode(2);
    ListNode *l3 = new ListNode(3);
    ListNode *l4 = new ListNode(2);
    ListNode *l5 = new ListNode(1);

    l1->next = l2;
    l2->next = l3;
    l3->next = l4;
    l4->next = l5;

    Solution s1;
    s1.iterate_list(l1);
    cout << s1.isPalindrome(l1) << endl;

    return 0;
}