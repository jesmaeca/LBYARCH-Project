# SAXPY: C and x86-64 Assembly Implementation
*Developed by: Jessica Mae Dela Cruz,  Shielo Heart Lunario*


## Implementation Overview


**SAXPY (Single-Precision A·X + Y)** is a vector operation defined as:

$$
Z[i] = A \cdot X[i] + Y[i]
$$

where $A$ is a scalar and $X$, $Y$, and $Z$ are single-precision floating-point vectors.

The project implements SAXPY using two approaches: C and x86-64 assembly.

- **`main.c`** - Initializes the input vectors, calls both kernels, benchmarks their execution times across 30 runs, and performs full-array sanity checks.
- **`saxpy_c.c`** - Contains the C implementation of SAXPY.
- **`saxpy_asm.asm`** - Contains the x86-64 assembly implementation using scalar SIMD registers and floating-point instructions.

The test cases use vector sizes of $2^{20}$, $2^{24}$, and $2^{28}$. The maximum vector size was reduced from $2^{30}$ to $2^{28}$ due to impractical execution times on the group's machines, following the specifications' recommendation.

---

## Comparative Analysis

### Average Execution Time

The average execution times across 30 runs are summarized below.

| Vector Size | C Implementation | x86-64 Implementation |
|:---:|---:|---:|
| $2^{20}$ | 1,266.67 µs | 600.00 µs |
| $2^{24}$ | 21,466.67 µs | 11,966.67 µs |
| $2^{28}$ | 424,366.67 µs | 191,233.33 µs |

### Performance Analysis

The x86-64 implementation consistently outperformed the C implementation across all vector sizes, running approximately **2x faster**. The greatest performance difference was observed at $2^{28}$, where assembly completed the computation approximately 54.9% faster than C. This demonstrates that the assembly implementation was able to execute the same computation more efficiently under the same testing conditions.

As the vector size increased, execution time also increased significantly for both implementations. This is expected since more elements require more arithmetic operations and memory accesses. Larger vectors also place greater demands on memory bandwidth and cache capacity, contributing to the increased execution time. Despite this increase in workload, assembly maintained its performance advantage across all test cases.

The performance difference can also be attributed to how each implementation handles operations at the machine level. The x86-64 implementation provides direct control over instruction selection and register usage, allowing intermediate values to be stored in CPU registers and reducing unnecessary memory accesses. Meanwhile, the C implementation, when compiled under Debug mode, introduces additional overhead due to limited compiler optimizations. Upon inspecting its generated assembly code, frequent memory loads and stores for intermediate values were observed, which may contribute to its slower execution.

The results showcase the advantage of low-level control in performing operations on large amounts of data. While C provides simpler, more readable, and maintainable code, assembly allows more direct manipulation of processor resources and efficient reduction of instructions. In this experiment, these advantages resulted in lower execution times for the x86-64 implementation across all tested vector sizes.

---

## Program Outputs

The following screenshots show the execution times and correctness checks for each vector size. Both implementations were verified against the C implementation, with the first ten elements of the resulting vector displayed.

### Output for $2^{20}$

![Output for 2^20](./LBYARCH-Project/media/output_20.png)

### Output for $2^{24}$

![Output for 2^24](./LBYARCH-Project/media/output_24.png)

### Output for $2^{28}$

![Output for 2^28](./LBYARCH-Project/media/output_28.png)

---

## Video Demonstration

![MP Demo](./LBYARCH-Project/media/MP_Demo_DelaCruz-Lunario.mp4)

---

## References

1. Harvie, L. (2024, June 24). *C vs Assembly: Performance and Readability in Embedded Systems*. RunTime. https://runtimerec.com/articles/c-vs-assembly/

2. Hanz. (2020, April 25). *[Visual Studio] — Differences between Debug and Release*. Medium. https://hanzli.medium.com/visual-studio-differences-between-debug-and-release-f9ebf3aa7a01