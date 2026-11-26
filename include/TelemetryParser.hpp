#pragma once

#include "TelemetryRecord.hpp"
#include <string>

class TelemetryParser
{
public:
    std::string serialize(const TelemetryRecord &record) const;
};