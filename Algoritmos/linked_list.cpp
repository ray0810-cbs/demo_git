#include <iostream>

using namespace std;

struct Node
{
    int data;
    Node *next;
    Node(int val)
    {
        this->data = val;
        this->next = nullptr;
    }
};

class List
{
private:
    Node *head;

public:
    List()
    {
        this->head = nullptr;
    }
    void append_front(Node *new_data)
    {
        new_data->next = head;
        head = new_data;
    }
    List *invert()
    {
        List *l2 = new List();
        Node *temp = head;
        while (temp != nullptr)
        {
            l2->append_front(new Node(temp->data));
            temp = temp->next;
        }
        return l2;
    }

    void iterate_list()
    {
        Node *temp = head;
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

int main()
{

    return 0;
}