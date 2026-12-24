#include <iostream>
#include <memory>
#include <utility>

int main() {
    auto owner = std::make_unique<int>(42);
    auto new_owner = std::move(owner); // Transfers ownership.
    std::cout << *new_owner << '\n';

    std::weak_ptr<int> observer;
    {
        auto shared = std::make_shared<int>(10);
        auto second_owner = shared;
        observer = shared;

        if (auto alive = observer.lock()) {
            std::cout << *alive << '\n';
        }
    }

    std::cout << std::boolalpha << observer.expired() << '\n'; // true
}
