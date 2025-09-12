#include <iostream>

using namespace std;

/*
int main(){
    int arr[3] = {1,2,3};
    int *ptr=arr;
    *(ptr+1)=*(ptr+1)+5;
    ptr++;
    *ptr=*(ptr-1)+5;
    cout<<arr[0]<<" "<<arr[1]<<" "<<arr[2]<<endl;
    return 0;
}
*/
/*
int main()
{
    char *ptr;
    char Str[] = "abcdefg";
    ptr = Str;
    ptr += 5;
    cout << ptr;
    return 0;
}
*/

void modifyDeep(int ***ppp, int **pp, int *p, int &ref)
{
    ***ppp += 10;
    **pp -= 5;
    *p *= 2;
    ref += 3;
}
void reassignPointers(int *&refP, int **&refPP, int ***&refPPP)
{
    cout << **refPP << endl;
    cout << *refP << endl;
    **refPP = *refP + 7;
    cout << *refPPP << endl;
    cout << refPP << endl;
    *refPPP = refPP;
    cout << refP << endl;
    cout << *refPP << endl;
    refP = *refPP;
}
int main()
{
    int a = 10, b = 15, c = 20, d = 25;
    int *ptrA = &a;
    int *ptrB = &b;
    int **ptrPtrB = &ptrB;
    int ***ptrPtrPtrC = &ptrPtrB;
    reassignPointers(ptrA, ptrPtrB, ptrPtrPtrC);
    modifyDeep(ptrPtrPtrC, ptrPtrB, ptrA, d);
    cout << a << " " << b << " " << c << " " << d << endl;
    return 0;
}