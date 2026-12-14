## BIPLAN development notes

I love research and development and I am fascinated in developing new approaches to complex problems. Since 2010 I have been working on [PJON (Padded Jittering Operative Network)](https://github.com/gioblu/PJON) which was recently [implemented in silicon](http://asic.ethz.ch/2025/Pjononcroc.html) by the ETH Zurich university thanks to the research of [Pius Sieber](https://github.com/piussieber/).

Since July 2017 I have been working on [BIPLAN](https://github.com/gioblu/BIPLAN) in my free time. It is a programming language implemented in less than 2000 lines of C that uses only static memory allocation and no other external dependency. Both [compiler](https://github.com/gioblu/BIPLAN/blob/master/src/BCC.c) and [interpreter](https://github.com/gioblu/BIPLAN/blob/master/src/BIPLAN.c) fit in 24KB of program memory and 4KB of RAM, so it can run on microcontrollers, vintage computers and real-time operating systems.

I tend to embark on decade-long quests and in this one I recently reached a point where the language is more or less usable and worthy to be released. If I knew how much time and effort was required to develop it, I would have never started, but at the same time it was one of the most rewarding experiments I have done and it all started with a very crappy homemade computer.

### Computers, compilers and interpreters at home

I started an open-ended research on the feasibility of building a usable computer using only Arduino boards and software I could more or less understand. Below you can see the crudity of the first prototype:

[![Arduino BASIC standalone computer](https://i.ytimg.com/vi/xRZ9abs5ywA/hq720.jpg?sqp=-oaymwEcCNAFEJQDSFXyq4qpAw4IARUAAIhCGAFwAcABBg==&rs=AOn4CLAE3BFts48el8vBVuhrPNcCN9LsUQ)](https://www.youtube.com/watch?v=xRZ9abs5ywA)

(click on the image to open the video)

This particular machine was built using:

1) Arduino Mega used as GPU
2) Arduino Nano used as keyboard controller
3) Arduino Duemilanove used as main CPU

On the Arduino Mega I was using a modified version of [arduino-tvout](https://github.com/Avamander/arduino-tvout) to generate a composite video signal and render text on an old CRT monitor. For the keyboard, I was using the [PS2Keyboard](https://github.com/PaulStoffregen/PS2Keyboard) library and transmitting via serial to the main CPU. The main CPU was running [TinyBasicPlus](https://github.com/BleuLlama/TinyBasicPlus) and communicating with the GPU using a custom made parallel protocol written by me called [ClockLess](https://github.com/gioblu/ClockLess). In the video it is possible to see the protocol in action in the oscilloscope. The result was a machine with features comparable to an IBM 5150 booted into BASIC.

Looking at it I asked myself: "How can BASIC, the first attempt to popularize programming, now 57 years old, still be the only viable option?"

So I started reading and testing the existing interpreted languages, skimming through the academic work and making some experiments. What I noticed was:

1. I needed something more readable and less esoteric than Forth and Lisp
2. Most interpreted languages used AST (Abstract Syntax Trees) and garbage collectors and those were the main source of bloat
3. Dynamic memory allocation was provoking bugs and vulnerabilities
4. Bytecode was often inscrutable or hidden and hardly accessible without additional tools
5. External dependencies were a source of vulnerabilities, unknowns and further complexity
6. Implementations were dozens of thousands of lines of code
7. No other language could fit in an Arduino Mega except for TinyBasicPlus, but after studying its implementation I discovered it was gotos all the way down and it was unfeasible to even touch it

I just needed a simple and modern programming language implemented in C, with very few dependencies and layers of abstraction but I couldn't find one. After some experiments I decided to design and implement that myself. Driven by those observations I came up with the following list of requirements:

1. Design a bytecode format that can be easily transmitted
2. Design a bytecode format that can be easily read by a human
3. Design a high-level language that is more readable and modern than BASIC
4. The interpreter and the compiler must fit on an Arduino Mega
5. The interpreter must be faster than python3
6. The compiler must be simple, no AST (Abstract Syntax Tree)
7. Use only static memory allocation
8. Do not use external dependencies, just C or C++ and its standard library
9. Write less than 2000 lines of code to implement the interpreter and the compiler
10. Implement a port for OSX, Windows and Linux, as well as the most popular Arduino boards

### Programming language development

Around the time I started developing BIPLAN, I was working with Ruby a lot which influenced some of the syntax design choices. I also loved  to work with C and C++ but wanted to free myself from the curly braces and the semicolons.

In free-form programming languages like C, semicolons are present to help the parser identify the end of a statement:
```c
uint8_t a = b + c;
-c;
```
This particular piece of valid C code has no sense, but, it is evident that removing the semicolon, whitespace and breaks it would become ambiguous. How to get rid of both this problem and the semicolons? After a lot of trial and error I discovered the answer:

1. Outlaw statements containing only relations, expressions, terms or factors
2. Enforce statements to start with an instruction or assignment
3. Outlaw unary postfix operator `a++`

Rule 3 is very important:
```
a = b + c++
c = -c
```
Again, it is evident that removing the semicolon, whitespace and breaks we would find ourselves facing ambiguity.

Regarding blocks I decided to follow the footsteps of Ruby and BASIC, and just get away with keywords signaling the end of a block:
```
if true
    print "Hello World!"
end
```

When I started working on variables, I needed a very simple way to identify the type of a variable (number or string), so I ended up using sigils like PHP:
```
@num = 1
:str = "Hello World"
print @num, :str
```
In BIPLAN `@` signals numeric variables and `:` signals strings, the sigils must always prepend variable names. With those the interpreter can operate efficiently without expensive type inference algorithms.

I also thought deeply about conditions and one late night while ready to fall asleep I saw how I wanted conditions to work in BIPLAN. Why not to consider a condition true if its value is 1 and false otherwise? Other programming languages consider a negative value true, but is that sane? Look what you can you do implementing this paradigm:
```
@value = -1
if 1 - @value
    print "@value is <= 0"
end
```
By the way, that's what the compiler does, `not` is simply compiled to `1-`. I know it is inefficient, and probably I should use the underlying `!` in C and assign a bytecode address to it, but, I like it too much to remove it for now.

### Bytecode, or is it?

My first prototypes were interpreting source directly and their performance was comical. For this reason I started thinking about compilation, and the path I took was instinctive; I just started doing without being affected by the established methodologies. In my opinion research on such abstract subjects occurs in solitude, inwards, and is most effective when we are not affected by the liturgy of specialization and dogma. So what I ended up doing, being naive and curious, was not effectively compiling in the strictest sense, but implementing [BCC](https://github.com/gioblu/BIPLAN/blob/master/src/BCC.c), something similar to what BASIC offered in the 80s: **tokenized source code**, an early form of source-code compression.

I needed a simple and hackable format, easily inspectable by a human. So I asked myself: "Why not just use ASCII?". It was immediately clear that using an ASCII bytecode format I could have inspected it very easily, being just a text file, and I would have solved the endianness problem without a single line of code.

Instead of compiling high-level statements to a series of low level instructions, I was just stripping away comments, whitespace, breaks, compressing variables to 2 character identifiers (type, address) and system functions down to a single character.

The result of this approach is extreme density at the cost of interpretation efficiency. BIPLAN's bytecode is a valid C string that can be transmitted directly without encoding or other complex shenanigans. For example:

```
while io read 12 == HIGH
    print "Pin 12 is HIGH"
next
```
Compiles down to: `wEX12Q1p"Pin 12 is HIGH";`. And that's how i came up with `bip` bytecode.

#### Numbers

How to represent literal numbers in source code? Why not with ASCII? If using a binary format, an integer takes 4 or 8 bytes to store 0 or 1. In ASCII, one digit numbers take only 1 byte, making bytecode small at the cost of parsing numbers at runtime.

#### Variables

I needed a very simple way to identify the type and scope of a variable without expensive type inference or dynamic allocation. I ended up using sigils; in BIPLAN, `@` signals a global numeric variable and `:` signals a string:
```
@num = 10
```
To handle variables, the interpreter needs the type and the address they aim at. The choice of using a single ASCII character for the address limits the maximum number of variables to 87 (127 minus control characters and reserved symbols), but it makes the interpreter fast:

```
}$10
```
It is nice to have a hard ceiling, moreover, not very high, users will use variables carefully and will likely avoid declaring them uselessly.

#### Pointers

While implementing this I noticed that variables were stored in a contiguous array buffer, so I asked myself "Why not to let users access and modify this buffer as an array?". The construct `@[]` made the language more powerful, making variables accessible by reference:

```
@test = 111
print @[index @test]  // Prints 111 or the value of the first variable defined
@[index @test] = 2
print @test // Prints 2
```

The reference of a variable can be obtained prepending its name with `index`:

```
@a_variable = 10 
@variable = 1    
@var = 22        
print index @var // Prints the index of @var
```

So then, why not to allocate a static memory bank? So I introduced `mem` which can read or write one byte of memory.

```
mem[0] = 1
print mem[0] // Prints 1
```

This adds to the language the power of pointers while avoiding dynamic memory allocation and pointer-arithmetic bugs. Considering the hard ceiling in the addresses, `mem` gives a way to address 2^32 or 2^64 bytes of memory.

#### Functions and loops

Implementing functions without dynamic stack frames was another interesting challenge:

```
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
To make the interpreter simpler, function definitions are never expected to be encountered by it, so they must be defined after `stop`, which signals the end of the program. The compiler maps function's parameters and locals to the same shared address space. To reduce the implementation complexity I used the sigil `$` to identify parameters and locals. When a function is called the interpreter stores the caller's parameters in a static call stack and restores them on return. This design supports recursion and reduces variable lookup to an array access. In essence, local variables are just unused parameters. This is what the program above looks like when compiled:

```
p~$40)xf$}j}k}l)}k1@$0,}j}j}k}k}l}l}j+}k;r}ld
```

Iteration variables are stored in a dedicated buffer, making the loop very fast. I introduced the sigil `#` that informs that the following address is an iteration variable.

