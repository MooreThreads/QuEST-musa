# QuEST-musa

QuEST-musa is maintained by Moore Threads as a MUSA adaptation of QuEST, a high-performance quantum circuit simulator for distributed, multithreaded, and accelerator-backed state-vector simulation.

## Source Lineage

- Upstream repository: https://github.com/QuEST-Kit/QuEST
- Inherited source version: v4.2.0
- Upstream baseline commit: `9d7618d7263e3bfba433b88cf1eac0647f08fa0a`
- MUSA migration ref: `origin/musa-QuEST`
- MUSA migration commit: `ad0ad1ea83964403512a8e16257079bf52afc3c0`

## MUSA Adaptation

- adds ENABLE_MUSA as a CMake GPU backend option alongside inherited CPU, CUDA, and HIP options
- adds MUSA toolkit discovery and MUSA-specific library naming in the CMake build
- adapts accelerator source paths so Moore Threads GPU builds can use the retained QuEST APIs

The repository preserves the inherited upstream source structure unless a file is part of the MUSA adaptation. CUDA, CPU, Python, examples, tests, documentation, and third-party source material are retained so the published tree remains a complete source distribution.

## Dependencies

- CMake
- C and C++ compilers
- MUSA SDK with mcc and runtime libraries

Install project-specific dependencies according to the inherited build files and use a MUSA SDK environment when building MUSA targets.

## Build

```bash
cmake -S . -B build -DENABLE_MUSA=ON -DMUSA_TOOLKIT_ROOT=/usr/local/musa
cmake --build build
```

These commands describe the static source build entry points. This publication workflow did not run a build or runtime test.

## Basic Usage

- include the QuEST headers and link the generated QuEST library
- enable ENABLE_MUSA when configuring a Moore Threads GPU build

## Repository Layout

- quest: public QuEST library source
- examples: inherited example programs
- cmake: MUSA-aware build integration

## Contributing

Contributions should keep MUSA-specific changes clearly scoped, preserve upstream attribution, and avoid removing inherited platform support unless a change is explicitly agreed for this fork.

## Attribution and License

This project is derived from QuEST at the source version and baseline listed above. Upstream copyright and notice material is retained in the source tree. See [LICENSE](LICENSE) for the Moore Threads license declaration for this MUSA adaptation and the inherited source license terms.
