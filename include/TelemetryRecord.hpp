#pragma once

#include <optional>
#include <string>
#include <string_view>

enum class Severity
{
    Debug,
    Info,
    Warning,
    Error,
    Critical
};

enum class DeviceType
{
    Sensor,
    Actuator,
    Gateway,
    Controller
};

constexpr std::string_view to_string(Severity severity)
{
    switch (severity)
    {
    case Severity::Debug:
        return "DEBUG";
    case Severity::Info:
        return "INFO";
    case Severity::Warning:
        return "WARNING";
    case Severity::Error:
        return "ERROR";
    case Severity::Critical:
        return "CRITICAL";
    }
    return "UNKNOWN";
}

constexpr std::string_view to_string(DeviceType device_type)
{
    switch (device_type)
    {
    case DeviceType::Sensor:
        return "SENSOR";
    case DeviceType::Actuator:
        return "ACTUATOR";
    case DeviceType::Gateway:
        return "GATEWAY";
    case DeviceType::Controller:
        return "CONTROLLER";
    }
    return "UNKNOWN";
}

constexpr std::optional<Severity> parse_severity(std::string_view text)
{
    if (text == "DEBUG")
        return Severity::Debug;
    if (text == "INFO")
        return Severity::Info;
    if (text == "WARNING")
        return Severity::Warning;
    if (text == "ERROR")
        return Severity::Error;
    if (text == "CRITICAL")
        return Severity::Critical;
    return std::nullopt;
}

constexpr std::optional<DeviceType> parse_device_type(std::string_view text)
{
    if (text == "SENSOR")
        return DeviceType::Sensor;
    if (text == "ACTUATOR")
        return DeviceType::Actuator;
    if (text == "GATEWAY")
        return DeviceType::Gateway;
    if (text == "CONTROLLER")
        return DeviceType::Controller;
    return std::nullopt;
}

constexpr bool is_valid(Severity severity)
{
    switch (severity)
    {
    case Severity::Debug:
    case Severity::Info:
    case Severity::Warning:
    case Severity::Error:
    case Severity::Critical:
        return true;
    }

    return false;
}

class TelemetryRecord
{
private:
    std::string timestamp;
    Severity severity;
    DeviceType device_type;
    double value;
    std::string message;

    static void validate_timestamp(const std::string &timestamp);
    static void validate_value(double value);
    static void validate_message(const std::string &message);

public:
    explicit TelemetryRecord(std::string timestamp, Severity severity,
                             DeviceType device_type, double value,
                             std::string message);

    /*void set_timestamp(std::string new_timestamp);
    void set_severity(Severity new_severity);
    void set_device_type(DeviceType new_device_type);
    void set_value(double new_value);
    void set_message(std::string new_message);*/

    const std::string &get_timestamp() const;
    Severity get_severity() const;
    DeviceType get_device_type() const;
    const std::string &get_message() const;
    double get_value() const;
};