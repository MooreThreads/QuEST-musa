# QuEST-musa MIGRATION REPORT

This document summarizes the public MUSA adaptation for QuEST-musa.

## Scope

QuEST-musa inherits QuEST v4.2.0 from https://github.com/QuEST-Kit/QuEST at baseline commit `9d7618d7263e3bfba433b88cf1eac0647f08fa0a`. Moore Threads maintains the MUSA adaptation on `origin/musa-QuEST` at commit `ad0ad1ea83964403512a8e16257079bf52afc3c0`.

## MUSA Integration

- adds ENABLE_MUSA as a CMake GPU backend option alongside inherited CPU, CUDA, and HIP options
- adds MUSA toolkit discovery and MUSA-specific library naming in the CMake build
- adapts accelerator source paths so Moore Threads GPU builds can use the retained QuEST APIs

## Build Integration

```bash
cmake -S . -B build -DENABLE_MUSA=ON -DMUSA_TOOLKIT_ROOT=/usr/local/musa
cmake --build build
```

The commands above identify the source build entry points for MUSA-enabled builds. They are provided for users of this repository and are not a record of validation performed during publication.

## Source Completeness

The upstream source layout is retained, including non-MUSA platform code, examples, tests, documentation, and third-party notices. Retaining that material preserves source completeness and upstream attribution.
