# Quantum Algorithm Experiments

> **Academic research prototype · C++ · Quantum algorithms**

A small collection of C++ experiments implementing selected quantum algorithms with **Quantum++ (QPP)**. The repository contains standalone programs for Grover search, a Grover-based SAT-solving experiment, and Shor's integer-factorization algorithm.

The code was developed in an academic research context during a Master's degree in Computer Science at **Université de Bretagne Occidentale (UBO), France**. It is preserved as a historical implementation snapshot, not presented as a maintained quantum-computing library.

## What is implemented?

| Program | Focus |
|---|---|
| [`grover.cpp`](grover.cpp) | Grover search over a small, unstructured search space; constructs a uniform superposition, applies an oracle/diffusion step and measures the resulting state. |
| [`sat.cpp`](sat.cpp) | Encodes a small Boolean satisfiability instance as a search problem and uses a Grover-style amplitude-amplification procedure. The oracle is hard-coded for the example formula. |
| [`shor.cpp`](shor.cpp) | Experimental implementation of the classical/quantum workflow for factoring a small integer, including modular exponentiation, Fourier-transform-based period finding and classical post-processing. |



## Concepts explored

- Qubit registers and computational basis states
- Hadamard transforms and uniform superposition
- Oracle-based phase marking
- Grover diffusion / amplitude amplification
- SAT as a search problem
- Modular exponentiation and period finding for Shor's algorithm
- Quantum Fourier transform and classical factor extraction

## Dependencies

- A C++ compiler with support for the language features used by the source
- [Quantum++ (QPP)](https://github.com/softwareQinc/qpp) and its `qpp.h` header
- The dependency versions used for the original experiments are not recorded


## Build and run

The supplied archive contains only three `.cpp` files: it does not include a build system, vendored dependency, or tested compiler configuration. A generic compilation command may work if Quantum++ is installed and its include path is configured, for example:

```bash
g++ -std=c++11 -O2 -I/path/to/qpp/include grover.cpp -o grover
./grover

g++ -std=c++11 -O2 -I/path/to/qpp/include sat.cpp -o sat
./sat

g++ -std=c++11 -O2 -I/path/to/qpp/include shor.cpp -o shor
./shor
```

## Historical context

- **Institution:** Université de Bretagne Occidentale (UBO)
- **Programme:** Master's degree in Computer Science
- **Context:** Research internship/project
- **Development period:** June 2020 
- **Status:** Archived research prototype; build and behaviour not revalidated

