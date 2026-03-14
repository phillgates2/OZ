Merged external source imports (non-destructive)

Source snapshots:
- etoz: https://github.com/phillgates2/etoz/tree/4975d1eda78a8933745d5876c2d96084f0f6a6ff/trunk/src
- noquarter: https://github.com/phillgates2/noquarter/tree/abf76bdc09ce3ca7d69000ab8321465e54ed9a64/trunk/src

What was imported:
- C/C++ source and headers only (`*.c`, `*.cc`, `*.cpp`, `*.h`, `*.hpp`, `*.hh`)
- Preserved upstream folder layout under:
  - `src/merged/etoz/`
  - `src/merged/noquarter/`

C++ conversion:
- All imported `*.c` files were renamed to `*.cpp`.
- No imported `*.c` files remain in `src/merged`.

Notes:
- This import is intentionally non-destructive and does not overwrite current OZ source paths.
- Core OZ code was separately updated and compiled under modern GCC with explicit C++14 settings.
