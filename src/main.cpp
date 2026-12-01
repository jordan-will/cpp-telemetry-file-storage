
#include "TelemetryRecord.hpp"
#include "TelemetryParser.hpp"
#include "TelemetryStorage.hpp"

#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

int main()
{
    try
    {
        // define the storage location
        const std::filesystem::path storage_directory{"storage"};
        const std::filesystem::path storage_file =
            storage_directory / "application.log";

        // create a telemetry record
        const TelemetryRecord record(
            "2026-12-01T15:30:00",
            Severity::Info,
            DeviceType::Sensor,
            25.6,
            "Temperature measurement received");

        // serialize the record
        const TelemetryParser parser;
        const std::string serialized_record = parser.serialize(record);

        // initialize storage and ensure the directory exists
        TelemetryStorage storage(storage_directory);
        storage.ensure_directory();

        // Persist the record
        storage.append_record(serialized_record);

        // report success
        std::cout << "Telemetry record successfully stored.\n";
        std::cout << "Storage file: " << storage_file << '\n';
        std::cout << "Serialized record: " << serialized_record << '\n';

        return 0;
    }
    catch (const std::exception &error)
    {
        std::cerr << "Application error: " << error.what() << '\n';
        return 1;
    }
}
