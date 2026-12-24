# C++ OOP Cheat Sheet

My notes from Microsoft's [Object Oriented Programming with C++](https://www.coursera.org/learn/c-plus-plus-object-oriented-programming) course on Coursera, covering memory management, object-oriented design and runtime types.

[View my completion certificate](https://coursera.org/share/d49bc2e93a1ca9f129228041f3e9d860)

Short definitions, C++17 examples and common mistakes to remember.

## 1. Pointers and references

A **pointer** stores an object's address; a **reference** is an alias for an existing object.

```cpp
int value = 10;
int* pointer = &value;
int& reference = value;

*pointer = 20;
reference = 30; // value is now 30
```

- A pointer can be null or reassigned. A reference must be initialized and cannot be reseated.
- Neither automatically manages ownership. Never dereference a null or dangling pointer or reference.
- If you allocate with `new`, release with `delete` (`new[]` with `delete[]`). Prefer automatic storage or smart pointers.

[Full example](examples/pointers.cpp)

## 2. Smart pointers

Smart pointers manage the lifetime of dynamically allocated objects through RAII.

| Type | Ownership | Typical use |
| --- | --- | --- |
| `std::unique_ptr` | Exclusive | One owner |
| `std::shared_ptr` | Shared | Several owners |
| `std::weak_ptr` | None | Observe a shared object without extending its lifetime |

```cpp
auto owner = std::make_unique<int>(42);
auto new_owner = std::move(owner);

auto shared = std::make_shared<int>(10);
auto second_owner = shared;
std::weak_ptr<int> observer = shared;

if (auto alive = observer.lock()) {
    std::cout << *alive;
}
```

- Prefer values first, then `unique_ptr` when dynamic ownership is needed. Use `shared_ptr` only for genuine shared ownership.
- Moving a `unique_ptr` transfers ownership; the source becomes empty.
- Cycles of owning `shared_ptr` objects can leak memory. Break cycles with a non-owning `weak_ptr`. Check the result of `lock()` before dereferencing.

[Full example](examples/smart_pointers.cpp)

## 3. RAII (Resource Acquisition Is Initialization)

RAII ties a resource's lifetime to an object's lifetime: acquire it during initialization and release it in the destructor.

```cpp
std::mutex mutex;
int counter = 0;

{
    std::lock_guard<std::mutex> lock{mutex};
    ++counter;
} // Automatically unlocks the mutex.
```

- Destructors run on normal scope exit and during exception unwinding.
- RAII applies to memory, files, locks and other resources.
- Do not let exceptions escape destructors. Avoid owning raw resources when an RAII wrapper exists.

[Full example](examples/raii.cpp)

## 4. Encapsulation

Encapsulation groups data and behavior in a class and controls access to the internal state.

```cpp
class Volume {
public:
    void set(int level) {
        if (level >= 0 && level <= 100) {
            level_ = level;
        }
    }

    int get() const {
        return level_;
    }

private:
    int level_ = 0;
};
```

- Keep internal state private and expose operations that preserve valid state.
- A public setter for every field can defeat encapsulation. Define only the operations callers need.

[Full example](examples/encapsulation.cpp)

## 5. Abstraction

Abstraction exposes what an object does while hiding how it does it.

```cpp
class Shape {
public:
    virtual double area() const = 0;
    virtual ~Shape() = default;
};
```

A caller only needs to know that a shape has an area. A rectangle and a circle can implement the calculation differently.

- An abstract class cannot be instantiated. A derived class becomes concrete when it implements all required pure virtual functions.
- When deleting derived objects through a base pointer, the base needs a virtual destructor.

[Full example](examples/abstraction.cpp)

## 6. Inheritance

Inheritance lets a derived class extend a base class. Public inheritance models an **is-a** relationship.

```cpp
class Dog : public Animal {
public:
    void bark() const {
        std::cout << "Woof\n";
    }
};
```

A dog is an animal and inherits the accessible behavior of `Animal`.

- Private base members are not directly accessible in the derived class.
- Prefer composition for a **has-a** relationship, such as a car having an engine.
- Avoid deep class hierarchies just to reuse code.

[Full example](examples/inheritance.cpp)

## 7. Polymorphism

Polymorphism allows the same interface to exhibit different behavior depending on the concrete type.

```cpp
void make_sound(const Animal& animal) {
    animal.speak();
}

Dog dog;
Cat cat;
make_sound(dog); // Woof
make_sound(cat); // Meow
```

Here, `speak()` is a virtual function. The implementation is selected at runtime.

- Use `override` to catch mismatched virtual function signatures.
- Pass polymorphic objects by reference or pointer. Copying a derived object into a concrete base object slices off its derived part.
- C++ also supports compile-time polymorphism through templates and overloading.

[Full example](examples/polymorphism.cpp)

## 8. RTTI (Run-Time Type Information)

RTTI allows a program to inspect an object's dynamic type at runtime.

```cpp
if (dynamic_cast<const Dog*>(animal)) {
    std::cout << "The object is a Dog";
}

bool is_dog = typeid(*animal) == typeid(Dog);
```

- Runtime downcasts require a polymorphic base class (one with a virtual function).
- A failed pointer `dynamic_cast` returns `nullptr`; a failed reference cast throws `std::bad_cast`.
- `dynamic_cast` can succeed for a subclass of `Dog`; `typeid` checks the exact dynamic type here. For a polymorphic type, `typeid(*animal)` requires a non-null pointer.
- Prefer virtual functions over repeated type checks when choosing object-specific behavior.

[Full example](examples/rtti.cpp)

## References

- [Microsoft course on Coursera](https://www.coursera.org/learn/c-plus-plus-object-oriented-programming)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)

The examples in this repository are independent study notes, not official Microsoft course material.
