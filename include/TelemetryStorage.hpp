#pragma once

#include <filesystem>

class TelemetryStorage
{
private:
    std::filesystem::path directory_path;

public:
    explicit TelemetryStorage(std::filesystem::path directory_path);

    void ensure_directory() const;

    void append_record(const std::string &serialized_record) const;
};
