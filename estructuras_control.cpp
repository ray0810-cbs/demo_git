#include <iostream>

using namespace std;

int main()
{
    int num;
    int par = 0, impar = 0, total = 0;
    cout << "Numero: ";
    cin >> num;
    while (num != 0)
    {

        if (num % 2 == 0)
        {
            par++;
        }
        else
            impar++;
        total++;
        cout << "Numero: ";
        cin >> num;
    }
    cout << "Numeros pares: " << par << endl;
    cout << "Numeros impares: " << impar << endl;
    cout << "Numeros totales: " << total << endl;

    return 0;
}