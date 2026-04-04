#ifndef ISERIALIZABLE_HPP
#define ISERIALIZABLE_HPP

#include "json.hpp"
using json = nlohmann::json;

class ISerializable {
public:
    virtual ~ISerializable() = default;
    virtual json serialize() const = 0;
};

#endif