#pragma once
#pragma once

#if defined(ARCHIVE_STATIC)
#define ARCHIVE_API extern "C"
#elif defined(ARCHIVE_EXPORTS)
#define ARCHIVE_API extern "C" __declspec(dllexport)
#else
#define ARCHIVE_API extern "C" __declspec(dllimport)
#endif

ARCHIVE_API int compress(
    const unsigned char* input, int inputSize,
    unsigned char* output, int outputCapacity);

ARCHIVE_API int decompress(
    const unsigned char* input, int inputSize,
    unsigned char* output, int outputCapacity);

ARCHIVE_API double compressionRatio(
    int originalSize, int compressedSize);

ARCHIVE_API int isValidArchive(
    const unsigned char* data, int size);