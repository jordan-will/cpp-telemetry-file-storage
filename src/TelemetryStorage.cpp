#include "TelemetryStorage.hpp"

#include <filesystem>
#include <stdexcept>
#include <string>
#include <utility>
#include <fstream>

namespace fs = std::filesystem;

TelemetryStorage::TelemetryStorage(fs::path directory_path) : directory_path(std::move(directory_path))
{
    if (this->directory_path.empty())
    {
        throw std::invalid_argument("Directory path cannot be empty");
    }
}

void TelemetryStorage::ensure_directory() const
{
    try
    {
        if (fs::exists(directory_path))
        {
            if (!fs::is_directory(directory_path))
            {
                throw std::runtime_error("Path exists but is not a directory: " + directory_path.string());
            }

            return;
        }

        const bool created = fs::create_directories(directory_path);
        if (!created)
        {
            throw std::runtime_error("Failed to create directory: " + directory_path.string());
        }
    }
    catch (const fs::filesystem_error &e)
    {
        throw std::runtime_error(
            std::string("Filesystem error while ensuring directory: ") +
            directory_path.string() + " : " + e.what());
    }
}

void TelemetryStorage::append_record(const std::string &serialized_record) const
{
    if (serialized_record.empty())
    {
        throw std::invalid_argument("Cannot store an empty telemetry record");
    }

    const std::filesystem::path file_path =
        directory_path / "application.log";

    std::ofstream file(file_path, std::ios::app);

    if (!file.is_open())
    {
        throw std::runtime_error(
            "Failed to open storage file: " + file_path.string());
    }

    file << serialized_record << '\n';

    if (!file.good())
    {
        throw std::runtime_error(
            "Failed to write telemetry record: " + file_path.string());
    }
}
