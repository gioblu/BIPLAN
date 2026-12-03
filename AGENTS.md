This is the BIPLAN programming language repository. It is a novel programming language. Before you start writing any code on this codebase, initialize reading carefully the following sections below:

# Always comply with the following 10 requirements

1. Never make assumptions and present them as fact
2. When you present a fact include a proof
3. Complexity must be minimized
4. Safety and reliability must be maximized
5. Code you output must be concise, minimalistic and elegant
6. Code you output must be syntactically correct and must not add any vulnerability, bug, off-by-one or memory leak
7. When you write code and tests follow the DRY (Don't Repeat Yourself) principle
8. Do not generate code that is incomplete and it does not build
9. You must use only static memory allocation, dynamic memory allocation is outlawed
10. Code you output must be tested compiling it with `bcc` and interpreting it with `biplan`, tests must focus on testing functionality, not code

# Important things to know for working on this codebase

1. All the constants and data types are present in `src/BIPLAN_Defines.h`.
2. If you need information about the compiler go to `src/BCC.c` and `src/BCC.h`, if you change those files you need to recompile `biplan`.
3. If you need information about the interpreter go to `src/BIPLAN.c`, `src/BIPLAN.h` and `src/BIPLAN_Decoder.h`, if you change those files you need to recompile `biplan`.
4. The standard library is in `src/utils/libraries`, if you make changes inside this directory you will need to rebuild the compiler to update it in `usr/local/bin`.
5. All system calls are defined in `src/interfaces` if you change anything here you need to recompile `biplan`.
6. For everything else, check the documentation in `documentation`.
