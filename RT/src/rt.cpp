#include <cstdlib>
#include <iostream>
#include "rt.hpp"

int main(int argc, char* argv[])
{
    if (argc <= 1)
    {
        std::cout << "At least one command-line argument required\n";
        return EXIT_FAILURE;
    }
 
    std::cout << "Grocessing: " << argv[1] << '...\n';
    return EXIT_SUCCESS;
}