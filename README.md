# qsim-musa

qsim-musa is maintained by Moore Threads as a MUSA adaptation of qsim, a high-performance Schrödinger full-state-vector quantum circuit simulator with C++ and Python interfaces.

## Source Lineage

- Upstream repository: https://github.com/quantumlib/qsim
- Inherited source version: v0.23.0.dev0
- Upstream baseline commit: `376938d931380ab0d54d893fdaa4aacadd3c02f3`
- MUSA migration ref: `origin/musa-qsim`
- MUSA migration commit: `02c95f56a77aa818fa84ffb16ee7f3e2b33b8d34`

## MUSA Adaptation

- adds a CUDA-to-MUSA compatibility layer for simulator GPU code
- adds a MUSA pybind interface under pybind_interface/musa
- keeps CPU, CUDA, HIP, and qsimcirq source structure available

The repository preserves the inherited upstream source structure unless a file is part of the MUSA adaptation. CUDA, CPU, Python, examples, tests, documentation, and third-party source material are retained so the published tree remains a complete source distribution.

## Dependencies

- CMake
- Python build tooling
- MUSA SDK with mcc
- Python dependencies declared by qsimcirq

Install project-specific dependencies according to the inherited build files and use a MUSA SDK environment when building MUSA targets.

## Build

```bash
python -m pip install -r requirements.txt
python -m pip install .
cmake -S . -B build
cmake --build build
```

These commands describe the static source build entry points. This publication workflow did not run a build or runtime test.

## Basic Usage

- import qsimcirq from Python
- select the MUSA extension in an environment where mcc and the MUSA SDK are available

## Repository Layout

- lib: simulator headers and CUDA/MUSA mapping layer
- pybind_interface/musa: MUSA Python extension binding
- qsimcirq: Python package

## Contributing

Contributions should keep MUSA-specific changes clearly scoped, preserve upstream attribution, and avoid removing inherited platform support unless a change is explicitly agreed for this fork.

## Attribution and License

This project is derived from qsim at the source version and baseline listed above. Upstream copyright and notice material is retained in the source tree. See [LICENSE](LICENSE) for the Moore Threads license declaration for this MUSA adaptation and the inherited source license terms.
