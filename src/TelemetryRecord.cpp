#include "TelemetryRecord.hpp"

#include <stdexcept>
#include <utility>
#include <cmath>

void TelemetryRecord::validate_timestamp(const std::string &timestamp)
{
    if (timestamp.empty())
        throw std::invalid_argument("Timestamp cannot be empty");
}

void TelemetryRecord::validate_value(double value)
{
    if (!std::isfinite(value))
        throw std::invalid_argument("Value must be finite");
}

void TelemetryRecord::validate_message(const std::string &message)
{
    if (message.find_first_of("|\n\r") != std::string::npos)
        throw std::invalid_argument("Message has invalid format");
}

TelemetryRecord::TelemetryRecord(
    std::string timestamp,
    Severity severity,
    DeviceType device_type,
    double value,
    std::string message)
    : timestamp(std::move(timestamp)),
      severity(severity),
      device_type(device_type),
      value(value),
      message(std::move(message))
{
    validate_timestamp(this->timestamp);
    validate_value(this->value);
    validate_message(this->message);
}

const std::string &TelemetryRecord::get_timestamp() const
{
    return timestamp;
}

Severity TelemetryRecord::get_severity() const
{
    return severity;
}

DeviceType TelemetryRecord::get_device_type() const
{
    return device_type;
}

double TelemetryRecord::get_value() const
{
    return value;
}

const std::string &TelemetryRecord::get_message() const
{
    return message;
}

/*
void TelemetryRecord::set_timestamp(std::string new_timestamp)
{
    validate_timestamp(new_timestamp);

    timestamp = std::move(new_timestamp);
}

void TelemetryRecord::set_message(std::string new_message)
{
    validate_message(new_message);

    message = std::move(new_message);
}

void TelemetryRecord::set_severity(Severity new_severity)
{
    severity = new_severity;
}

void TelemetryRecord::set_device_type(DeviceType new_device_type)
{
    device_type = new_device_type;
}

void TelemetryRecord::set_value(double new_value)
{
    validate_value(new_value);
    value = new_value;
}
*/