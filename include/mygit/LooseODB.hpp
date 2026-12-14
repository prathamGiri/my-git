#pragma once

#include "mygit/ObjectDatabase.hpp"

#include <optional>
#include <string>
#include <vector>
#include <span>
#include <cstddef>

class LooseODB : public ObjectDatabase
{
public:
    std::optional<Object> read(const std::string &sha1) override;
    std::string write(ObjectType type, std::string data) override;
    bool exists(std::string &sha1) override;
};
