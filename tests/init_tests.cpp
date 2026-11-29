#include "mygit/commands.hpp"

#include <gtest/gtest.h>
#include <filesystem>
#include <string>

namespace fs = std::filesystem;

TEST(INITTests, GitDirNotExist){
    if(fs::exists(".git")){
        auto n = fs::remove_all(".git");
    }
    testing::internal::CaptureStderr();
    int rc = init_fun();
    std::string output = testing::internal::GetCapturedStderr();
    EXPECT_EQ(output, "");
    EXPECT_EQ(rc, 0);
}

TEST(INITTests, GitDirExist){
    fs::create_directory(".git");
    testing::internal::CaptureStderr();
    int rc = init_fun();
    std::string output = testing::internal::GetCapturedStderr();
    EXPECT_EQ(output, ".git directory already exist\n");
    EXPECT_EQ(rc, 1);
}