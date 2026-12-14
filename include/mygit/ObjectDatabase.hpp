#pragma once

#include <optional>
#include <string>
#include <vector>
#include <span>
#include <cstddef>

enum class ObjectType{
    Blob, Commit, Tree, Tag
};

struct Object{
    ObjectType type;
    std::string data;
};

class ObjectDatabase
{
public:
    virtual ~ObjectDatabase() = default;
    virtual std::optional<Object> read(const std::string &sha1) = 0;
    virtual std::string write(ObjectType type, std::string data) = 0;
    virtual bool exists(std::string &sha1) = 0;
};
