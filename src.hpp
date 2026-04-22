#include <string>
#include <cstring>
#include <vector>
#include <map>
#include <functional>
// WARNING: NO more headers allowed!

using std::pair;
using std::string;
using std::vector;
using std::map;
using std::function;

namespace final {
    class arguments {
    private:
        // WARNING: You cannot add more member variables.
        int _argc;
        char** _argv;

        static vector<string> split_cmd(const string& cmd) {
            vector<string> tokens;
            const char* s = cmd.c_str();
            size_t n = cmd.size();
            size_t i = 0;
            while (i < n) {
                while (i < n && s[i] == ' ') ++i;
                if (i >= n) break;
                size_t j = i;
                while (j < n && s[j] != ' ') ++j;
                tokens.emplace_back(cmd.substr(i, j - i));
                i = j;
            }
            return tokens;
        }

        static char* dup_cstr(const string& src) {
            char* p = new char[src.size() + 1];
            if (!src.empty()) {
                std::memcpy(p, src.data(), src.size());
            }
            p[src.size()] = '\0';
            return p;
        }

        void free_storage() {
            if (_argv) {
                for (int i = 0; i < _argc; ++i) {
                    delete[] _argv[i];
                }
                delete[] _argv;
            }
            _argv = nullptr;
            _argc = 0;
        }

        void deep_copy_from(const arguments& other) {
            _argc = other._argc;
            if (_argc == 0 || other._argv == nullptr) {
                _argv = nullptr;
                return;
            }
            _argv = new char*[_argc + 1];
            for (int i = 0; i < _argc; ++i) {
                _argv[i] = dup_cstr(other._argv[i]);
            }
            _argv[_argc] = nullptr;
        }

    public:
        arguments() : _argc(0), _argv(nullptr) {}

        explicit arguments(const string& cmd) : _argc(0), _argv(nullptr) {
            if (cmd.empty()) {
                return;
            }
            vector<string> tokens = split_cmd(cmd);
            _argc = static_cast<int>(tokens.size());
            if (_argc == 0) {
                _argv = nullptr;
                return;
            }
            _argv = new char*[_argc + 1];
            for (int i = 0; i < _argc; ++i) {
                _argv[i] = dup_cstr(tokens[i]);
            }
            _argv[_argc] = nullptr;
        }

        ~arguments() {
            free_storage();
        }

        // Deep copy semantics
        arguments(const arguments& other) : _argc(0), _argv(nullptr) {
            deep_copy_from(other);
        }
        arguments& operator=(const arguments& other) {
            if (this != &other) {
                free_storage();
                deep_copy_from(other);
            }
            return *this;
        }
        // Move semantics
        arguments(arguments&& other) noexcept : _argc(other._argc), _argv(other._argv) {
            other._argc = 0;
            other._argv = nullptr;
        }
        arguments& operator=(arguments&& other) noexcept {
            if (this != &other) {
                free_storage();
                _argc = other._argc;
                _argv = other._argv;
                other._argc = 0;
                other._argv = nullptr;
            }
            return *this;
        }

        // WARNING: You cannot modify the following functions
        int argc() const { return _argc; }
        char** argv() const { return _argv; }
    };

    // You don't need to modify shell.
    class shell {
    private:
        map<int, arguments> running_list;
    public:
        shell() = default;

        void run(int pid, const string& cmd, const function<void(int, char**)>& invoked) {
            running_list.emplace(pid, cmd);
            invoked(running_list[pid].argc(), running_list[pid].argv());
        }

        int subprocessExit(int pid, int return_value) {
            running_list.erase(pid);
            return return_value;
        }
        vector<int> getRunningList() const {
            vector<int> rt;
            for (auto& pair:running_list)rt.push_back(pair.first);
            return rt;
        }
    };
}
