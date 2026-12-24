#include <iostream>

class Animal {
public:
    virtual void speak() const = 0;
    virtual ~Animal() = default;
};

class Dog : public Animal {
public:
    void speak() const override {
        std::cout << "Woof\n";
    }
};

class Cat : public Animal {
public:
    void speak() const override {
        std::cout << "Meow\n";
    }
};

void make_sound(const Animal& animal) {
    animal.speak();
}

int main() {
    Dog dog;
    Cat cat;
    make_sound(dog);
    make_sound(cat);
}
