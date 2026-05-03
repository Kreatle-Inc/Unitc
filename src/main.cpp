#include <filesystem>

#include "scope.h"

// #include <llvm/IR/LLVMContext.h>
// #include <llvm/IR/Module.h>
// #include <llvm/IR/IRBuilder.h>
// #include <llvm/IR/Function.h>
// #include <llvm/IR/Type.h>
// #include <llvm/Support/raw_ostream.h>
// #include <llvm/Support/FileSystem.h>

bool check_file_ext(const std::filesystem::path& filename) {
    if (filename.extension().string() == ".u") {
        return true;
    }
    return false;
}


int main() {
    std::cout << std::filesystem::current_path() << std::endl;

    for (const auto& entry : std::filesystem::recursive_directory_iterator(std::filesystem::current_path())) {
        if (check_file_ext(entry.path())) {
            std::cout << entry.path() << std::endl;
        }
    }

    return 0;
}

