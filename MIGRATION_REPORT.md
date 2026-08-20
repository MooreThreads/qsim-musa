# qsim-musa MIGRATION REPORT

This document summarizes the public MUSA adaptation for qsim-musa.

## Scope

qsim-musa inherits qsim v0.23.0.dev0 from https://github.com/quantumlib/qsim at baseline commit `376938d931380ab0d54d893fdaa4aacadd3c02f3`. Moore Threads maintains the MUSA adaptation on `origin/musa-qsim` at commit `02c95f56a77aa818fa84ffb16ee7f3e2b33b8d34`.

## MUSA Integration

- adds a CUDA-to-MUSA compatibility layer for simulator GPU code
- adds a MUSA pybind interface under pybind_interface/musa
- keeps CPU, CUDA, HIP, and qsimcirq source structure available

## Build Integration

```bash
python -m pip install -r requirements.txt
python -m pip install .
cmake -S . -B build
cmake --build build
```

The commands above identify the source build entry points for MUSA-enabled builds. They are provided for users of this repository and are not a record of validation performed during publication.

## Source Completeness

The upstream source layout is retained, including non-MUSA platform code, examples, tests, documentation, and third-party notices. Retaining that material preserves source completeness and upstream attribution.
