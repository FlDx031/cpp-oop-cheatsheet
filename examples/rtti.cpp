#include <iostream>
#include <typeinfo>

class Animal {
public:
    virtual ~Animal() = default;
};

class Dog : public Animal {};

int main() {
    Dog dog;
    const Animal* animal = &dog;

    if (dynamic_cast<const Dog*>(animal)) {
        std::cout << "The object is a Dog\n";
    }

    std::cout << std::boolalpha
              << (typeid(*animal) == typeid(Dog)) << '\n'; // true
}
