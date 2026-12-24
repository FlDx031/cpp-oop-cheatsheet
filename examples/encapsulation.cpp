#include <iostream>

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

int main() {
    Volume volume;
    volume.set(40);
    volume.set(120); // Rejected: state remains valid.

    std::cout << volume.get() << '\n'; // 40
}
