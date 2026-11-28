#pragma once
#include <stdexcept>

class ArchiveException : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

class InvalidInputException : public ArchiveException
{
public:
    using ArchiveException::ArchiveException;
};

class BufferOverflowException : public ArchiveException
{
public:
    using ArchiveException::ArchiveException;
};

class InvalidArchiveException : public ArchiveException
{
public:
    using ArchiveException::ArchiveException;
};