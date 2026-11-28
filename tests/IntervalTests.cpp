#include <gtest/gtest.h>
#include "Archive.h"
#include "ArchiveExceptions.h"
#include "ArchiveBuffer.h"

TEST(ArchiveTests, Compression)
{
    unsigned char input[] = { 'A', 'A', 'A', 'B' };
    unsigned char output[10];

    EXPECT_EQ(compress(input, 4, output, 10), 4);
    EXPECT_EQ(output[0], 3);
    EXPECT_EQ(output[1], 'A');
    EXPECT_EQ(output[2], 1);
    EXPECT_EQ(output[3], 'B');
}

TEST(ArchiveTests, Decompression)
{
    unsigned char input[] = { 3, 'A', 1, 'B' };
    unsigned char output[10];

    EXPECT_EQ(decompress(input, 4, output, 10), 4);
    EXPECT_EQ(output[0], 'A');
    EXPECT_EQ(output[3], 'B');
}

TEST(ArchiveTests, CompressionRatio)
{
    EXPECT_NEAR(compressionRatio(16, 10), 0.625, 0.0001);
}

TEST(ArchiveTests, ValidArchive)
{
    unsigned char input[] = { 3, 'A' };
    EXPECT_EQ(isValidArchive(input, 2), 1);
}

TEST(ArchiveTests, InvalidInput)
{
    unsigned char output[10];

    EXPECT_THROW(
        compress(nullptr, 4, output, 10),
        InvalidInputException);
}

TEST(ArchiveTests, SmallBuffer)
{
    unsigned char input[] = { 'A', 'B' };
    unsigned char output[1];

    EXPECT_THROW(
        compress(input, 2, output, 1),
        BufferOverflowException);
}

TEST(ArchiveTests, InvalidArchive)
{
    unsigned char input[] = { 0, 'A' };
    unsigned char output[10];

    EXPECT_EQ(isValidArchive(input, 2), 0);

    EXPECT_THROW(
        decompress(input, 2, output, 10),
        InvalidArchiveException);
}

TEST(ArchiveTests, InvalidRatio)
{
    EXPECT_THROW(
        compressionRatio(0, 10),
        InvalidInputException);
}

TEST(ArchiveTests, BoundaryValue)
{
    std::vector<unsigned char> input(256, 'A');
    unsigned char output[10];

    EXPECT_EQ(compress(input.data(), 256, output, 10), 4);
    EXPECT_EQ(output[0], 255);
    EXPECT_EQ(output[2], 1);
}

TEST(ArchiveTests, StrongGuarantee)
{
    ArchiveBuffer buffer;

    buffer.compressData({ 'A', 'A', 'A' }, 10);

    auto previous = buffer.data();

    EXPECT_THROW(
        buffer.compressData({ 'A', 'B' }, 1),
        BufferOverflowException);

    EXPECT_EQ(buffer.data(), previous);
}

TEST(ArchiveTests, ClearBuffer)
{
    ArchiveBuffer buffer;

    EXPECT_TRUE(buffer.empty());

    buffer.compressData({ 'A', 'A' }, 10);
    EXPECT_FALSE(buffer.empty());

    buffer.clear();
    EXPECT_TRUE(buffer.empty());
}