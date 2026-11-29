#include "mygit/commands.hpp"
#include "mygit/zlib.hpp"

#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>

namespace fs = std::filesystem;
namespace {
    std::pair<size_t, std::string_view> extract_info(std::string &file_content, size_t &zero_index){
        std::string_view header = file_content.substr(0, zero_index);
        size_t content_size = std::stoi(std::string(header.substr(header.find(" ")+1)));
        std::string_view actual_content = file_content.substr(zero_index+1);
        return {content_size, actual_content};
    }
}
int cat_file(const std::string &filename){
    if (!fs::exists(filename))
    {
        std::cerr << "File does not exist!\n";
        return 1;
    }
    std::ifstream in(filename, std::ios::binary);
    std::string compressed_con(
        (std::istreambuf_iterator<char>(in)),
        std::istreambuf_iterator<char>()
    );
    std::string file_content = zdecompress(compressed_con);

    if (filename.find(".git/objects") == std::string::npos)
    {
        auto zero_index = file_content.find('\0');
        if(!zero_index) {
            std::cerr << "Object is Corrupted\n";
            return 1;
        }
        std::pair<size_t, std::string_view> out = extract_info(file_content, zero_index);
        if(out.second.size() != out.first){
            std::cerr << "Content is corrupted\n";
            return 1;
        }
        std::cout << out.second;
        return 0;
    }
    std::string dir_name = filename.substr(std::string(".git/objects").size()+1, 2);
    std::string obj_name = filename.substr(std::string(".git/objects").size()+4);
    std::string hash_value = dir_name+obj_name;

    if (zcompress(file_content) != hash_value)
    {
        std::cout << "File is Corrupted\n";
        return 1;
    }
    auto zero_index = file_content.find('\0');
    if(!zero_index) {
        std::cerr << "Object is Corrupted\n";
        return 1;
    }
    std::pair<size_t, std::string_view> out = extract_info(file_content, zero_index);
    if(out.second.size() != out.first){
        std::cerr << "Content is corrupted\n";
        return 1;
    }
}