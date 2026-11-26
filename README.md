# LBYARCH-Project
<hr>

## Implementation Overview
**SAXPY** (*Single-Precision $A \cdot X + Y$*) is defined as:

$$Z[i] = A \cdot X[i] + Y[i]$$

`main.c` is the main driver of the program. It initializes the input vectors, benchmarks the C and x86-64 SAXPY implementations across 30 runs, and runs full-array sanity checks to verify result correctness.

`saxpy_c.c` contains the C implementation of the SAXPY operation, while
`saxpy_asm.asm` contains the x86-64 assembly implementation of the same operation.

As 2<sup>30</sup> would not finish running on the project members' machines, the test cases were adjusted to 2<sup>28</sup> as recommended by the specifications.

## Comparative Analysis
**Average Execution Time**
| Vector Size | C Implementation | x86-64 Implementation |
|-------------|------------------|-----------------------|
| 2<sup>20</sup> | 1266.666667 µs | 600.000000 µs      |
| 2<sup>24</sup> | 21466.666667 µs | 11966.666667 µs      |
| 2<sup>28</sup> | 424366.666667 µs | 191233.333333 µs      |

Comparing the average execution times of the C and x86-64 implementations, we can observe that 
x86-64 outperforms C across all vector sizes. In particular, it runs approximately 2 times as fast across
all tests.

This could be attributed to the fact that the x86-64 implementation is optimized for performance,
utilizing low-level assembly instructions that can take advantage of specific CPU features and optimizations.
In contrast, the C implementation may introduce overhead due to higher-level abstractions and function calls.

<!-- add more explanation here -->

## Program Outputs

**Output for 2^20**
![Output for 2^20](./LBYARCH-Project/screenshots/output_20.png)

**Output for 2^24**
![Output for 2^24](./LBYARCH-Project/screenshots/output_24.png)

**Output for 2^28**
![Output for 2^28](./LBYARCH-Project/screenshots/output_28.png)

## Video Demonstration
<!-- video link here -->