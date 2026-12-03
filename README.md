
## BIPLAN CR.1
BIPLAN CR.1 (Bytecoded Interpreted Programming Language) is an experimental interpreted language designed for microcontrollers and real-time operating systems. Both the interpreter and the compiler fit in less than 24KB of program memory and are implemented in less than 2,000 lines of code. BIPLAN is simple, portable, modern, efficient, yet small enough to run on microcontrollers and vintage computers.

| Language | Requirements |
| -------------------- | -------------------- |
| TinyBasicPlus        | 11KB ROM,  1KB RAM  |
| BIPLAN               | 24KB ROM,  4KB RAM  |
| Wasm3                | 64kB ROM, 10KB RAM  |
| Wren                 | 160KB ROM, 16KB RAM  |
| Lua 5.2              | 175KB ROM, 64kB RAM  |
| MicroPython          | 256KB ROM, 16KB RAM  |

BIPLAN implements a compact virtual architecture (BIP CR.1) that uses ASCII bytecode. It includes a serial interface, input-output ports, analog-to-digital and digital-to-analog converters, mono sound, text mode graphics, file handling and inter-process communication pipes.

The version name CR.1 was chosen to honour the Italian [Fiat CR.1](https://en.wikipedia.org/wiki/Fiat_CR.1) biplane fighter aircraft designed by Celestino Rosatelli, from whom it gained the 'CR' designation. The CR.1 was a [sesquiplane](https://en.wikipedia.org/wiki/Biplane#Sesquiplane) of wood-and-fabric construction.

### Why?
In 2017 I built a couple of standalone [programmable computers](https://www.youtube.com/watch?v=xRZ9abs5ywA) with a screen and a keyboard using Arduino boards and I wanted to run software I could understand. After some time spent looking for solutions I was forced to use [TinyBasicPlus](https://github.com/BleuLlama/TinyBasicPlus/blob/master/TinyBasicPlus/TinyBasicPlus.ino) because it was the only interpreted language that could fit into such tight memory constraints. The result was a machine with features comparable to an IBM 5150 booted into BASIC. 

Looking at it I asked myself: "How can BASIC, the first attempt to popularize programming, now 57 years old, still be the only viable option?" I just needed a simple and modern programming language implemented in C, with very few dependencies and layers of abstraction. After some experiments I decided to design and implement that myself.

### How?

The development of BIPLAN started in 2017. I wrote both the compiler and the interpreter from scratch avoiding external libraries, frameworks and the influence of compiler and interpreter design studies, learning by doing and evaluating results. In 9 years of experiments I wrote `BCC`, a pre-processor and a multi-pass compiler capable of syntax and lexical analysis (701 lines of code), and `BIPLAN`, a register-based virtual machine implemented with a recursive descent parser (874 lines of code).

### Code example

Fibonacci sequence computation in 149 bytes of BIPLAN code:
```c
print fibonacci(40)
stop
function fibonacci($a, locals: $b, $c)
  $b = 1
  for #r = 0 to $a
    $a = $b
    $b = $c
    $c = $a + $b
  next
  return $c
done
```
With the command [`biplan fib.biplan`](examples/LINUX/biplan-interpreter/README.md) the program is compiled in 45 bytes of BIP bytecode:
```
p~$40)xf$}j}k}l)}k1@$0,}j}j}k}k}l}l}j+}k;r}ld
```
And then interpreted:
```
102334155
```
On my linux computer [`biplan`](examples/LINUX/biplan-interpreter/) interprets the program in around 34 microseconds.

### Performance

The table below contains the results of the [benchmarks](/examples/LINUX/benchmarks/) developed to compare 20 different programs implemented in BIPLAN and Python:

| Language | Bytecode size | Compilation | Interpretation |
| -------- | ------------- | ----------- | -------------- |
| BIPLAN   | 1.00KB        | 231.82ms    | 1479.64ms      |
| Python   | 8.19KB        | 2077.46ms   | 1794.15ms      |

BIPLAN is more efficient than Python and it is well suited for applications that require speed, minimal bytecode size and low power consumption.

### Documentation
- [Bytecode](/documentation/bytecode.md)
- [Configuration](/documentation/configuration.md)
- [Performance](/documentation/performance.md)
- [Comments](/documentation/comments.md) [`//`](/documentation/comments.md)
- [Conditions](/documentation/conditions.md) [`if`](/documentation/conditions.md) [`else`](/documentation/conditions.md) [`end`](/documentation/conditions.md)
- [Constants](/documentation/constants.md) [`true`](/documentation/constants.md) [`false`](/documentation/constants.md) [`HIGH`](/documentation/constants.md) [`LOW`](/documentation/constants.md) [`INPUT`](/documentation/constants.md) [`OUTPUT`](/documentation/constants.md)
- [Cycles](/documentation/cycles.md) [`for`](/documentation/cycles.md#for) [`while`](/documentation/cycles.md#while) [`next`](/documentation/cycles.md#next) [`break`](/documentation/cycles.md#break) [`continue`](/documentation/cycles.md#continue)
- [Functions](/documentation/functions.md) [`function`](/documentation/functions.md) [`locals`](/documentation/functions.md) [`return`](/documentation/functions.md)
- [Macros](/documentation/macros.md) [`macro`](/documentation/macros.md#pre-processor-macros)
- [Numeric variables](/documentation/numeric-variables.md) [`$`](/documentation/numeric-variables.md) [`$[]`](/documentation/numeric-variables.md)
- [Operators](/documentation/operators.md) [`+`](/documentation/operators.md) [`-`](/documentation/operators.md) [`*`](/documentation/operators.md) [`/`](/documentation/operators.md) [`%`](/documentation/operators.md) [`==`](/documentation/operators.md) [`!=`](/documentation/operators.md) [`>`](/documentation/operators.md) [`>=`](/documentation/operators.md) [`<`](/documentation/operators.md) [`<=`](/documentation/operators.md) [`&&`](/documentation/operators.md) [`||`](/documentation/operators.md) [`&`](/documentation/operators.md) [`|`](/documentation/operators.md) [`^`](/documentation/operators.md) [`>>`](/documentation/operators.md) [`<<`](/documentation/operators.md) [`++`](/documentation/operators.md) [`--`](/documentation/operators.md) [`~`](/documentation/operators.md) [`not`](/documentation/operators.md)
- [Strings](/documentation/strings.md) [`:`](/documentation/strings.md) [`:[]`](/documentation/strings.md)
- [System functions](/documentation/system-functions.md) [`adc read`](/documentation/system-functions.md#adc-read) [`args`](/documentation/system-functions.md#args) [`char`](/documentation/system-functions.md#print) [`cursor`](/documentation/system-functions.md#cursor) [`delay`](/documentation/system-functions.md#delay) [`file close`](/documentation/system-functions.md#file-close) [`file open`](/documentation/system-functions.md#file-open) [`file read`](/documentation/system-functions.md#file-read) [`file write`](/documentation/system-functions.md#file-write) [`include`](/documentation/system-functions.md#include) [`index`](/documentation/system-functions.md#index) [`input`](/documentation/system-functions.md#input) [`io open`](/documentation/system-functions.md#io-open) [`io read`](/documentation/system-functions.md#io-read) [`io write`](/documentation/system-functions.md#digitalWrite) [`mem`](/documentation/system-functions.md#mem) [`millis`](/documentation/system-functions.md#millis) [`number`](/documentation/system-functions.md#number) [`numeric`](/documentation/system-functions.md#numeric) [`pipe open`](/documentation/system-functions.md#pipe-open) [`pipe read`](/documentation/system-functions.md#pipe-read) [`pipe write`](/documentation/system-functions.md#pipe-write) [`print`](/documentation/system-functions.md#print) [`random`](/documentation/system-functions.md#random) [`restart`](/documentation/system-functions.md#restart) [`serial open`](/documentation/system-functions.md#serial-open) [`serial read`](/documentation/system-functions.md#serial-read) [`serial write`](/documentation/system-functions.md#serial-write) [`size`](/documentation/system-functions.md#size) [`stop`](/documentation/system-functions.md#stop) [`string`](/documentation/system-functions.md#string)
- [Unary operators](/documentation/unary-operators.md) [`++`](/documentation/unary-operators.md) [`--`](/documentation/unary-operators.md)

### Building BIPLAN
To build BIPLAN you only need `g++`, the standard library requires also `curl` and `jq`:
```
sudo apt-get update && sudo apt-get install -y g++ jq curl
```

Once done see:

- [How to build it on Linux](/examples/LINUX/biplan-interpreter/)
- [How to build it on OSX](https://github.com/gioblu/BIPLAN/tree/master/examples/OSX/biplan-interpreter)
- [How to build it on Arduino](https://github.com/gioblu/BIPLAN/tree/master/examples/ARDUINO)
- [Linux examples](/examples/LINUX/)
- [OSX examples](/examples/OSX/)
- [Arduino examples](/examples/ARDUINO/)
- [BIPLAN syntax highlighting for Visual Studio Code](https://github.com/gioblu/BIPLAN-vscode)
- [BIPLAN syntax highlighting for nano](src/utils/nano/README.md)

### Quickstart
The following commands clone this repository, compile `biplan`, and execute the `fib.biplan` example to verify everything is working as expected:

```bash
git clone https://github.com/gioblu/BIPLAN.git
cd BIPLAN/examples/LINUX
make fast
sudo make install
biplan ../fibonacci/fib.biplan # Prints 102334155
```

### Contribute
Feel free to send a pull request sharing something you have made that could help, if you want to support this project you can also try to solve an issue. AI-generated slop will not be reviewed: contributions to this project are evaluated only if well detailed, thoroughly designed, minimalistic and efficient. Thanks to support, expertise, kindness and talent of the following contributors, BIPLAN has been strongly tested, enhanced and verified:

[Fred Larsen](https://github.com/fredilarsen), [Kevin Mathis](https://github.com/KMathisGit)

### License
BIPLAN CR.1 is licensed under the [GNU Affero General Public License v3 (AGPLv3)](LICENSE), and commercial or closed-source licenses are available on request. AGPLv3 permits commercial use if you comply with its copyleft terms.

### Safety warning
When testing BIPLAN, take extreme care to avoid any danger. The implementation is experimental and may not behave as expected; use it at your own risk.
