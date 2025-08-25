#include <iostream>



using namespace std;

int main()
{
    int numero = 0;
    cout<<"Hola a todos:)"<<endl;
    cout<<"Tercera modificacion"<<endl;
    cout<<"Cuarta modificacion"<<endl;

    cout << "Numero: ";
    cin >> numero;
    if (numero == 0)
        cout << "niño";
    else 
        if (numero % 2 == 0)
            cout << "El óumero es par ";
        else
            cout << "El número es impar";
    return 0;
}
