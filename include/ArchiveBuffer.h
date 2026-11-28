#pragma once

#include <vector>
#include "Archive.h"
#include "ArchiveExceptions.h"

class ArchiveBuffer
{
private:
    std::vector<unsigned char> data_;

public:
    // Strong exception guarantee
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

    const std::vector<unsigned char>& data() const noexcept
    {
        return data_;
    }

    bool empty() const noexcept
    {
        return data_.empty();
    }

    // No-throw guarantee
    void clear() noexcept
    {
        data_.clear();
    }

    ~ArchiveBuffer() noexcept = default;
};