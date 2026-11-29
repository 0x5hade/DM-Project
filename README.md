# How to run
1. Install CMake if not installed.
2. Run: `git clone https://github.com/xlnt-community/xlnt.git xlnt --recurse-submodules`
3. Create and Go to build/ directory.
4. Run: `cmake ..`
5. Run: `cmake --build .`

# Supports both CSV and Excel files.
Set `USE_EXCEL` at the top of `main.cpp` to 0 for CSV, and to 1 for XLSX

