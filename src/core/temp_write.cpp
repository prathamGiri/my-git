#include "mygit/temp_write.hpp"

#include <string>
#include <fstream>
#include <filesystem>
#include <iostream>
#include <random>

namespace fs = std::filesystem;

namespace {
    std::string random_name(std::size_t len = 5) {
        static const char chars[] = "abcdefghijklmnopqrstuvwxyz0123456789";
        static std::mt19937_64 rng{std::random_device{}()};
        std::uniform_int_distribution<std::size_t> pick(0, sizeof(chars) - 2);
        std::string s;
        for (std::size_t i = 0; i < len; ++i) s += chars[pick(rng)];
        return s;
    }
}

int temp_write(std::string filepath, std::string filename, std::string &file_content){
    if(!fs::exists(filepath)){
        std::cerr << "File Path does not exist\n";
        return 1;
    }
    if(fs::exists(filepath+"/"+filename)){
        std::cerr << "File already exist\n";
        return 1;
    }
    std::string temp_file = filepath+"/temp_"+random_name();
    std::ofstream out(temp_file, std::ios::binary);
    if(!out){
        std::cerr << "Error opening file\n";
        return 1;
    }
    out << file_content;
    out.flush();
    if(!out) {
        std::cerr << "Write to file failed!\n";
        return 1;
    }
    out.close();
    if(!out){
        std::cerr << "File Close Failed!\n";
        return 1;
    }
    fs::rename(temp_file, filepath+"/"+filename);
    return 0;
}