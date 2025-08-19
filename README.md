
# Parking Lot Management System

This is a simple, console-based Parking Lot Management System written in C++17 using CMake. It helps manage parking slots for cars and bikes, supports VIP and regular slots, calculates parking fees, and generates receipts. The project also includes basic admin features and unit tests.

## Key Features

- **VIP and Regular Slots:** VIP members get priority parking.
- **Per-Hour Billing:** Different rates for cars and bikes.
- **Receipts:** Each parking session generates a receipt saved as a text file.
- **Admin Controls:** Admin password is stored securely and required for certain actions.
- **Command-Line Interface:** Easy-to-use menu for parking, releasing, searching, checking status, and updating rates.
- **Unit Tests:** Core functions are tested using simple assert statements (no external frameworks needed).

## Getting Started

### Prerequisites
- [CMake 3.16+](https://cmake.org/download/)
- [Visual Studio (with C++ tools)](https://visualstudio.microsoft.com/) **or** [MinGW-w64](http://mingw-w64.org/)

### Building on Windows (Visual Studio)
1. Open PowerShell or Developer PowerShell.
2. Run:
   ```powershell
   cd C:\Users\Raju\vinay
   cmake -S . -B build -G "Visual Studio 17 2022" -A x64
   cmake --build build --config Release
   ```

Run the app:
```powershell
build\Release\parking_app.exe
```

### Building with MinGW-w64
1. Open PowerShell.
2. Run:
   ```powershell
   cd C:\Users\Raju\vinay
   cmake -S . -B build -G "MinGW Makefiles"
   cmake --build build --config Release
   ```
3. To start the app:
   ```powershell
   build\parking_app.exe
   ```

## Running Tests
After building, run all tests with:
```powershell
ctest --test-dir build --output-on-failure -C Release
```
This will check the main modules:
- Time calculations
- Utility functions
- Parking lot logic
- Handling of negative values

## Project Structure

```
vinay/
  CMakeLists.txt         # Build configuration
  include/               # Header files
    ParkingLot.hpp
    Time.hpp
    Utils.hpp
  src/                   # Source code
    ParkingLot.cpp
    Utils.cpp
    main.cpp
  tests/                 # Unit tests
    test_parkinglot.cpp
    test_time.cpp
    test_utils.cpp
  README.md
```

## Notes
- Receipts are saved as `receipt_<VEHICLE>.txt` in the working directory.
- The admin password is stored in `admin_pass.txt`. If missing, you will be prompted to set it when you run the app.
- Enter times in `HH:MM` 24-hour format.

## How to Extend This Project
- Save and reload active parking slots (add persistence).
- Allow VIP slot range to be set in a config file.
- Upgrade tests to use GoogleTest for more advanced testing.

---
If you have any questions or want to contribute, feel free to open an issue or pull request!
