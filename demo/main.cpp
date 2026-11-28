#include <iostream>
#include "Archive.h"
#include "ArchiveExceptions.h"

int main()
{
    unsigned char input[] = "AAAAABBBBCCCDDAA";
    unsigned char compressed[100];
    unsigned char restored[100];

    std::cout << "=== LAB 7: ARCHIVE EXCEPTIONS ===\n\n";

    try
    {
        int size = compress(input, 16, compressed, 100);
        int original = decompress(compressed, size, restored, 100);

        restored[original] = 0;

        std::cout << "Original size: 16\n";
        std::cout << "Compressed size: " << size << '\n';
        std::cout << "Restored: " << restored << '\n';
        std::cout << "Ratio: "
            << compressionRatio(16, size) << '\n';
    }
    catch (const std::exception& e)
    {
        std::cout << e.what() << '\n';
    }

    try
    {
        compress(nullptr, 16, compressed, 100);
    }
    catch (const InvalidInputException& e)
    {
        std::cout << "\nInvalidInputException: "
            << e.what() << '\n';
    }

    try
    {
        compress(input, 16, compressed, 1);
    }
    catch (const BufferOverflowException& e)
    {
        std::cout << "BufferOverflowException: "
            << e.what() << '\n';
    }

    try
    {
        unsigned char invalid[] = { 0, 'A' };
        decompress(invalid, 2, restored, 100);
    }
    catch (const InvalidArchiveException& e)
    {
        std::cout << "InvalidArchiveException: "
            << e.what() << '\n';
    }
    try
    {
        try
        {
            compress(nullptr, 16, compressed, 100);
        }
        catch (const ArchiveException& e)
        {
            std::cout << "\nRethrowing: "
                << e.what() << '\n';
            throw;
        }
    }
    catch (const InvalidInputException& e)
    {
        std::cout << "Rethrown exception caught: "
            << e.what() << '\n';
    }
    std::cout << "\nProgram completed successfully\n";

    return 0;
}