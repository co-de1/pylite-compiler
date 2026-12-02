
#include <llvm/IR/BasicBlock.h>
#include <llvm/IR/Constants.h>
#include <llvm/IR/Function.h>
#include <llvm/IR/IRBuilder.h>
#include <llvm/IR/LLVMContext.h>
#include <llvm/IR/Module.h>
#include <llvm/Support/raw_ostream.h>

int main()
{
    llvm::LLVMContext context;

    llvm::Module module("PyLiteModule", context);

    llvm::IRBuilder<> builder(context);

    auto *returnType = builder.getInt32Ty();

    auto *functionType = llvm::FunctionType::get(
        returnType,
        false);

    auto *function = llvm::Function::Create(
        functionType,
        llvm::Function::ExternalLinkage,
        "main",
        module);

    auto *entry = llvm::BasicBlock::Create(
        context,
        "entry",
        function);

    builder.SetInsertPoint(entry);

    builder.CreateRet(
        llvm::ConstantInt::get(returnType, 0));

    module.print(llvm::outs(), nullptr);

    return 0;
}
