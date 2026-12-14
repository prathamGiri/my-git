#include <filesystem>
#include <string>

inline std::filesystem::path cwd() { return std::filesystem::current_path(); }
inline std::filesystem::path git_dir() { return cwd() / ".git"; }
inline std::filesystem::path objects_path() { return git_dir() / "objects"; } 