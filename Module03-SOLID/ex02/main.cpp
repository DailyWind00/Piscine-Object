#include "shape.hpp"
#include "circle.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

#define PASS "\033[1;32m[PASS]\033[0m"
#define FAIL "\033[1;31m[FAIL]\033[0m"

static int testsPassed = 0;
static int testsFailed = 0;

void test_value(const std::string& name, float actual, float expected)
{
    if (std::fabs(actual - expected) < 0.001f)
    {
        std::cout << PASS;
        testsPassed++;
    }
    else
    {
        std::cout << FAIL;
        testsFailed++;
    }

    std::cout << " " << name
              << " | Expected: " << expected
              << " | Got: " << actual << std::endl;
}

void test_invalid_triangle(const std::string& name,
                           float a, float b, float c)
{
    try
    {
        Triangle triangle(a, b, c);
        (void)triangle;

        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Expected: invalid_argument"
                  << std::endl;
    }
    catch (const std::invalid_argument&)
    {
        std::cout << PASS;
        testsPassed++;
        std::cout << " " << name << std::endl;
    }
    catch (...)
    {
        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Unexpected exception" << std::endl;
    }
}

void test_invalid_circle(const std::string& name, float radius)
{
    try
    {
        Circle circle(radius);
        (void)circle;

        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Expected: invalid_argument"
                  << std::endl;
    }
    catch (const std::invalid_argument&)
    {
        std::cout << PASS;
        testsPassed++;
        std::cout << " " << name << std::endl;
    }
    catch (...)
    {
        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Unexpected exception" << std::endl;
    }
}

void test_invalid_rectangle(const std::string& name,
                            float length, float width)
{
    try
    {
        Rectangle rectangle(length, width);
        (void)rectangle;

        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Expected: invalid_argument"
                  << std::endl;
    }
    catch (const std::invalid_argument&)
    {
        std::cout << PASS;
        testsPassed++;
        std::cout << " " << name << std::endl;
    }
    catch (...)
    {
        std::cout << FAIL;
        testsFailed++;
        std::cout << " " << name
                  << " | Unexpected exception" << std::endl;
    }
}

void print_section(const std::string& name)
{
    std::cout << "\n========== " << name << " ==========\n";
}

int main()
{
    std::cout << std::fixed << std::setprecision(2);

    print_section("CIRCLE");

    Circle circle(5.0f);

    test_value("Circle area",
               circle.getArea(), 78.5398f);

    test_value("Circle perimeter",
               circle.getPerimeter(), 31.4159f);

    print_section("RECTANGLE");

    Rectangle rectangle(10.0f, 5.0f);

    test_value("Rectangle area",
               rectangle.getArea(), 50.0f);

    test_value("Rectangle perimeter",
               rectangle.getPerimeter(), 30.0f);

    print_section("TRIANGLE");

    Triangle triangle(3.0f, 4.0f, 5.0f);

    test_value("Triangle area",
               triangle.getArea(), 6.0f);

    test_value("Triangle perimeter",
               triangle.getPerimeter(), 12.0f);

    print_section("POLYMORPHISM");

    Shape* shapes[3];

    shapes[0] = new Circle(5.0f);
    shapes[1] = new Rectangle(10.0f, 5.0f);
    shapes[2] = new Triangle(3.0f, 4.0f, 5.0f);

    test_value("Circle through Shape",
               shapes[0]->getArea(), 78.5398f);

    test_value("Rectangle through Shape",
               shapes[1]->getArea(), 50.0f);

    test_value("Triangle through Shape",
               shapes[2]->getArea(), 6.0f);

    for (int i = 0; i < 3; i++)
        delete shapes[i];

    print_section("INVALID TRIANGLES");

    test_invalid_triangle("Zero side", 0.0f, 4.0f, 5.0f);
    test_invalid_triangle("Negative side", -1.0f, 4.0f, 5.0f);
    test_invalid_triangle("A + B == C", 1.0f, 2.0f, 3.0f);
    test_invalid_triangle("A + B < C", 1.0f, 1.0f, 3.0f);
    test_invalid_triangle("A + C < B", 1.0f, 3.0f, 1.0f);
    test_invalid_triangle("B + C < A", 3.0f, 1.0f, 1.0f);

    print_section("INVALID CIRCLES");

    test_invalid_circle("Zero radius", 0.0f);
    test_invalid_circle("Negative radius", -5.0f);

    print_section("INVALID RECTANGLES");

    test_invalid_rectangle("Zero length", 0.0f, 5.0f);
    test_invalid_rectangle("Negative length", -10.0f, 5.0f);
    test_invalid_rectangle("Zero width", 10.0f, 0.0f);
    test_invalid_rectangle("Negative width", 10.0f, -5.0f);

    print_section("TEST SUMMARY");

    std::cout << "Passed: " << testsPassed << std::endl;
    std::cout << "Failed: " << testsFailed << std::endl;
    std::cout << "Total:  " << testsPassed + testsFailed << std::endl;

    if (testsFailed == 0)
        std::cout << "\n\033[1;32mALL TESTS PASSED!\033[0m" << std::endl;
    else
        std::cout << "\n\033[1;31mSOME TESTS FAILED!\033[0m" << std::endl;

    return (testsFailed == 0 ? 0 : 1);
}