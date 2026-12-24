#include <iostream>

class Shape {
public:
    virtual double area() const = 0;
    virtual ~Shape() = default;
};

class Rectangle : public Shape {
public:
    Rectangle(double width, double height)
        : width_{width}, height_{height} {}

    double area() const override {
        return width_ * height_;
    }

private:
    double width_;
    double height_;
};

int main() {
    Rectangle rectangle{4, 3};
    const Shape& shape = rectangle;
    std::cout << shape.area() << '\n'; // 12
}
