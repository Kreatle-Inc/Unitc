#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/Type.h>
#include <llvm/Support/raw_ostream.h>
#include <llvm/Support/FileSystem.h>

int main() {
    llvm::LLVMContext context;
    llvm::Module module("example", context);
    llvm::IRBuilder<> builder(context);

    // Create main() : i32
    llvm::FunctionType* main_type = llvm::FunctionType::get(
        llvm::Type::getInt32Ty(context), false
    );
    llvm::Function* main_fn = llvm::Function::Create(
        main_type,
        llvm::Function::ExternalLinkage,
        "main",
        module
    );

    // Entry block
    llvm::BasicBlock* entry = llvm::BasicBlock::Create(context, "entry", main_fn);
    builder.SetInsertPoint(entry);

    // return 42
    builder.CreateRet(llvm::ConstantInt::get(
        llvm::Type::getInt32Ty(context), 42
    ));

    // Dump the IR to a .ll file
    std::error_code ec;
    llvm::raw_fd_ostream out("output.ll", ec, llvm::sys::fs::OF_None);
    module.print(out, nullptr);

    return 0;
}