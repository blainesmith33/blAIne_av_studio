#include <blaine/core/engine.hpp>

#include <iostream>

int main()
{
    std::cout << blaine::core::startup_banner() << '\n';
    std::cout << "Engine initialized successfully.\n";

    return 0;
}
