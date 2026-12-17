#pragma once

#include <optional>

class IKeyReader {
public:
    virtual ~IKeyReader() = default;

    virtual std::optional<char> readKey() = 0;
};
//just to read
