#pragma once

#include <iosfwd>
#include <string>

#include "saving/EnumNames.h"
#include "saving/GameSnapshot.h"

class SnapshotWriter {
private:
    EnumNames names_;

    std::string encode(const std::string& text) const;
    void writeStatus(std::ostream& out, const std::string& keyword,
                     const GameSnapshot::StatusData& status) const;

public:
    void write(const GameSnapshot& snapshot, std::ostream& out) const;
};
