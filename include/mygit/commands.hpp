#pragma once

#include <string>
#include <vector>
#include <iostream>

int hash_object(std::vector<std::string> &args, std::istream &in = std::cin);
int init_fun();
int cat_file(const std::string &filename);