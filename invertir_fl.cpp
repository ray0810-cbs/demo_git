#include <iostream>
using namespace std;

struct Node
{
    int data;
    Node *next;
    Node(int val)
    {
        data = val;
        next = nullptr;
    }
};

class List
{
private:
    Node *head;

public:
    List() { head = nullptr; }

    int front()
    {
        if (head)
            return head->data;
        return -1;
    }

    int back()
    {
        if (!head)
            return -1;
        Node *temp = head;
        while (temp->next)
            temp = temp->next;
        return temp->data;
    }

    void push_front(int val)
    {
        Node *n = new Node(val);
        n->next = head;
        head = n;
    }

    void push_back(int val)
    {
        Node *n = new Node(val);
        if (!head)
        {
            head = n;
            return;
        }
        Node *temp = head;
        while (temp->next)
            temp = temp->next;
        temp->next = n;
    }

    int pop_front()
    {
        if (!head)
            return -1;
        Node *temp = head;
        int val = temp->data;
        head = head->next;
        delete temp;
        return val;
    }

    int pop_back()
    {
        if (!head)
            return -1;
        if (!head->next)
        {
            int val = head->data;
            delete head;
            head = nullptr;
            return val;
        }
        Node *temp = head;
        while (temp->next->next)
            temp = temp->next;
        int val = temp->next->data;
        delete temp->next;
        temp->next = nullptr;
        return val;
    }

    int operator[](int index)
    {
        Node *temp = head;
        int i = 0;
        while (temp)
        {
            if (i == index)
                return temp->data;
            temp = temp->next;
            i++;
        }
        return -1;
    }

    bool empty()
    {
        return head == nullptr;
    }

    int size()
    {
        int count = 0;
        Node *temp = head;
        while (temp)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }

    void clear()
    {
        while (head)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }

    void reverse()
    {
        Node *prev = nullptr, *curr = head, *next = nullptr;
        while (curr)
        {
            next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;
        }
        head = prev;
    }

    void sort()
    {
        if (!head || !head->next)
            return;
        for (Node *i = head; i; i = i->next)
        {
            for (Node *j = i->next; j; j = j->next)
            {
                if (i->data > j->data)
                {
                    int tmp = i->data;
                    i->data = j->data;
                    j->data = tmp;
                }
            }
        }
    }

    void print()
    {
        Node *temp = head;
        while (temp)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    Node *getHead() { return head; }
    void setHead(Node *h) { head = h; }

    Node *mergeSorted(Node *l1, Node *l2)
    {
        Node dummy(0);
        Node *tail = &dummy;

        while (l1 && l2)
        {
            if (l1->data <= l2->data)
            {
                tail->next = l1;
                l1 = l1->next;
            }
            else
            {
                tail->next = l2;
                l2 = l2->next;
            }
            tail = tail->next;
        }
        if (l1 != nullptr)
            tail->next = l1;
        else
            tail->next = l2; // añadir lo que queda
        return dummy.next;
    }

    Node *intersection(Node *l1, Node *l2)
    {
        Node temp(0);
        Node *tail = &temp;

        while (l1 && l2)
        {
            if (l1->data == l2->data)
            {
                tail->next = new Node(l1->data);
                tail = tail->next;
                l1 = l1->next;
                l2 = l2->next;
            }
            else if (l1->data < l2->data)
            {
                l1 = l1->next;
            }
            else
            {
                l2 = l2->next;
            }
        }
        return temp.next;
    }

    Node *insertionSort(Node *head)
    {
        if (!head || !head->next)
            return head;

        Node dummy(0);
        Node *curr = head;

        while (curr)
        {
            Node *nextNode = curr->next;
            Node *pos = &dummy;

            // buscar lugar correcto
            while (pos->next && pos->next->data < curr->data)
            {
                pos = pos->next;
            }

            // insertar curr en esa posición
            curr->next = pos->next;
            pos->next = curr;

            curr = nextNode;
        }
        return dummy.next;
    }
};

int main()
{
    List l;
    l.push_back(6);
    l.push_back(2);
    l.push_back(9);
    l.push_back(0);
    l.push_back(3);
    l.push_back(4);

    l.print();

    cout << "Adelante: " << l.front() << endl;
    cout << "Atras: " << l.back() << endl;

    l.sort();
    l.print();

    l.reverse();
    l.print();

    cout << "Tamaño: " << l.size() << endl;
    cout << "Pop front: " << l.pop_front() << endl;
    cout << "Pop back: " << l.pop_back() << endl;

    l.print();
    cout << l[2] << "\n"; // 10
    l.clear();
    cout << "Vacio: " << (l.empty() ? "si" : "no") << endl;

    List l1, l2;
    l1.push_back(1);
    l1.push_back(3);
    l1.push_back(5);

    l2.push_back(2);
    l2.push_back(4);
    l2.push_back(6);

    cout << "\nLista 1: ";
    l1.print();
    cout << "Lista 2: ";
    l2.print();

    Node *merged = l.mergeSorted(l1.getHead(), l2.getHead());
    l.setHead(merged);
    cout << "\nLista combinada: ";
    l.print();

    List l3, l4;

    l3.push_back(3);
    l3.push_back(5);
    l3.push_back(8);

    l4.push_back(1);
    l4.push_back(2);
    l4.push_back(3);

    Node *intersec = l.intersection(l3.getHead(), l4.getHead());
    l.setHead(intersec);
    cout << "\nLista intersectada: ";
    l.print();

    List l5;
    l5.push_back(3);
    l5.push_back(5);
    l5.push_back(8);
    l5.push_back(7);
    l5.push_back(9);
    l5.push_back(6);

    Node *insertion = l.insertionSort(l5.getHead());
    l5.setHead(insertion);
    cout << "\nLista con insertion: ";
    l5.print();
    return 0;
}
