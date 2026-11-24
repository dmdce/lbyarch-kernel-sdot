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

**Test machine specs:** `<CPU model / RAM / OS / Visual Studio version / NASM version>`

**Number of runs per version:** `<at least 20>`

**Largest vector size supported:** `<2^30 / 2^29 / 2^28>`

#### Debug Mode

| Vector size (n) | C kernel avg. time (`<unit>`) | x86-64 kernel avg. time (`<unit>`) | Correct? (C vs x86-64) |
|-----------------|-------------------------------|------------------------------------|------------------------|
| 2^20            | `<placeholder>`               | `<placeholder>`                    | `<Yes/No>`             |
| 2^24            | `<placeholder>`               | `<placeholder>`                    | `<Yes/No>`             |
| 2^30 (or 2^29 / 2^28) | `<placeholder>`         | `<placeholder>`                    | `<Yes/No>`             |

#### Release Mode

| Vector size (n) | C kernel avg. time (`<unit>`) | x86-64 kernel avg. time (`<unit>`) | Correct? (C vs x86-64) |
|-----------------|-------------------------------|------------------------------------|------------------------|
| 2^20            | `<placeholder>`               | `<placeholder>`                    | `<Yes/No>`             |
| 2^24            | `<placeholder>`               | `<placeholder>`                    | `<Yes/No>`             |
| 2^30 (or 2^29 / 2^28) | `<placeholder>`         | `<placeholder>`                    | `<Yes/No>`             |

#### Short Analysis

`<Placeholder: Discuss the performance of the C vs x86-64 kernels in Debug and Release modes. Possible points: speedup/slowdown of x86-64 relative to C, effect of compiler optimization in Release mode, how execution time scales with n, memory-bandwidth effects at large n, and any anomalies observed.>`

---

### 3.2 Program Output with Correctness Check (C)

`<Placeholder: Insert screenshot of the C program output with the correctness check>`

<!-- ![C program output](screenshots/c-output.png) -->

---

### 3.3 Program Output with Correctness Check (x86-64)

`<Placeholder: Insert screenshot of the x86-64 program output, including the correctness check against the C version>`

<!-- ![x86-64 program output](screenshots/x86-64-output.png) -->

---

### 3.4 Demo Videos

Short videos (5-10 mins) showing the source code, compilation, and execution of the C and x86-64 programs.

| Version | Link |
|---------|------|
| C program | `<placeholder: video link>` |
| x86-64 program | `<placeholder: video link>` |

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

* Darryl Matthew Esguerra | S30D
* Rozette Dominique Policarpio | S30D
