#include "mygit/commands.hpp"
#include "mygit/temp_write.hpp"

#include <filesystem>

namespace fs = std::filesystem;
namespace {
    std::vector<std::string> cr_dirs = {
        ".git",
        ".git/objects",
        ".git/objects/info",
        ".git/objects/pack",
        ".git/refs",
        ".git/refs/heads",
        ".git/refs/tags",
        ".git/hooks",
        ".git/info"
    };
    std::string description = "Unnamed repository; edit this file 'description' to name the repository.\n";
    std::string head = "ref: refs/heads/master\n";
    std::string config = "[core]\n\trepositoryformatversion = 0\n\tfilemode = true\n\tbare = false\n\tlogallrefupdates = true";
    std::string exclude = "# git ls-files --others --exclude-from=.git/info/exclude\n# Lines that start with '#' are comments.\n# For a project mostly in C, the following would be a good set of\n# exclude patterns (uncomment them if you want to use them):\n# *.[oa]\n# *~";

}
int init_fun(){
    if (fs::exists(".git"))
    {
        std::cerr << ".git directory already exist\n";
        return 1;
    }
    for (std::string dir : cr_dirs)
    {
        fs::create_directories(dir);
    }
    if(temp_write(".git", "config", config)) return 1;
    if(temp_write(".git", "description", description)) return 1;
    if(temp_write(".git", "HEAD", head)) return 1;
    if(temp_write(".git/info", "exclude", exclude)) return 1;
    return 0;
}