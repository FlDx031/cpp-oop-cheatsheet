#include <iostream>

int main() {
    int value = 10;
    int* pointer = &value;
    int& reference = value;

    *pointer = 20;
    reference = 30;
    std::cout << value << '\n'; // 30

    // Manual ownership (prefer a value or smart pointer).
    int* owned = new int{42};
    std::cout << *owned << '\n';
    delete owned;
    owned = nullptr;
}
