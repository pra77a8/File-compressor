# File Compressor

File Compressor is a C++ project that supports two compression workflows:

- Custom Huffman-based lossless compression and decompression (CLI and GUI for non-zip decode path)
- Real ZIP creation and extraction in GUI mode on Windows

The core implementation is in [project.cpp](project.cpp).

## What Is Used

- Language: C++
- Compiler: g++ (MinGW on Windows)
- Standard Library: iostream/fstream, vector, unordered_map, queue (priority_queue), bitset, string
- Windows GUI API (optional build): Win32 API via windows.h and commdlg.h
- ZIP integration (GUI): Windows PowerShell commands
        - Compress-Archive
        - Expand-Archive

## Features

- CLI menu with two operations:
        - Compress file using Huffman coding
        - Decompress Huffman-compressed file
- Optional Windows GUI with file dialogs:
        - Choose input file
        - Choose output path
        - Compress to .zip
        - Decompress .zip by extraction
        - Decompress non-zip file through Huffman decoder
- Binary-safe file read/write (byte-level processing)

## Data Structures Used

- struct Node
        - Fields: character, frequency, left, right
        - Represents one Huffman tree node
- priority_queue<Node>
        - Used as a min-priority structure (via overloaded comparison)
        - Repeatedly picks least-frequency nodes for Huffman tree construction
- unordered_map<char, int>
        - Frequency table of characters in input
- unordered_map<char, string>
        - Huffman code table mapping character to bitstring
- vector<char> and vector<int>
        - Temporary containers for unique characters and frequencies
- string
        - Encoded bitstream accumulation and decode traversal state

## Core Logic Behind the Project

### 1. Frequency Counting

- Read input file byte by byte
- Count each character occurrence in unordered_map<char, int>

### 2. Huffman Tree Construction

- Convert frequency map into character and frequency vectors
- Push each symbol as a Node into priority_queue
- Pop two lowest-frequency nodes, merge, push back
- Repeat until one root remains

### 3. Code Generation

- Traverse tree recursively
- Left edge appends 0, right edge appends 1
- Save resulting prefix-free codes in unordered_map<char, string>

### 4. Huffman Compression Format

The custom compressed output stores:

- Number of entries in code table
- For each entry: character, code length, code text
- Encoded bit length
- Encoded payload bytes (bitset packing in groups of 8)

### 5. Huffman Decompression

- Read code table and encoded bit length
- Read payload bytes and reconstruct bitstring
- Trim padding using stored bit length
- Decode by matching running code fragments against code table

## GUI Logic (Windows Optional)

When compiled with ENABLE_GUI:

- App starts GUI by default
- Browse button opens native file picker
- Compress button:
        - Prompts output save path as .zip
        - Uses PowerShell Compress-Archive
- Decompress button:
        - If input ends with .zip: extracts with Expand-Archive to input.zip_extracted folder
        - Else: runs existing Huffman decompressor and saves decoded text

This keeps backend logic in C++ while using native Windows tools for ZIP archive compatibility.

## Build And Run

### Windows CLI (Huffman)

```bash
g++ project.cpp -o project.exe
./project.exe
```

### Windows GUI (File Picker + ZIP)

```bash
g++ project.cpp -DENABLE_GUI -o project_gui.exe -lcomdlg32
./project_gui.exe
```

If project_gui.exe is already open, close it before rebuilding.

### Linux CLI (Huffman)

```bash
g++ project.cpp -o project
./project
```

GUI and ZIP PowerShell path are Windows-specific.

## Time And Space Complexity (Huffman Path)

- Frequency counting: O(n)
- Tree building with priority queue: O(k log k)
        - n = number of input characters
        - k = number of unique symbols
- Encoding: O(n)
- Decoding (current table scan approach): can be slower than tree-based decode, approximately O(n * k) worst-case
- Extra space: O(k) for maps/tree plus encoded output buffer

## Known Limitations

- The custom Huffman format is not a standard archive format.
- ZIP compression is currently available in GUI mode on Windows via PowerShell.
- Huffman decode currently matches codes by scanning map entries for each bit growth step; this is correct but not the fastest approach.
- Memory allocated for Huffman nodes is not explicitly released before process exit.

## File Layout

- [project.cpp](project.cpp): full implementation (CLI, Huffman logic, optional Win32 GUI and ZIP integration)
- [original.txt](original.txt): sample input file
- [LICENSE](LICENSE): MIT license

## Members

- Krish Nariya
- Aakarsh Lohani
- Piyusha Mukherjee
- Nivedha Sriram
- Priyam Kotnala
- Dave Meshak

## References

- https://www.geeksforgeeks.org/text-file-compression-and-decompression-using-huffman-coding/
- https://codereview.stackexchange.com/questions/195251/compression-decompression-using-huffman-coding-algorithm
- https://www.programiz.com/dsa/huffman-coding

## License

This project is licensed under MIT. See [LICENSE](LICENSE).


