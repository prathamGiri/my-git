#include "mygit/commands.hpp"
#include "mygit/zlib.hpp"
#include "mygit/sha1.hpp"
#include "mygit/git_dir_paths.hpp"

#include <string>
#include <filesystem>
#include <iostream>
#include <fstream>

namespace fs = std::filesystem;
// namespace {
//     std::pair<size_t, std::string_view> extract_info(std::string &file_content, size_t &zero_index){
//         std::string_view header = file_content.substr(0, zero_index);
//         size_t content_size = std::stoi(std::string(header.substr(header.find(" ")+1)));
//         std::string_view actual_content = file_content.substr(zero_index+1);
//         return {content_size, actual_content};
//     }
// }
int cat_file(const std::vector<std::string> &args){
    if (args.size() < 1)
    {
        std::cerr << "Usage: mygit cat-file <option> [filename/hash]";
        return 1;
    }
    if (args[0] == "-p")
    {
        if (args.size() < 2)
        {
            std::cerr << "Usage: mygit cat-file -p [hash]\n";
            return 1;
        }
        std::string file_path = objects_path().string()
                                +"/"
                                + args[1].substr(0,2) 
                                + "/" 
                                + args[1].substr(2, args[1].size()-2);
        if (!fs::exists(file_path))
        {
            std::cerr << "File does not exist!\n";
            return 1;
        }
        std::ifstream in(file_path, std::ios::binary);
        std::string compressed_con(
            (std::istreambuf_iterator<char>(in)),
            std::istreambuf_iterator<char>()
        );
        std::string file_content = zdecompress(compressed_con);
        auto zero_index = file_content.find('\0');
        if(zero_index == std::string::npos) {
            std::cerr << "Object is Corrupted\n";
            return 1;
        }
        std::string header = file_content.substr(0, zero_index);
        size_t content_size = std::stoi(std::string(header.substr(header.find(" ")+1)));
        std::string actual_content = file_content.substr(zero_index+1);
        if(actual_content.size() != content_size){
            std::cerr << "Content is corrupted\n";
            return 1;
        }
        if (sha1(file_content) != args[1])
        {
            std::cout << "File is Corrupted\n";
            return 1;
        }
        std::cout << actual_content;
        return 0;
    }else
    {
        std::cerr << "Usage: mygit cat-file <option> [filename/hash]";
        return 1;
    }
    
    
    // if (!fs::exists(filename))
    // {
    //     std::cerr << "File does not exist!\n";
    //     return 1;
    // }
    // std::ifstream in(filename, std::ios::binary);
    // std::string compressed_con(
    //     (std::istreambuf_iterator<char>(in)),
    //     std::istreambuf_iterator<char>()
    // );
    // std::string file_content = zdecompress(compressed_con);

    // if (filename.find(object_path) == std::string::npos)
    // {
    //     auto zero_index = file_content.find('\0');
    //     if(!zero_index) {
    //         std::cerr << "Object is Corrupted\n";
    //         return 1;
    //     }
    //     std::pair<size_t, std::string_view> out = extract_info(file_content, zero_index);
    //     if(out.second.size() != out.first){
    //         std::cerr << "Content is corrupted\n";
    //         return 1;
    //     }
    //     std::cout << out.second;
    //     return 0;
    // }
    // std::string dir_name = filename.substr(std::string(object_path).size()+1, 2);
    // std::string obj_name = filename.substr(std::string(object_path).size()+4);
    // std::string hash_value = dir_name+obj_name;

    // if (zcompress(file_content) != hash_value)
    // {
    //     std::cout << "File is Corrupted\n";
    //     return 1;
    // }
    // auto zero_index = file_content.find('\0');
    // if(!zero_index) {
    //     std::cerr << "Object is Corrupted\n";
    //     return 1;
    // }
    // std::pair<size_t, std::string_view> out = extract_info(file_content, zero_index);
    // if(out.second.size() != out.first){
    //     std::cerr << "Content is corrupted\n";
    //     return 1;
    // }
    // std::cout << out.second;
    // return 0;
}