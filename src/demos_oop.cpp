#include <l1/demos.hpp>
#include <l1/buffer.hpp>
#include <l1/tasks.hpp>

#include <iostream>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

namespace paoo {

void demoOperatorsAndPolymorphism()
{
    std::cout << std::endl << "=== Operators, inheritance, namespaces ===" << std::endl;

    // Operator overloading
    Buffer a("a", 3, 1), b("b", 3, 2);
    Buffer c = a + b;
    c += a;
    c[0] = 10;
    std::cout << c << std::endl;
    std::cout << "c == a: " << (c == a) << ", c != a: " << (c != a) << std::endl;

    a = b;                    // copy assignment
    std::cout << "after a = b: " << a << std::endl;
    a = std::move(c);         // move assignment
    std::cout << "after a = std::move(c): " << a << ", c.size = " << c.size() << std::endl;

    // Namespaces: a short alias instead of paoo::tasks::
    namespace pt = paoo::tasks;

    // Interface + abstract class + two concrete subclasses
    static_assert(std::is_abstract<pt::ITask>::value, "interface");
    static_assert(std::is_abstract<pt::BufferTask>::value, "abstract class");
    // pt::BufferTask t("x", 1, 1);   // error: cannot instantiate an abstract class

    std::vector<std::unique_ptr<pt::ITask>> list;
    list.push_back(std::make_unique<pt::SumTask>("data", 4, 3));
    list.push_back(std::make_unique<pt::SquareSumTask>("data", 4, 3));

    for (const auto& task : list)
    {
        task->run();          // dynamic dispatch
        std::cout << task->describe() << " = " << task->result() << std::endl;
    }
}

} // namespace paoo