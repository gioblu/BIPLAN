## `biplan`
The `biplan.cpp` file is a complete and ready to use BIPLAN compiler and interpreter.

### How to build it
To build BIPLAN you only need a C++ compiler, which is provided by Xcode Command Line Tools. The benchmarks also use `curl` and `jq`:

```bash
xcode-select --install
brew install jq curl
```

Once done:
1. Open the console in the `BIPLAN/examples/OSX/biplan-interpreter` directory.
2. You can choose to build the compact interpreter using `make compact` which is optimized for size, or build the executable optimized for performance using `make fast`, the resulting binary will be larger in size but around twice as fast if compared to the `compact` target.
3. Type `sudo make install`

### How to use it
The `biplan` executable is copied in `/usr/local/bin` to be reachable everywhere within your system. You can use it to interpret BIPLAN source code or BIP machine language:

Open the console in the `BIPLAN/examples/OSX/fibonacci` directory and type `biplan fib.biplan`, you should see the following output `102334155`.

`biplan -d fib.biplan` prints debug information:
```
BIPLAN interpreter - Giovanni Blu Mitolo 2026
Source: fib.bip
Source length: 57B

Interpreter output:

102334155

Execution duration: 648949 microseconds
```

For additional details, see the output printed by `biplan -h`.

### How to get rid of it
To remove the executable from the `/usr/local/bin` directory type `sudo make clean`.
