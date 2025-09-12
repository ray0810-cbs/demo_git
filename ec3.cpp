#include <iostream>
#include <vector>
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

    // Agrega al inicio
    void push_front(T value) {
        Node<T>* node = new Node<T>(value);
        if (empty()) {
            head = node;
            head->next = head;
            head->prev = head;
        } else {
            Node<T>* tail = head->prev;
            node->next = head;
            node->prev = tail;
            head->prev = node;
            tail->next = node;
            head = node;
        }
        count++;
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
    long long N, K;
    cin >> N >> K;

    CircularDLL<int> casas;
    for (long long i = 0; i < N; i++)
    {
        int s;
        cin >> s;
        casas.push_back(s);
    }

    long long caramelos = 0, pos = 0;
    vector<int> v;            // historial de posiciones visitadas
    vector<int> first(N, -1); // primera aparición de cada posición (casa)
    vector<int> ciclo;        // aquí guardaremos el ciclo detectado
    int cicloStart = -1;
    for (long long j = 0; j < K; j++)
    {
        if (first[pos] != -1)
        {
            cicloStart = first[pos];
            ciclo.assign(v.begin() + cicloStart, v.end()); 
            cout << "Ciclo detectado: ";
            for (int x : ciclo) cout << x << " ";
            cout << "\n";
            break; 
        }

        //Registrar la primera vez que vemos 'pos' y guardarlo en v
        first[pos] = v.size();
        v.push_back(pos);

        cout << "Casa " << pos << " , visita " << j << "\n";
        cout << "Caramelos en casa " << pos << ": " << casas[pos] << "\n";
        caramelos += casas[pos];

        // Calcular siguiente posición
        pos = (pos + (casas[pos] % N)) % N;
        cout << endl;
    }

    long long falta = K - v.size();
    int caramelos_ciclo;
    for (int c : ciclo)
    {
        caramelos_ciclo += casas[c];
    }

    long long times_ciclo= falta/ciclo.size();
    long long residuo= falta%ciclo.size();

    caramelos+=caramelos_ciclo*times_ciclo;

    for(int i=0; i<residuo; i++){
        pos=ciclo[i];
        caramelos+=casas[pos];
    }

    cout << caramelos << endl;
}
