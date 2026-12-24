#include <iostream>

class Animal {
public:
    void eat() const {
        std::cout << "Eating\n";
    }
};

class Dog : public Animal {
public:
    void bark() const {
        std::cout << "Woof\n";
    }
};

int main() {
    Dog dog;
    dog.eat(); // Inherited behavior.
    dog.bark();
}
