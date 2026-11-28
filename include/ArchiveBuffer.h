#pragma once

#include <vector>
#include <cstdint>
#include "Archive.h"
#include "ArchiveExceptions.h"

class ArchiveBuffer
{
private:
    std::vector<unsigned char> data_;

public:
    static uint32_t checksum(
        const std::vector<unsigned char>& data) noexcept
    {
        uint32_t result = 2166136261u;

        for (unsigned char value : data)
        {
            result ^= value;
            result *= 16777619u;
        }

        return result;
    }

    void compressData(
        const std::vector<unsigned char>& input,
        int capacity)
    {
        if (input.empty() or input.size() > 1000000 or
            capacity <= 0 or capacity > 2000000)
        {
            throw InvalidInputException("Invalid buffer size");
        }

        std::vector<unsigned char> temporary(capacity);

        int size = compress(
            input.data(),
            static_cast<int>(input.size()),
            temporary.data(),
            capacity);

        temporary.resize(size);
        data_.swap(temporary);
    }

    void decompressData(
        const std::vector<unsigned char>& input,
        int capacity,
        uint32_t expectedChecksum,
        int mode = 1)
    {
        if (mode != 1)
            throw InvalidInputException("Invalid archive mode");

        if (input.empty() or input.size() > 2000000)
            throw InvalidArchiveException("Invalid archive header");

        if (capacity <= 0 or capacity > 1000000)
            throw InvalidInputException("Invalid output size");

        if (!isValidArchive(
            input.data(),
            static_cast<int>(input.size())))
        {
            throw InvalidArchiveException("Corrupted archive");
        }

        std::vector<unsigned char> temporary(capacity);

        int size = decompress(
            input.data(),
            static_cast<int>(input.size()),
            temporary.data(),
            capacity);

        temporary.resize(size);

        if (checksum(temporary) != expectedChecksum)
            throw InvalidArchiveException("Checksum mismatch");

        data_.swap(temporary);
    }

    const std::vector<unsigned char>& data() const noexcept
    {
        return data_;
    }

    bool empty() const noexcept
    {
        return data_.empty();
    }

    void clear() noexcept
    {
        data_.clear();
    }

    ~ArchiveBuffer() noexcept = default;
};