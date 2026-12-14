#include "mygit/LooseODB.hpp"
#include "mygit/git_dir_paths.hpp"
#include "mygit/zlib.hpp"
#include "mygit/sha1.hpp"
#include "mygit/temp_write.hpp"

#include <filesystem>
#include <optional>
#include <iostream>
#include <fstream>
#include <stdexcept>
#include <span>
#include <cstddef>

namespace fs = std::filesystem;

std::optional<Object> LooseODB::read(const std::string &sha1) {
    std::string file_path = objects_path().string() + "/"+ sha1.substr(0,2) + "/" + sha1.substr(2);
    if (!fs::exists(file_path))
    {
        return std::nullopt;
    }
    std::ifstream in(file_path, std::ios::binary);
    std::string compressed_con(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>()
    );
    std::string file_content;
    try
    {
        file_content = zdecompress(compressed_con);
    }
    catch(const std::exception& e)
    {
        throw std::runtime_error("failed to decompress " + file_path + ": " + e.what());
    } 
    auto zero_index = file_content.find('\0');
    if(zero_index == std::string::npos) {
        throw std::runtime_error("Object is Corrupted");
    }
    std::string header = file_content.substr(0, zero_index);
    auto space_index = header.find(" ");
    if(space_index == std::string::npos){
        throw std::runtime_error("Object is Corrupted");
    }
    std::string otype = header.substr(0, space_index);
    size_t content_size = std::stoi(std::string(header.substr(space_index+1)));
    std::string actual_content = file_content.substr(zero_index+1);
    if(actual_content.size() != content_size){
        throw std::runtime_error("Object is Corrupted");
    }
    ObjectType type;
    if (otype == "blob") type = ObjectType::Blob;
    else if(otype == "commit") type = ObjectType::Commit;
    else if(otype == "tree") type = ObjectType::Tree;
    else if (otype == "tag") type = ObjectType::Tag;
    else {
        throw std::runtime_error("Type not matched");
    }
    Object content = {
        type,
        actual_content
    };
    return content;
}

std::string LooseODB::write(ObjectType type, std::string data) {
    std::string type_text;
    switch (type)
    {
    case ObjectType::Blob:
        type_text = "blob ";
        break;
    case ObjectType::Commit:
        type_text = "commit ";
        break;
    case ObjectType::Tree:
        type_text = "tree ";
        break;
    case ObjectType::Tag:
        type_text = "tag ";
        break;
    }
    
    data = type_text + std::to_string(data.size()) + '\0' + data;
    std::string compressed_data = zcompress(data);
    std::string content_hash = sha1(data);
    std::string dir_path = objects_path().string()+ "/" +content_hash.substr(0,2);
    fs::create_directory(dir_path);
    temp_write(
        dir_path, 
        content_hash.substr(2), 
        compressed_data
    );
    return content_hash;
}

bool LooseODB::exists(std::string &sha1) {
    std::string file_path = objects_path().string() + "/"+ sha1.substr(0,2) + "/" + sha1.substr(2);
    if (!fs::exists(file_path))
    {
        return false;
    }
    return true;
}