#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// --------- FUNCIONES ---------

const float pi = 3.1415926;

// Calcula el volumen de un planeta a partir de su diámetro
float volumen(float* planeta) {
    float radio = planeta[1] / 2.0;
    return (4.0 / 3.0) * pi * pow(radio, 3);
}

// Imprime datos de un planeta
void imprimirPlaneta(string nombre, float* planeta) {
    cout << nombre << " (masa: " << planeta[0] 
         << ", diametro: " << planeta[1] 
         << ", volumen: " << volumen(planeta) << ")" << endl;
}

// Función de colisión entre dos planetas
void colision(float* planeta1, float* planeta2, string nombre1, string nombre2) {
    cout << "Colisionan " << nombre1 << " y " << nombre2 << endl;

    if (planeta1[0] >= planeta2[0]) { 
        // planeta1 sobrevive
        planeta1[0] += planeta2[0] / 2.0; // gana la mitad de la masa
        planeta1[1] *= 2;                 // su diámetro se duplica
        planeta2[0] = 0;                  // planeta2 desaparece
        planeta2[1] = 0;
        cout << "Sobrevive " << nombre1 << " con masa " << planeta1[0] << endl;
    } else {
        // planeta2 sobrevive
        planeta2[0] += planeta1[0] / 2.0;
        planeta2[1] *= 2;
        planeta1[0] = 0;
        planeta1[1] = 0;
        cout << "Sobrevive " << nombre2 << " con masa " << planeta2[0] << endl;
    }
}

// Revisa si ya solo queda un planeta con masa > 0
bool quedaUnPlaneta(float* p1, float* p2, float* p3, float* p4) {
    int vivos = 0;
    if (p1[0] > 0) vivos++;
    if (p2[0] > 0) vivos++;
    if (p3[0] > 0) vivos++;
    if (p4[0] > 0) vivos++;
    return (vivos == 1);
}

// --------- MAIN ---------

int main() {
    srand(time(0));

    // Definición de planetas con punteros dinámicos
    float* mercurio = new float[2]{0.05, 0.4};
    float* venus    = new float[2]{0.8, 0.9};
    float* tierra   = new float[2]{1.0, 1.0};
    float* marte    = new float[2]{0.1, 0.5};
    float* jupiter    = new float[2]{318, 11};
    float* saturno    = new float[2]{95, 9};
    float* urano    = new float[2]{15, 4};
    float* neptuno    = new float[2]{17, 4};

    string nombres[8] = {"Mercurio", "Venus", "Tierra", "Marte", "Jupiter", "Saturno", "Urano", "Neptuno"};
    float* planetas[8] = {mercurio, venus, tierra, marte, jupiter, saturno, urano, neptuno};

    int tiempo = 0;


    /*
    // Simulación hasta que quede un planeta
    while (!quedaUnPlaneta(planetas[0], planetas[1], planetas[2], planetas[3])) {
        // Elegir dos planetas distintos al azar
        int i = rand() % 4;
        int j = rand() % 4;
        while (j == i) j = rand() % 4;

        // Solo colisionan si ambos existen
        if (planetas[i][0] > 0 && planetas[j][0] > 0) {
            // Distancia aleatoria entre 0 y 30
            float distancia = (rand() % 301) / 10.0; 
            //cout<<distancia<<endl;
            if (distancia < 0.5) {
                colision(planetas[i], planetas[j], nombres[i], nombres[j]);
            }
        }

        tiempo += 10; // cada intento de colisión toma 10 años
    }

    // Mostrar el planeta sobreviviente
    for (int i = 0; i < 4; i++) {
        if (planetas[i][0] > 0) {
            cout << "\nEl planeta sobreviviente es " << nombres[i] << endl;
            cout << "Masa final: " << planetas[i][0] << endl;
            cout << "Volumen final: " << volumen(planetas[i]) << endl;
            cout << "Tiempo total: " << tiempo << " años" << endl;
        }
    }
    */
    // Simulación hasta que quede un planeta
    while (tiempo<5000) {
        // Elegir dos planetas distintos al azar
        int i = rand() % 8;
        int j = rand() % 8;
        while (j == i) j = rand() % 8;

        // Solo colisionan si ambos existen
        if (planetas[i][0] > 0 && planetas[j][0] > 0) {
            // Distancia aleatoria entre 0 y 30
            float distancia = (rand() % 301) / 10.0; 
            //cout<<distancia<<endl;
            if (distancia < 0.5) {
                colision(planetas[i], planetas[j], nombres[i], nombres[j]);
            }
        }

        tiempo += 10; // cada intento de colisión toma 10 años
    }

    cout << "\nLos planetas sobrevivientes son: " << endl;
    // Mostrar el planeta sobreviviente
    for (int i = 0; i < 8; i++) {
        if (planetas[i][0] > 0) {
            
            cout << nombres[i] << endl; 
            cout << "Masa final: " << planetas[i][0] << endl;
            cout << "Volumen final: " << volumen(planetas[i]) << endl;
            cout << "Tiempo total: " << tiempo << " años\n" << endl;
        }

    }

    // Liberar memoria
    delete[] mercurio;
    delete[] venus;
    delete[] tierra;
    delete[] marte;

    return 0;
}
