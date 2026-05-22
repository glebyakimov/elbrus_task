#include <iostream>

//если возвращает 1, то степень двойки, иначе - нет.
template <typename T>
bool is_power_of_two(T a){

    return (a > 0) && !(a & (a-1));

}


int main(){

    int a;
    std:: cin >> a;
    std::cout << is_power_of_two(a);

}