### Documentation
- [Bytecode](/documentation/bytecode.md)
- [Configuration](/documentation/configuration.md)
- **[Performance](/documentation/performance.md)**
- [Comments](/documentation/comments.md) [`//`](/documentation/comments.md)
- [Conditions](/documentation/conditions.md) [`if`](/documentation/conditions.md) [`else`](/documentation/conditions.md) [`end`](/documentation/conditions.md)
- [Constants](/documentation/constants.md) [`true`](/documentation/constants.md) [`false`](/documentation/constants.md) [`HIGH`](/documentation/constants.md) [`LOW`](/documentation/constants.md) [`INPUT`](/documentation/constants.md) [`OUTPUT`](/documentation/constants.md)
- [Cycles](/documentation/cycles.md) [`for`](/documentation/cycles.md#for) [`while`](/documentation/cycles.md#while) [`next`](/documentation/cycles.md#next) [`break`](/documentation/cycles.md#break) [`continue`](/documentation/cycles.md#continue)
- [Functions](/documentation/functions.md) [`function`](/documentation/functions.md) [`locals`](/documentation/functions.md) [`return`](/documentation/functions.md)  [`done`](/documentation/functions.md)
- [Macros](/documentation/macros.md) [`macro`](/documentation/macros.md#pre-processor-macros)
- [Numeric variables](/documentation/numeric-variables.md) [`@`](/documentation/numeric-variables.md) [`@[]`](/documentation/numeric-variables.md)
- [Operators](/documentation/operators.md) [`+`](/documentation/operators.md) [`-`](/documentation/operators.md) [`*`](/documentation/operators.md) [`/`](/documentation/operators.md) [`%`](/documentation/operators.md) [`==`](/documentation/operators.md) [`!=`](/documentation/operators.md) [`>`](/documentation/operators.md) [`>=`](/documentation/operators.md) [`<`](/documentation/operators.md) [`<=`](/documentation/operators.md) [`&&`](/documentation/operators.md) [`||`](/documentation/operators.md) [`&`](/documentation/operators.md) [`|`](/documentation/operators.md) [`^`](/documentation/operators.md) [`>>`](/documentation/operators.md) [`<<`](/documentation/operators.md) [`++`](/documentation/operators.md) [`--`](/documentation/operators.md) [`~`](/documentation/operators.md) [`not`](/documentation/operators.md)
- [Strings](/documentation/strings.md) [`:`](/documentation/strings.md) [`:[]`](/documentation/strings.md)
- [System functions](/documentation/system-functions.md) [`adc read`](/documentation/system-functions.md#adc-read) [`args`](/documentation/system-functions.md#args) [`char`](/documentation/system-functions.md#print) [`cursor`](/documentation/system-functions.md#print) [`delay`](/documentation/system-functions.md#delay) [`file close`](/documentation/system-functions.md#file-close) [`file open`](/documentation/system-functions.md#file-open) [`file read`](/documentation/system-functions.md#file-read) [`file write`](/documentation/system-functions.md#file-write) [`pipe close`](/documentation/system-functions.md#pipe-close) [`pipe open`](/documentation/system-functions.md#pipe-open) [`pipe read`](/documentation/system-functions.md#pipe-read) [`pipe write`](/documentation/system-functions.md#pipe-write) [`include`](/documentation/system-functions.md#include) [`index`](/documentation/system-functions.md#index) [`input`](/documentation/system-functions.md#input) [`io open`](/documentation/system-functions.md#io-open) [`io read`](/documentation/system-functions.md#io-read) [`io write`](/documentation/system-functions.md#digitalWrite) [`mem`](/documentation/system-functions.md#mem)  [`millis`](/documentation/system-functions.md#millis) [`number`](/documentation/system-functions.md#number) [`numeric`](/documentation/system-functions.md#numeric) [`print`](/documentation/system-functions.md#print) [`random`](/documentation/system-functions.md#random) [`restart`](/documentation/system-functions.md#restart) [`serial open`](/documentation/system-functions.md#serial-open) [`serial read`](/documentation/system-functions.md#serial-read) [`serial write`](/documentation/system-functions.md#serial-write) [`size`](/documentation/system-functions.md#size)  [`stop`](/documentation/system-functions.md#stop) [`string`](/documentation/system-functions.md#string)
- [Unary operators](/documentation/unary-operators.md) [`++`](/documentation/unary-operators.md) [`--`](/documentation/unary-operators.md)

## Performance

The table below contains the results of the [benchmarks](/examples/LINUX/benchmarks/) developed to compare 20 different programs implemented in BIPLAN and Python:

| Language | Bytecode size | Compilation | Interpretation |
| -------- | ------------- | ----------- | -------------- |
| BIPLAN   | 1.12KB        | 347.65ms    | 1562.79ms      |
| Python   | 8.17KB        | 2125.11ms   | 1844.24ms      |

1. The BIP bytecode format is **8.13 times more compact** than python's `pyc`
2. `biplan` compiles **6.11 times faster** than `python3`
3. `biplan` interprets **1.18 times faster** than `python3`

BIPLAN is more efficient than Python and many other interpreted languages. It is particularry well suited for applications that require very fast startup time, efficiency, minimal resource footprint and small binary sizes.

When `biplan` is compiled using the target `fast` it is around 1.18 times faster than python and will compile to bip bytecode that is around 8.13 times more compact than pyc. To determine the performance of `biplan` I have implemented [benchmarks](/examples/LINUX/benchmarks/) that compare the compilation time and footprint of 20 different programs implemented in BIPLAN and Python, this is the output on my machine:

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

When `biplan` is compiled using the target `fast` it interprets bip bytecode 1.3 times faster than python. To determine the performance of BIPLAN I have implemented [benchmarks](/examples/LINUX/benchmarks/) that compare the execution time of 20 different programs implemented in BIPLAN and Python, this is the output on my machine:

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
