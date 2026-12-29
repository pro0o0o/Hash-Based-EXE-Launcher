# Hash-Based EXE Launcher

A Windows C project demonstrating hash-based executable discovery and dynamic process creation.

## Overview

This project is a Proof of Concept (PoC) that explores an alternative approach to identifying Windows executables using hash-based filename matching instead of explicitly specifying executable names.

It enumerates executable files in the Windows System32 directory, calculates a hash for each filename, and compares it against a predefined hash value.

When a matching filename is found, the program constructs its full path and attempts to create a new process using `CreateProcessW`.

## Features

- **Hash-Based Executable Discovery:** Identifies executables using filename hashes.
- **Directory Enumeration:** Searches for executable files using Windows file enumeration APIs.
- **Dynamic Process Creation:** Uses `CreateProcessW` to create a process from the matching executable.
- **Filename Normalization:** Converts lowercase English characters to uppercase before hashing.
- **Memory Management:** Uses the Windows process heap for temporary path allocation.

## Technologies

- C
- Windows API
- CRC32-based hashing
- Process Creation APIs
- Windows Heap Management

## How It Works

1. Enumerates `.exe` files in the Windows System32 directory.
2. Retrieves each executable filename.
3. Calculates a hash using the custom `chash` function.
4. Compares the calculated hash against the requested hash.
5. Constructs the matching executable's full path.
6. Attempts process creation using `CreateProcessW`.
7. Releases allocated memory and closes relevant handles.

## Windows APIs Used

| API | Purpose |
|---|---|
| `FindFirstFileW` | Begins file enumeration |
| `FindNextFileW` | Retrieves subsequent directory entries |
| `FindClose` | Closes the enumeration handle |
| `CreateProcessW` | Creates a new process |
| `GetProcessHeap` | Retrieves the process heap |
| `HeapAlloc` | Allocates memory |
| `HeapFree` | Releases allocated memory |
| `CloseHandle` | Closes process and thread handles |

## Hashing Algorithm

The project uses a CRC32-based hashing implementation with the polynomial constant:

`0xEDB88320`

Lowercase English characters are converted to uppercase before calculating the hash.

The resulting value is used to identify an executable by its filename.

**Note:** Hash values are not guaranteed to be unique. Different filenames can produce the same hash.

## Proof of Concept

A demonstration video is included with this repository to showcase the implementation and its behavior.
## Demo

[![Watch Demo](https://img.youtube.com/vi/LEOangMFD4I/hqdefault.jpg)](https://www.youtube.com/watch?v=LEOangMFD4I)

**Video:** [Hash-Based EXE Launcher – PoC](https://youtu.be/LEOangMFD4I)


## Limitations

- File discovery is restricted to the System32 directory.
- Hash collisions are possible.
- The hash identifies filenames, not executable contents.
- Unicode filename handling is limited by the current implementation.
- Error handling is limited.
- This implementation is a Proof of Concept, not a production-ready process launcher.

## Disclaimer

This project was developed for educational purposes and controlled experimentation with Windows APIs, executable discovery, and process creation.

It does not guarantee stealth or bypass of security products.

## License

See the [LICENSE](LICENSE) file.
