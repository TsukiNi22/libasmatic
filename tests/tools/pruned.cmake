# Check the library without _start (lib<name>[_<mode>]-pruned.a): no symbol of the runtime, every function kept
# cmake -DNM=<nm> -DLIB=<library> -P pruned.cmake

execute_process(COMMAND ${NM} --defined-only ${LIB} OUTPUT_VARIABLE SYMBOLS RESULT_VARIABLE CODE)
if(NOT CODE EQUAL 0)
    message(FATAL_ERROR "${NM} failed on ${LIB} (${CODE})")
endif()

# Runtime of src/asmatic/start.asm: never in the pruned library
foreach(symbol _start exit exit0 exit1 exit2 exit3 _exit atexit stack_smashed __stack_chk_fail _argc _argv _environ _auxv)
    if(SYMBOLS MATCHES "(^|\n)[0-9a-f]+ [A-Za-z] ${symbol}(\n|$)")
        message(FATAL_ERROR "${LIB} defines ${symbol} (runtime of _start)")
    endif()
endforeach()

# Functions of the library: all kept
foreach(symbol strlen arraylen call_array call_rarray call_array_ call_rarray_ call_array2_ call_rarray2_ fatal panic terminate)
    if(NOT SYMBOLS MATCHES "(^|\n)[0-9a-f]+ T ${symbol}(\n|$)")
        message(FATAL_ERROR "${LIB} misses ${symbol}")
    endif()
endforeach()
message(STATUS "${LIB}: no runtime, every function")
