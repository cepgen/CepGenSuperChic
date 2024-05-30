# SuperChic interface for CepGen
This repository provides an interface to the SuperChic processes definition to the CepGen event generator.

As for other CepGen-derived projects, the build system is [CMake](https://cmake.org/), and its "standard recipe".

If you are not using a precompiled version of CepGen (i.e. your version of CepGen is [built from sources](https://cepgen.hepforge.org/install)), the `CEPGEN_PATH` environment variable should be set to the base source directory:

```bash
export CEPGEN_PATH=/path/to/cepgen/sources
```

Then, the usual CMake build recipe can be used:

```bash
mkdir build
cd build
cmake ..
make [-j]
```

The resulting object is a shared `CepGenSuperChic` library containing all requirements to define a process in CepGen's runtime environment.

This `.so` or `.dll` library can then be loaded into the CepGen runtime environment through the `-a` argument of CepGen's main executable, or using the `cepgen::loadLibrary` statement in custom user-defined executables.

All steering cards (conventionally, for backward compatibility, new ones should be following [the Python format](https://cepgen.hepforge.org/cards-python)) stored in the [cards/](cards) directory are copied into a new directory in the build directory, for simplicity.
