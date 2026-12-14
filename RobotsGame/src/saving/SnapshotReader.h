#pragma once

#include <iosfwd>
#include <string>
#include <vector>

#include "saving/EnumNames.h"
#include "saving/GameSnapshot.h"

class SnapshotReader {
private:
    static constexpr long long kMaxCount = 100000;

    EnumNames names_;

    std::vector<std::string> nextRecord(std::istream& in, int& line,
                                        const std::string& keyword) const;
    std::string decode(const std::string& text) const;

    long long toNumber(const std::string& token, int line,
                       const std::string& what) const;
    int toInt(const std::string& token, int line, const std::string& what) const;
    bool toFlag(const std::string& token, int line, const std::string& what) const;
    std::size_t toCount(const std::string& token, int line,
                        const std::string& what) const;

    void requireTokens(const std::vector<std::string>& tokens, std::size_t count,
                       int line) const;

    GameSnapshot::StatusData readStatus(const std::vector<std::string>& tokens,
                                        std::size_t& index, int line) const;
    GameSnapshot::CellData readCell(std::istream& in, int& line) const;
    GameSnapshot::RobotData readRobot(std::istream& in, int& line) const;

public:
    GameSnapshot read(std::istream& in) const;
};
