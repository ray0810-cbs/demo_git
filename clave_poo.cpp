#include <iostream>

using namespace std;

string generar_clave(int n) {
    char letras[] ="0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    string clave;
    for (int i=0; i<n; i++) {
      clave += letras[rand() % (sizeof(letras)-1)];
    }   
    return clave;
}

string bin(string x){
  string binario;
  for (int i=0; i<x.length();i++){
    
    if(int(x[i])%2==0) binario+='0';
    else binario+='1';
    
  }
  return binario;
}

string llave_final(string binario, int n){
  string llave;
    for (int i=0; i<binario.length();i++){
      
      if(binario[i]=='0') llave+="11";
        
      else llave+="00";

    }
  
  if(n%2==0) llave[llave.length()-1]='0';
  
  else llave[llave.length()-1]='1';
  
  return llave;
}

class Clave{
int longitud;
string clave;
string binarios;
string llave;

public:
Clave(){longitud=0;clave="";binarios="";llave="";}
Clave(const Clave &C){longitud=C.longitud;clave=C.clave;binarios=C.binarios;llave=C.llave;}

void ingresar_datos(){
  int l;
  cout<<"N: ";
  cin>>l;
  longitud=l;
}

void crear_clave(){
  clave=generar_clave(longitud);
  cout<<"Clave: "<<clave<<endl;
}

void crear_binario(){
  binarios=bin(clave);
  cout<<"Binario: "<<binarios<<endl;
}

void crear_llave(){
  llave=llave_final(binarios, longitud);
  cout<<"Llave: "<<llave<<endl;
}

~Clave(){}
};


int main() {
  Clave x;
  srand(time(nullptr)); 
  x.ingresar_datos();
  x.crear_clave();
  x.crear_binario();
  x.crear_llave();
}