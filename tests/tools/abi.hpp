/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
Edition:
##  @date 11/12/2026 by @author Tsukini

File Name:
##  @file abi.hpp

File Description:
##  Helpers of the calling convention tests (tests/tools/abi.asm): call a
##  function with stack arguments and check what it keeps, log of the probes
\**************************************************************/

#ifndef ABI_H
    #define ABI_H

    //----------------------------------------------------------------//
    /* INCLUDE */

    /* std */
    #include <cstddef> // size_t
    #include <cstdint> // uint64_t, int64_t
    #include <string>  // std::string
    #include <vector>  // std::vector

//----------------------------------------------------------------//
/* TYPE */

/* a call made by tests_call (same layout as CALL_* in abi.asm) */
struct TestsCall {
    const void* fn = nullptr;         // function to call
    uint64_t args[3] = {};            // rdi, rsi, rdx
    const uint64_t* stack = nullptr;  // arguments pushed on the stack before the call (stack[0] at the lowest address)
    uint64_t nstack = 0;              // number of stack arguments
    int64_t ret = 0;                  // out: rax of the function
    uint64_t regsOk = 0;              // out: 1 if rbx, rbp, r12-r15 and rsp are kept
};

/* one call of a probe (same layout as ENTRY_* in abi.asm) */
struct TestsEntry {
    uint64_t id;       // probe number (tests_probe<id>)
    uint64_t regs[6];  // rdi, rsi, rdx, rcx, r8, r9
    uint64_t stack[3]; // first stack arguments
    uint64_t aligned;  // 1 if rsp + 8 was 16-aligned at the entry
};

//----------------------------------------------------------------//
/* PROTOTYPE */

extern "C" {
    /* abi.asm */
    void tests_call(TestsCall* call);
    void tests_probe0(void);
    void tests_probe1(void);
    void tests_probe2(void);
    void tests_probe3(void);
    extern TestsEntry tests_log[64];
    extern uint64_t tests_log_len;
    extern uint64_t tests_garble;
}

namespace tests::tools { // namespace start
/* fresh log, the probes overwrite garble stack arguments */
inline void resetLog(uint64_t garble = 0)
{
    tests_log_len = 0;
    tests_garble = garble;
}

/* ids of the logged probes, in call order ("123") */
inline std::string order(void)
{
    std::string ids;

    for (uint64_t i = 0; i < tests_log_len; ++i)
        ids += static_cast<char>('0' + tests_log[i].id);
    return ids;
}

/* every logged call had an aligned stack */
inline bool allAligned(void)
{
    for (uint64_t i = 0; i < tests_log_len; ++i)
        if (!tests_log[i].aligned)
            return false;
    return true;
}

/* calls fn(a, b, c) with the stack arguments, returns the filled call */
inline TestsCall call(const void* fn, uint64_t a = 0, uint64_t b = 0, uint64_t c = 0, const std::vector<uint64_t>& stack = {})
{
    TestsCall data;

    data.fn = fn;
    data.args[0] = a;
    data.args[1] = b;
    data.args[2] = c;
    data.stack = stack.data();
    data.nstack = stack.size();
    tests_call(&data);
    return data;
}

/* pointer as an argument of call */
inline uint64_t arg(const void* ptr)
{
    return reinterpret_cast<uint64_t>(ptr);
}
} // namespace end

#endif /* ABI_H */
