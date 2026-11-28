#include <iostream>
#include <exception>
#include <string>

int main()
{
    std::cout << "=== EXCEPTION ANTIPATTERNS ===\n\n";

    try
    {
        throw 15;
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    catch (...)
    {
        std::cout << "Integer exception caught by catch (...)\n";
    }

    try
    {
        throw std::string("Archive error");
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }
    catch (...)
    {
        std::cout << "String exception caught by catch (...)\n";
    }

    return 0;
}