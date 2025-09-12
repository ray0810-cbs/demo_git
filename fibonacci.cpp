#include <iostream>

using namespace std;

int fibonacci(int num)
{
    if (num == 0 || num == 1)
    {
        return num;
    }
    else
    {
        return fibonacci(num - 1) + fibonacci(num - 2);
    }
}

int fibonacciRM(int num, int A[])
{
    if (num == 0 || num == 1)
        return num;
    else
    {
        if (A[num] == -1)
            A[num] = fibonacciRM(num - 1, A) + fibonacciRM(num - 2, A);
        return A[num];
    }
}

// Si el algoritmo tiene complejidad polinomial es una solucion buena, n^2,n^3...
// Una mala solución es 2^n, crece muy rapido

int main()
{
    int n;
    cin >> n;
    int T = 10000;

    int *P = new int[T];

    
    for (int i = 0; i < T; i++)
        P[i] = -1;

    while (n != -1)
    {
        cout << fibonacciRM(n, P) << endl;
        cin >> n;
    }

    delete[] P;
    return 0;
}