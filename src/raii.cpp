#include <iostream>
#include <mutex>

int main() {
    std::mutex mutex;
    int counter = 0;

    {
        std::lock_guard<std::mutex> lock{mutex};
        ++counter;
    } // The mutex is released, even if an exception occurs.

    std::cout << counter << '\n';
}
