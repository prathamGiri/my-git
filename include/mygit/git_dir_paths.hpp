#include <filesystem>
#include <string>
namespace{
    inline std::filesystem::path cwd() { return std::filesystem::current_path(); }
    inline std::filesystem::path repo_root(){
        std::filesystem::path p = cwd();
        while (true)
        {
            if (std::filesystem::is_directory(p / ".git")) return p;
            if (p == p.root_path()) return cwd();
            p = p.parent_path();        
        }
        
    }
}

inline std::filesystem::path git_dir() { return repo_root() / ".git"; }
inline std::filesystem::path objects_path() { return git_dir() / "objects"; } 