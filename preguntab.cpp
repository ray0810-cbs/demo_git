#include <iostream>

using namespace std;

struct Node
{
    string cancion;
    Node *next;
    Node(string val)
    {
        cancion = val;
        next = nullptr;
    }
};


class List
{
private:
    Node *head;

public:
    List() { head = nullptr; }

    void push_back(string val){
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

    void print()
    {
        Node *temp = head;
        while (temp)
        {
            cout << temp->cancion << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    // Eliminar canción
    void removeSong(string x)
    {
        Node *cur = head, *prev = nullptr;
        while (cur->cancion != x)
        {
            prev = cur;
            cur = cur->next;
        }
        if (!prev) head = cur->next;
        else prev->next = cur->next;
        delete cur;
    }

    // Insertar y después de x
    void insertAfter(string x, string y)
    {
        Node *cur = head;
        while (cur->cancion != x)
            cur = cur->next;
        Node *newNode = new Node(y);
        newNode->next = cur->next;
        cur->next = newNode;
    }

    // Mover x antes de y
    void moveBefore(string x, string y)
    {
        if (x == y) return;

        Node *prevX = nullptr, *curX = head;
        while (curX->cancion!= x)
        {
            prevX = curX;
            curX = curX->next;
        }

        Node *prevY = nullptr, *curY = head;
        while (curY->cancion != y)
        {
            prevY = curY;
            curY = curY->next;
        }


        // quitar x
        if (prevX) prevX->next = curX->next;
        else head = curX->next;

        // insertar antes de y
        if (prevY)
        {
            prevY->next = curX;
            curX->next = curY;
        }
        else
        {
            curX->next = head;
            head = curX;
        }
    }

    Node *getHead() { return head; }
};



int main(){
        int N;
    cin >> N;

    List playlist;
    for (int i = 0; i < N; i++)
    {
        string s;
        cin >> s;
        playlist.push_back(s);
    }

    int Q;
    cin >> Q;
    while (Q--)
    {
        int type;
        cin >> type;
        if (type == 1)
        {
            string x, y;
            cin >> x >> y;
            playlist.insertAfter(x, y);
        }
        else if (type == 2)
        {
            string x;
            cin >> x;
            playlist.removeSong(x);
        }
        else if (type == 3)
        {
            string x, y;
            cin >> x >> y;
            playlist.moveBefore(x, y);
        }
    }

    playlist.print();
    return 0;
}