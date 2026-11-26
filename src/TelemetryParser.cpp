#include "TelemetryParser.hpp"

#include <iomanip>
#include <sstream>
#include <limits>

std::string TelemetryParser::serialize(const TelemetryRecord &record) const
{
    std::ostringstream oss;
    oss << record.get_timestamp() << "|"
        << to_string(record.get_severity()) << "|"
        << to_string(record.get_device_type()) << "|"
        << std::setprecision(std::numeric_limits<double>::max_digits10) << record.get_value() << "|"
        << record.get_message();
    return oss.str();
}