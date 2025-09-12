#include <iostream>
using namespace std;

// Nodo genérico
template <typename T>
struct Node
{
    T data;
    Node<T> *prev;
    Node<T> *next;
    Node(T _data)
    {
        data = _data;
        prev = next = nullptr;
    }
};

// Lista doblemente enlazada circular
template <typename T>
class CircularDLL
{
private:
    Node<T> *head;
    int count;

public:
    CircularDLL()
    {
        head = nullptr;
        count = 0;
    }

    // Retorna primer elemento
    T front()
    {
        if (empty())
            throw runtime_error("Lista vacía");
        return head->data;
    }

    // Retorna último elemento
    T back()
    {
        if (empty())
            throw runtime_error("Lista vacía");
        return head->prev->data; // porque es circular
    }

    // Agrega al inicio
    void push_front(T value)
    {
        Node<T> *node = new Node<T>(value);
        if (empty())
        {
            head = node;
            head->next = head;
            head->prev = head;
        }
        else
        {
            Node<T> *tail = head->prev;
            node->next = head;
            node->prev = tail;
            head->prev = node;
            tail->next = node;
            head = node;
        }
        count++;
    }

    // Agrega al final
    void push_back(T value)
    {
        if (empty())
        {
            push_front(value);
            return;
        }
        Node<T> *node = new Node<T>(value);
        Node<T> *tail = head->prev;
        node->next = head;
        node->prev = tail;
        tail->next = node;
        head->prev = node;
        count++;
    }

    // Elimina primer elemento
    T pop_front()
    {
        if (empty())
            throw runtime_error("Lista vacía");
        T val = head->data;
        if (count == 1)
        {
            delete head;
            head = nullptr;
        }
        else
        {
            Node<T> *tail = head->prev;
            Node<T> *temp = head;
            head = head->next;
            head->prev = tail;
            tail->next = head;
            delete temp;
        }
        count--;
        return val;
    }

    // Elimina último elemento
    T pop_back()
    {
        if (empty())
            throw runtime_error("Lista vacía");
        Node<T> *tail = head->prev;
        T val = tail->data;
        if (count == 1)
        {
            delete tail;
            head = nullptr;
        }
        else
        {
            Node<T> *newTail = tail->prev;
            newTail->next = head;
            head->prev = newTail;
            delete tail;
        }
        count--;
        return val;
    }

    // Insertar en posición (0 = inicio)
    void insert(T value, int pos)
    {
        if (pos < 0 || pos > count)
            throw out_of_range("Posición inválida");
        if (pos == 0)
        {
            push_front(value);
            return;
        }
        if (pos == count)
        {
            push_back(value);
            return;
        }
        Node<T> *node = new Node<T>(value);
        Node<T> *temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;
        Node<T> *prevNode = temp->prev;
        node->next = temp;
        node->prev = prevNode;
        prevNode->next = node;
        temp->prev = node;
        count++;
    }

    // Eliminar en posición
    void remove(int pos)
    {
        if (pos < 0 || pos >= count)
            throw out_of_range("Posición inválida");
        if (pos == 0)
        {
            pop_front();
            return;
        }
        if (pos == count - 1)
        {
            pop_back();
            return;
        }
        Node<T> *temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;
        Node<T> *prevNode = temp->prev;
        Node<T> *nextNode = temp->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        delete temp;
        count--;
    }

    // Acceso por índice
    T operator[](int pos)
    {
        if (pos < 0 || pos >= count)
            throw out_of_range("Posición inválida");
        Node<T> *temp = head;
        for (int i = 0; i < pos; i++)
            temp = temp->next;
        return temp->data;
    }

    // ¿Lista vacía?
    bool empty() { return head == nullptr; }

    // Tamaño de la lista
    int size() { return count; }

    // Limpiar lista
    void clear()
    {
        while (!empty())
            pop_front();
    }

    // Revertir lista
    void reverse(){
        if (count <= 1)
            return;
        Node<T> *current = head;
        Node<T> *temp = nullptr;
        // Recorremos toda la lista una vez
        while (true){
            // Intercambiar punteros next y prev
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev;
            // Si ya dimos toda la vuelta
            if (current == head)
                break;
        }
        // Mover head al nuevo inicio
        head = head->next;
    }
    

    // Mostrar elementos
    void print()
    {
        if (empty())
        {
            cout << "Lista vacía\n";
            return;
        }
        Node<T> *temp = head;
        do
        {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << endl;
    }
};

// MAIN DE PRUEBA
int main()
{
    CircularDLL<int> lista;
    lista.push_back(10);
    lista.push_back(8);
    lista.push_back(2);
    lista.push_front(23);

    lista.print(); 
    cout << "Front: " << lista.front() << endl;
    cout << "Back: " << lista.back() << endl;

    lista.insert(15, 2);
    lista.print(); 

    lista.remove(3);
    lista.print(); 

    lista.reverse();
    lista.print(); 

    return 0;
}
