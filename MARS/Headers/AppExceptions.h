#pragma once

#include <stdexcept>
#include <string>

namespace mars {

// Base custom exception class for MARS - Planet Explorer
class AppException : public std::runtime_error {
public:
    explicit AppException(const std::string& message)
        : std::runtime_error(message) {}
    ~AppException() noexcept override = default;
};

// Thrown when reading or writing local data files fails
class FileIOException : public AppException {
public:
    explicit FileIOException(const std::string& filePath, const std::string& reason)
        : AppException("File I/O error [" + filePath + "]: " + reason),
          filePath_(filePath) {}

    const std::string& getFilePath() const noexcept { return filePath_; }

private:
    std::string filePath_;
};

// Thrown when a data line in planets.txt / locations.txt is malformed
class DataParseException : public AppException {
public:
    explicit DataParseException(const std::string& context, int lineNumber = -1)
        : AppException("Data parse error (line " + std::to_string(lineNumber) + "): " + context),
          lineNumber_(lineNumber) {}

    int getLineNumber() const noexcept { return lineNumber_; }

private:
    int lineNumber_;
};

// Thrown when an image or texture asset cannot be loaded
class AssetLoadException : public AppException {
public:
    explicit AssetLoadException(const std::string& assetPath)
        : AppException("Failed to load asset: " + assetPath),
          assetPath_(assetPath) {}

    const std::string& getAssetPath() const noexcept { return assetPath_; }

private:
    std::string assetPath_;
};

// Thrown when an invalid planet index or location selection is requested
class InvalidSelectionException : public AppException {
public:
    explicit InvalidSelectionException(const std::string& detail)
        : AppException("Invalid selection: " + detail) {}
};

} // namespace mars
