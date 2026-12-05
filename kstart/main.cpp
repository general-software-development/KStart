#include <memory>
#include <unistd.h>
#include <string>
#include <vector>
#include "shared/types.hpp"
#include <cstdlib>

Arguments get_args(u64 argc, char* argv[]) {
    std::vector<std::shared_ptr<std::string>> args(argc);

    for (u64 i = 0; i < argc; i++) {
        std::shared_ptr<std::string> argument = std::shared_ptr<std::string>(new std::string(argv[i]));
        args[i] = argument;
    }

    return args;
}

int main(u64 argc, char* argv[]) {
    Arguments args = get_args(argc, argv);
}
