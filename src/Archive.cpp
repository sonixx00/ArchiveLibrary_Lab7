#include "Archive.h"
#include "ArchiveExceptions.h"

int compress(const unsigned char* input, int inputSize,
    unsigned char* output, int outputCapacity)
{
    if (!input or !output or inputSize <= 0 or
        outputCapacity <= 0)
        throw InvalidInputException("Invalid input data");

    int i = 0;
    int j = 0;

    while (i < inputSize)
    {
        unsigned char value = input[i];
        int count = 1;

        while (count < inputSize - i and
            input[i + count] == value and
            count < 255)
        {
            count++;
        }

        if (outputCapacity - j < 2)
            throw BufferOverflowException("Output buffer is too small");

        output[j++] = static_cast<unsigned char>(count);
        output[j++] = value;

        i += count;
    }

    return j;
}

int isValidArchive(const unsigned char* data, int size)
{
    if (!data or size <= 0 or size % 2 != 0)
        return 0;

    for (int i = 0; i < size; i += 2)
    {
        if (data[i] == 0)
            return 0;
    }

    return 1;
}

int decompress(const unsigned char* input, int inputSize,
    unsigned char* output, int outputCapacity)
{
    if (!input or !output or inputSize <= 0 or
        outputCapacity <= 0)
        throw InvalidInputException("Invalid input data");

    if (!isValidArchive(input, inputSize))
        throw InvalidArchiveException("Invalid archive format");

    int j = 0;

    for (int i = 0; i < inputSize; i += 2)
    {
        int count = input[i];
        unsigned char value = input[i + 1];

        if (count > outputCapacity - j)
            throw BufferOverflowException("Output buffer is too small");

        for (int k = 0; k < count; k++)
            output[j++] = value;
    }

    return j;
}

double compressionRatio(int originalSize,
    int compressedSize)
{
    if (originalSize <= 0 or compressedSize <= 0)
        throw InvalidInputException("Invalid archive sizes");

    return static_cast<double>(compressedSize) /
        originalSize;
}