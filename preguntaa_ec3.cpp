#include <iostream>
#include <vector>
using namespace std;

struct Node
{
    int data;
    Node *prev;
    Node *next;
    Node(int _data)
    {
        data = _data;
        prev = nullptr;
        next = nullptr;
    }
};

class DLL
{
public:
    Node *head;
    Node *tail;
    DLL()
    {
        head = nullptr;
        tail = nullptr;
    }
    void push_front(Node *node_new)
    {
        node_new->prev = nullptr;
        node_new->next = head;
        if (head != nullptr)
        {
            head->prev = node_new;
        }
        else
        {
            tail = node_new;
        }
        head = node_new;
    }
    void push_back(Node *node_new)
    {
        node_new->next = nullptr;
        node_new->prev = tail;
        if (tail != nullptr)
        {
            tail->next = node_new;
        }
        else
        {
            head = node_new;
        }
        tail = node_new;
    }
    void iterate()
    {
        Node *temp = head;
        while (temp != nullptr)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << "\n";
    }
};

int main()
{

    int n;
    if (!(cin >> n))
        return 0;

    vector<int> L(n + 1, 0), R(n + 1, 0);

    vector<Node *> nodes(n + 1, nullptr);

    for (int i = 1; i <= n; ++i)
    {
        int Li, Ri;
        cin >> Li >> Ri;
        L[i] = Li;
        R[i] = Ri;
        nodes[i] = new Node(i);
        nodes[i]->prev = nullptr;
        nodes[i]->next = nullptr;
    }

    vector<int> starts;
    vector<char> is_start(n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        if (L[i] == 0)
        {
            starts.push_back(i);
            is_start[i] = 1;
        }
    }

    vector<char> seen(n + 1, 0);
    for (int i = 1; i <= n; ++i)
    {
        if (!seen[i])
        {
            int h = i;
            while (L[h] != 0)
                h = L[h];
            if (!is_start[h])
            {
                starts.push_back(h);
                is_start[h] = 1;
            }
        }
    }

    vector<int> orden;
    vector<char> visited(n + 1, 0);
    for (int s : starts)
    {
        int curr = s;
        while (curr != 0 && !visited[curr])
        {
            orden.push_back(curr);
            visited[curr] = 1;
            curr = R[curr];
        }
    }

    DLL list;
    for (int id : orden)
    {
        list.push_back(nodes[id]);
    }

    for (int i = 1; i <= n; ++i)
    {
        int Li_new = (nodes[i]->prev ? nodes[i]->prev->data : 0);
        int Ri_new = (nodes[i]->next ? nodes[i]->next->data : 0);
        cout << Li_new << " " << Ri_new << "\n";
    }

    return 0;
}
