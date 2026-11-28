# LBYARCH Kernel Project: Scalar SIMD Dot Product (sdot)

A dot product kernel implemented in **C** and **x86-64 assembly (NASM)** using scalar SIMD registers and scalar SIMD floating-point instructions called from a C program.

---

## Table of Contents

1. [How to Set Up x86-64-to-C Projects in Microsoft Visual Studio](#1-how-to-set-up-x86-64-to-c-projects-in-microsoft-visual-studio)
2. [Project Specifications](#2-project-specifications)
3. [Deliverables](#3-deliverables)
   - [3.1 Comparative Execution Time and Analysis](#31-comparative-execution-time-and-short-analysis)
   - [3.2 Program Output with Correctness Check (C)](#32-program-output-with-correctness-check-c)
   - [3.3 Program Output with Correctness Check (x86-64)](#33-program-output-with-correctness-check-x86-64)
   - [3.4 Demo Videos](#34-demo-videos)
   - [3.5 Visual Studio Project Folder](#35-visual-studio-project-folder)

---

## 1. How to Set Up x86-64-to-C Projects in Microsoft Visual Studio

### Step 1. Prepare an asm and C file

1. Make the repo a Microsoft Visual Studio project. If the project is already created, open the [sln file](vs-lbyarch-kernel-sdot.sln) from the repo.
2. Have the `.asm` file and the `.c` file ready (e.g., `asm-sdot.asm` and `c-sdot.c` in the `src` folder).

---

### Step 2. How to use `.asm` files in Visual Studio
 
1. In **Solution Explorer**, right click the `.asm` file > **Properties** > **Configuration Properties** > **Custom Build Tool** > **General**.
2. Set the following:
   - **Excluded from Build:** `No`
   - **Item Type:** `Custom Build Tool`
3. Click **Apply**.
4. In the **Command Line** field, type (example):
```
C:\NASM\nasm.exe -f win64 "%(FullPath)" -o "$(IntDir)%(Filename).obj"
```
 
5. In the **Outputs** field, type (example):
```
$(IntDir)%(Filename).obj
```
 
6. Click **OK**.
> **Note:** Adjust the NASM path to wherever NASM is installed on your machine. Apply these settings for **both** Debug and Release configurations (or set the Configuration dropdown to *All Configurations*).

---

### Step 3. Additional dependencies

1. Right click the **project name** > **Properties** > **Linker** > **Input** > **Additional Dependencies** > click **Edit**.
2. Type:

   ```
   legacy_stdio_definitions.lib
   ```

3. Click **OK**.

---

## 2. Project Specifications

### Task

Write the kernel in **(1) C** and **(2) x86-64 assembly language**. The kernel performs a dot product between vector `A` and vector `B` and places the result in `sdot`.

- **Required:** use functional scalar SIMD registers
- **Required:** use functional scalar SIMD floating-point instructions

### Input

- Scalar variable `n` (integer) contains the length of the vector.
- Vectors `A` and `B` are both **single-precision float**.
- Scalar `sdot` is a single-precision float.

### Process

```
sdot = Σ (i = 1 to n) a_i*b_i = a_1*b_1 + a_2*b_2 + ... + a_n*b_n
```

### Output

Store the result in memory location `sdot`. Display the result for all versions of the kernel (i.e., C and x86-64).

### Notes

1. Write a C main program to call the kernels of the C version and the x86-64 assembly language version.
2. Time the kernel portion only.
3. For each kernel version, time the process for vector size `n = {2^20, 2^24, 2^30}`. If `2^30` is impossible, reduce it to the point your machine can support (i.e., `2^28` or `2^29`).
4. Run at least **20 times** for each version to get the average execution time.
5. For the data, each vector may be initialized with the same or different random values.
6. Check the correctness of the output. If the C version is the "sanity check answer key," the output of the x86-64 version has to be checked against the C version and output correspondingly (i.e., the x86-64 kernel output is correct, etc.).
7. Output in GitHub (make sure the instructor can access the repo):
   - a. GitHub README containing the following (debug and release mode; C and x86-64):
     - i. Comparative execution time and short analysis of the performance of the kernels
     - ii. Screenshot of the program output with the correctness check (C)
     - iii. Screenshot of the program output, including the correctness check (x86-64)
     - iv. Short videos (5-10 mins) showing the source code, compilation, and execution of the C and x86-64 programs
   - b. Visual Studio project folder containing **complete** files (source code: C, x86-64, and all other required files) for others to load and execute the program.

---

## 3. Deliverables

### 3.1 Comparative Execution Time and Short Analysis

#### Test machine specs

|                           |                                                     |
|---------------------------|-----------------------------------------------------|
| **Processor**             | `AMD Ryzen 7 4800H with Radeon Graphics (2.90 GHz)` |
| **RAM**                   | `16.0 GB (15.4 GB usable)`                          |
| **OS**                    | `Windows 11`                                        |
| **Visual Studio version** | `18.21.1`                                           |
| **NASM version**          | `2.16.01`                                           |

**Number of runs per version:** `30`

**Largest vector size supported:** `2^28`

#### Debug Mode

| Vector size (n) | C kernel avg. time (`sec`) | x86-64 kernel avg. time (`sec`) | Correct? (C vs x86-64) |
|-----------------|----------------------------|---------------------------------|------------------------|
| 2^20            | `0.0026`                   | `0.0007`                        | `Yes`                  |
| 2^24            | `0.0450`                   | `0.0132`                        | `Yes`                  |
| 2^28            | `0.7152`                   | `0.2016`                        | `Yes`                  |

#### Release Mode

| Vector size (n) | C kernel avg. time (`sec`) | x86-64 kernel avg. time (`sec`) | Correct? (C vs x86-64) |
|-----------------|----------------------------|---------------------------------|------------------------|
| 2^20            | `0.0010`                   | `0.0009`                        | `Yes`                  |
| 2^24            | `0.0128`                   | `0.0129`                        | `Yes`                  |
| 2^28            | `0.1980`                   | `0.1978`                        | `Yes`                  |

#### Short Analysis

During the Debug mode, the x86-64 kernel is ~3.4-3.7 times faster than the C kernel at every size (0.0007 vs 0.0026 s at `2^20`, 0.0132 vs 0.0450 s at `2^24`, 0.2016 vs 0.7152 s at `2^28`). Debug mode builds disable optimization, so the C loop keeps sum and i in stack memory. It is then reloaded and stored every iteration. That costs more time per element, unlike the assembly program, which keeps the accumulator in an XMM register.

During the Release mode, with optimization on, the gap between C and x86-64 disappears. They are almost tied (0.0010 vs 0.0009 s, 0.0128 vs 0.0129 s, 0.1980 vs 0.1978 s). The compiler produces essentially the same scalar movss/mulss/addss loop as the assembly code. The Release improved the C kernel by about 3.6 times, while the assembly stayed the same between modes. That is expected since the compiler doesn't touch it. The small differences in time are only run-to-run noise.

With the Vector size increasing, time goes linearly. Each 16x increase in size gives about a 16x increase in time (Release C: 0.0128 → 0.1980 s, a 15.5x increase; Debug assembly: 0.0132 → 0.2016 s, a 15.3x increase). This ties with the O(n) behavior of the program.

---

### 3.2 Program Output (Debug Mode)

> `Equal? = Yes` means x86-64 output matches C output

**2^20 Vector size:**

![C vs x86-64 20 vector Debug program output](screenshots/20-vector-debug-output.png)

**2^24 Vector size:**

![C vs x86-64 24 vector Debug program output](screenshots/24-vector-debug-output.png)

**2^28 Vector size:**

![C vs x86-64 28 vector Debug program output](screenshots/28-vector-debug-output.png)

---

### 3.3 Program Output (Release Mode)

> `Equal? = Yes` means x86-64 output matches C output

**2^20 Vector size:**

![C vs x86-64 20 vector Release program output](screenshots/20-vector-release-output.png)

**2^24 Vector size:**

![C vs x86-64 24 vector Release program output](screenshots/24-vector-release-output.png)

**2^28 Vector size:**

![C vs x86-64 28 vector Release program output](screenshots/28-vector-release-output.png)

---

### 3.4 Demo Videos

The demo videos show the source code, compilation, and execution of the C and x86-64 programs.

![![Demo video](screenshots/thumbnail.png)](https://youtu.be/)

> Click the thumbnail to watch the demo video (opens in YouTube).

---

### 3.5 Visual Studio Project Folder

The Visual Studio project folder containing all files is located here.

To run the program:

1. Open the `.sln` file in Visual Studio.
2. Make sure NASM is installed and the Custom Build Tool path in Step 2 matches your NASM location.
3. Select **Debug** or **Release** and the **x64** platform.
4. Build and run.

---

## Authors

| Name                         | Section |
|------------------------------|---------|
| Darryl Matthew Esguerra      | S30D    |
| Rozette Dominique Policarpio | S30D    |
