# x86-to-C-Interface-Project

This project runs and compares the performance of a dot product kernel written in both C and x86-64 assembly language. The program runs each kernel at least 20 times at three different vector sizes (i.e., 2<sup>20</sup>, 2<sup>24</sup>, 2<sup>28</sup>), and measures its average times. The results of the x86-64 kernel is then verified against the results from the C kernel to ensure both results match. This project implementation is for fulfillment of our LBYARCH course under Sir Hiroki Asaba.

## Results & Short Analysis
Based on the results, both kernels resulted in identical results at all three vector sizes, and both pass the verification check. Additionally, the average execution time for the asm kernel also consistently outperformed the average execution time for the C kernel at all three vector sizes (Debug Mode). This is because the C kernel computes for the sum and increments the loop index, storing and fetching them in memory for every iteration, while the asm kernel keeps them in registers (i.e., xmm0 and rax).

### Vector Size n = 2<sup>20</sup>

|            | Result        | Avg Time  |
| ---------- | ------------- | --------- |
| C Kernel   | 141933.375000 | 2.0215 ms |
| Asm Kernel | 141933.375000 | 0.6152 ms |

### Vector Size n = 2<sup>24</sup>

|            | Result         | Avg Time   |
| ---------- | -------------- | ---------- |
| C Kernel   | 8917412.110302 | 31.2499 ms |
| Asm Kernel | 8917412.110302 | 11.2638 ms |

### Vector Size n = 2<sup>28</sup>

|            | Result          | Avg Time    |
| ---------- | --------------- | ----------- |
| C Kernel   | 34101084.983970 | 840.3743 ms |
| Asm Kernel | 34101084.983970 | 304.0885 ms |


## Screenshot of Program Output w/ Correctness Check

![Program Output Screenshot](images/screenshot.png)

## Short Video Walkthrough

**Link to Video Walkthrough:** [ShortVideo](https://drive.google.com/file/d/1nlbjL9PIoqMJqGcNmtICpkb41wJkV3gx/view?usp=sharing)

## Group Member

- Jasper Chua
