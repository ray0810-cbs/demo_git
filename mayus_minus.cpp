#include <iostream>

using namespace std;

string upper_case(string text)
{
    string result;
    for (auto owo : text)
        result += toupper(owo);
    return result;
}

string lower_case(string text)
{
    string result;
    for (auto car : text)
        result += tolower(car);
    return result;
}

string capitalize(string text)
{
    string result;
    auto previo = '\0';
    for (auto car : text)
    {
        if (previo == '\0' || isblank(previo))
            result += toupper(car);
        else
            result += tolower(car);
        previo = car;
    }
    return result;
}

int main()
{
    cout << upper_case("Hello World!\n");
    cout << lower_case("HELLO WORLD!\n");
    cout << capitalize("HELLO WORLD!\n");
    return 0;
}