### Macros

I also needed a way to let users define constants and new symbols. I obviously was inspired by C and implemented a simple preprocessor which runs before the compilation pass:

```
macro WAIT delay 100

while true
  print "Hello World!"
  WAIT
next
```

After the pre-processing phase the code above looks like this:

```
while true
  print "Hello World!"
  delay 100
next
```

### Includes

The `include` was necessary to organize code and permit a sort of [standard library](https://github.com/gioblu/BIPLAN/tree/master/src/utils/libraries) to be implemented and used efficiently. So I implemented the file inclusion. It is incredibly simple, the file included is simply appended at the end of the program which is included into, functions that are never called are removed by the compiler implementing effectively dead-code elimination.

### Interpreter

While the [compiler](https://github.com/gioblu/BIPLAN/blob/master/src/BCC.c) outputs tokenized source code, the [interpreter](https://github.com/gioblu/BIPLAN/blob/master/src/BIPLAN.c) has to execute bip bytecode efficiently. Since I wouldn't use a traditional virtual machine I built the interpreter as an optimized finite state machine stepping through bip bytecode character by character. Because variables, strings and functions are stored in static arrays and system functions are single ASCII characters, the dispatch overhead is minimal. Furthermore, there is no AST traversal, object allocation nor garbage collection pauses. The interpreter simply parses bip bytecode, executing instructions on the fly using pointer arithmetic. This approach is what allows BIPLAN to run on a microcontroller while maintaining the performance you can see in the following benchmarks. Its operation is also reproducible and deterministic.

Some parts of the interpreter are, in my opinion, quite elegant, look at how simple is the `if` implementation:
```
BP_FUN_T void bip_if_call() {
  if((BP_VAR_T)(bip_eval(1)) > 0) return;
  bip_skip_block();
  if(dcd_current == BP_ELSE) DCD_NEXT;
};
```
if the condition is true the function returns and the interpreter will later go further executing the contents of the block, otherwise it skips the block and the following `else` if present, also in this case, later the interpreter will go further executing contents of the else block. 

### Architecture 
While coding, in another sleepless night, I finally understood what I was doing. More than writing a language, I was engineering a computer:

```
BIP CR.1 COMPUTER ARCHITECTURE
 _______________________________________________________________
|             |                 |                               |
| BIP DECODER | BIPLAN COMPILER | BIP INTERPRETER               |
|_____________|___________ _____|_______ ___________ ___________|
|             |           |             |           |           |
| 87 FUNCTION | 2^32/2^64 | 87 VARIABLE | 87 STRING | 87 FILE   |
| REGISTERS   | MEMORY    | REGISTERS   | REGISTERS | REGISTERS |
|             | SPACE     |             |           |           |
|_____________|___________|_____________|___________|___________|
|        |         |       |       |           |         |      |
| SERIAL | IO      | ADC   | MONO  | TEXT MODE | FILE    | IPC  |
| PORT   | PORT    | DAC   | SOUND | GRAPHICS  | SYSTEM  | PIPE |
|________|_________|_______|_______|___________|_________|______|

```
Incredibly most of this machine can be emulated inside an Arduino Mega in 24KB of program memory and 4KB of RAM.

Obviously I dream of adding this to my collection of integrated circuits.

### Results
I could write hundreds of pages about this journey, but I do not wish to annoy the reader. For this reason I will just present the results of the [benchmarks](/examples/LINUX/benchmarks/) I developed to compare 21 different programs implemented in BIPLAN and Python:

| Language | Bytecode size | Compilation | Interpretation |
| -------- | ------------- | ----------- | -------------- |
| BIPLAN   | 1.01KB        | 347.65ms    | 1562.79ms      |
| Python   | 8.19KB        | 2125.11ms   | 1844.24ms      |

1. The BIP bytecode format is **8.13 times more compact** than python's `pyc`
2. `biplan` compiles **6.11 times faster** than `python3`
3. `biplan` interprets **1.18 times faster** than `python3`

What is incredible is how much smaller is bip, it is not far from an order of magnitude more compact than pyc.

When `biplan` is compiled using the target `fast` it is around 1.18 times faster than python and will compile to bip bytecode that is around 8.13 times more compact than pyc:

```
 ___________________________________________________________________
|                                       |             |             |
| Benchmark: Compilation time           |     bcc     |   python3   |
|_______________________________________|_____________|_____________|
|                                       |             |             |
|  1. Hello world!                      | 15.18ms     | 235.22ms    |
|  2. For loop incrementing global      | 14.74ms     | 94.99ms     |
|  3. For loop nested if                | 15.07ms     | 92.73ms     |
|  4. For prints index                  | 15.01ms     | 97.97ms     |
|  5. While loop incrementing global    | 14.69ms     | 90.34ms     |
|  6. While increment and break         | 17.70ms     | 96.47ms     |
|  7. Read elapsed time cyclically      | 14.64ms     | 93.01ms     |
|  8. Get size of string                | 14.72ms     | 95.04ms     |
|  9. Check if numeric                  | 19.56ms     | 92.12ms     |
| 10. Basic math operations             | 14.66ms     | 94.42ms     |
| 11. Bitwise operations                | 17.56ms     | 94.17ms     |
| 12. Bitshift operations               | 17.07ms     | 94.82ms     |
| 13. Function call within condition    | 15.50ms     | 93.66ms     |
| 14. Function calls another function   | 14.74ms     | 91.42ms     |
| 15. Function leap year                | 14.80ms     | 93.15ms     |
| 16. Write character of string         | 19.69ms     | 97.75ms     |
| 17. Read character of string          | 17.95ms     | 98.05ms     |
| 18. For computing prime numbers       | 23.96ms     | 99.22ms     |
| 19. Non-recursive fibonacci           | 18.46ms     | 95.13ms     |
| 20. Factorial 20                      | 17.57ms     | 94.88ms     |
| 21. Pipes                             | 14.37ms     | 90.56ms     |
|_______________________________________|_____________|_____________|
                                          347.65ms     2125.11ms

bcc compiles 6.11 times faster than python3.

 _________________________________________________________________
|                                      |             |            |
| Benchmark: Bytecode size             |  bip size   |  pyc size  |
|______________________________________|_____________|____________|
|                                      |             |            |
|  1. Hello world!                     | 28B         | 276B       |
|  2. For loop incrementing global     | 21B         | 328B       |
|  3. For loop nested if               | 26B         | 319B       |
|  4. For prints index                 | 18B         | 296B       |
|  5. While loop incrementing global   | 21B         | 294B       |
|  6. While increment and break        | 20B         | 274B       |
|  7. Read elapsed time cyclically     | 21B         | 364B       |
|  8. Get size of string               | 40B         | 299B       |
|  9. Check if numeric                 | 53B         | 339B       |
| 10. Basic math operations            | 60B         | 400B       |
| 11. Bitwise operations               | 53B         | 388B       |
| 12. Bitshift operations              | 30B         | 311B       |
| 13. Function call within condition   | 75B         | 466B       |
| 14. Function calls another function  | 92B         | 605B       |
| 15. Function leap year               | 72B         | 553B       |
| 16. Write character of string        | 68B         | 314B       |
| 17. Read character of string         | 71B         | 313B       |
| 18. For computing prime numbers      | 49B         | 508B       |
| 19. Non-recursive fibonacci          | 61B         | 554B       |
| 20. Factorial 20                     | 47B         | 488B       |
| 21. Pipes                            | 105B        | 697B       |
|______________________________________|_____________|____________|
| Total footprint                      | 1.01KB      | 8.19KB     |
|______________________________________|_____________|____________|

bip bytecode is 8.13 times more compact than pyc.
```

When `biplan` is compiled using the target `fast` it interprets bip bytecode 1.18 times faster than python:

```
 ___________________________________________________________________
|                                       |             |             |
| Benchmark: Interpretation speed       | biplan      | python3     |
|_______________________________________|_____________|_____________|
|                                       |             |             |
|  1. Hello world!                      | 20.82ms     | 72.28ms     |
|  2. For loop incrementing global      | 8.86ms      | 38.81ms     |
|  3. For loop nested if                | 15.26ms     | 41.47ms     |
|  4. For prints index                  | 17.00ms     | 79.45ms     |
|  5. While loop incrementing global    | 13.30ms     | 38.32ms     |
|  6. While increment and break         | 15.81ms     | 40.45ms     |
|  7. Read elapsed time cyclically      | 14.49ms     | 54.38ms     |
|  8. Get size of string                | 11.01ms     | 45.41ms     |
|  9. Check if numeric                  | 52.85ms     | 50.56ms     |
| 10. Basic math operations             | 41.65ms     | 76.33ms     |
| 11. Bitwise operations                | 31.42ms     | 68.73ms     |
| 12. Bitshift operations               | 17.10ms     | 45.00ms     |
| 13. Function call within condition    | 23.94ms     | 48.23ms     |
| 14. Function calls another function   | 32.91ms     | 53.85ms     |
| 15. Function leap year                | 66.16ms     | 65.52ms     |
| 16. Write character of string         | 21.65ms     | 54.55ms     |
| 17. Read character of string          | 212.98ms    | 146.17ms    |
| 18. For computing prime numbers       | 496.91ms    | 407.24ms    |
| 19. Non-recursive fibonacci           | 315.40ms    | 227.60ms    |
| 20. Factorial 20                      | 125.53ms    | 143.96ms    |
| 21. Pipes                             | 7.66ms      | 45.86ms     |
|_______________________________________|_____________|_____________|
                                          1562.79ms     1844.24ms

biplan is 1.18 times faster than python3.
```

> [!NOTE]
> Each test runs `biplan file.biplan` against `python3 -B file.py` measuring total startup, compilation, and execution time.

### Conclusion

I ask for a bit of leniency: this is the first release of BIPLAN, made in almost a decade of passionate development. I am fully aware the code is not yet production-ready and I bet many computer scientists may curse me until the end of time, but I really crave for the feedback of the community.

I am convinced BIPLAN isn't going to replace Python or Lua, but it proves that we don't need megabytes of RAM, garbage collectors, type inference and abstract syntax trees to build useful programming languages. I am releasing this "early" to see if there is still someone interested in shaving the yak and helping me bring BIPLAN and its standard library forward.

If you would like to know more check out the [README](https://github.com/gioblu/BIPLAN).

