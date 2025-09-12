#include <iostream>
using namespace std;

// Nodo genérico
template <typename T>
struct Node {
    T data;
    Node<T>* prev;
    Node<T>* next;
    Node(T _data) {
        data = _data;
        prev = nullptr;
        next = nullptr;
    }
};

// Lista doblemente enlazada
template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
        count = 0;
    }

    // Retorna primer elemento
    T front() {
        if (empty()) throw runtime_error("Lista vacía");
        return head->data;
    }

    // Retorna último elemento
    T back() {
        if (empty()) throw runtime_error("Lista vacía");
        return tail->data;
    }

    // Agrega al inicio
    void push_front(T value) {
        Node<T>* node = new Node<T>(value);
        if (empty()) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        count++;
    }

    // Agrega al final
    void push_back(T value) {
        Node<T>* node = new Node<T>(value);
        if (empty()) {
            head = tail = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        count++;
    }

    // Elimina primer elemento
    T pop_front() {
        if (empty()) throw runtime_error("Lista vacía");
        Node<T>* temp = head;
        T val = temp->data;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
        return val;
    }

    // Elimina último elemento
    T pop_back() {
        if (empty()) throw runtime_error("Lista vacía");
        Node<T>* temp = tail;
        T val = temp->data;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
        return val;
    }

    // Insertar en posición (0 = inicio)
    void insert(T value, int pos) {
        if (pos < 0 || pos > count) throw out_of_range("Posición inválida");
        if (pos == 0) {
            push_front(value);
            return;
        }
        if (pos == count) {
            push_back(value);
            return;
        }
        Node<T>* node = new Node<T>(value);
        Node<T>* temp = head;
        for (int i = 0; i < pos; i++) temp = temp->next;
        Node<T>* prevNode = temp->prev;
        node->next = temp;
        node->prev = prevNode;
        prevNode->next = node;
        temp->prev = node;
        count++;
    }

    // Eliminar en posición
    void remove(int pos) {
        if (pos < 0 || pos >= count) throw out_of_range("Posición inválida");
        if (pos == 0) {
            pop_front();
            return;
        }
        if (pos == count - 1) {
            pop_back();
            return;
        }
        Node<T>* temp = head;
        for (int i = 0; i < pos; i++) temp = temp->next;
        Node<T>* prevNode = temp->prev;
        Node<T>* nextNode = temp->next;
        prevNode->next = nextNode;
        nextNode->prev = prevNode;
        delete temp;
        count--;
    }

    // Acceso por índice
    T operator[](int pos) {
        if (pos < 0 || pos >= count) throw out_of_range("Posición inválida");
        Node<T>* temp = head;
        for (int i = 0; i < pos; i++) temp = temp->next;
        return temp->data;
    }

    // ¿Lista vacía?
    bool empty() { return head == nullptr; }

    // Tamaño
    int size() { return count; }

    // Limpiar lista
    void clear() {
        while (!empty()) pop_front();
    }

    // Revertir lista
    void reverse() {
        if (count <= 1) return;
        Node<T>* current = head;
        Node<T>* temp = nullptr;
        while (current != nullptr) {
            temp = current->prev;
            current->prev = current->next;
            current->next = temp;
            current = current->prev;
        }
        // intercambiar head y tail
        if (temp != nullptr) {
            tail = head;
            head = temp->prev;
        }
    }

    // Mostrar elementos
    void print() {
        Node<T>* temp = head;
        while (temp != nullptr) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }
};

// MAIN DE PRUEBA
int main() {
    DoublyLinkedList<int> lista;

    lista.push_back(10);
    lista.push_back(20);
    lista.push_back(30);
    lista.push_front(5);

    lista.print(); // 5 10 20 30

    cout << "Front: " << lista.front() << endl;
    cout << "Back: " << lista.back() << endl;

    lista.insert(15, 2);
    lista.print(); // 5 10 15 20 30

    lista.remove(3);
    lista.print(); // 5 10 15 30

    lista.reverse();
    lista.print(); // 30 15 10 5

    return 0;
}
