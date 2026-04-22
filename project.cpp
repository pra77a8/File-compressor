//Project Title : File Compression
//Date : 17/11/23
#include <bits/stdc++.h>
#if defined(_WIN32) && defined(ENABLE_GUI)
#include <windows.h>
#include <commdlg.h>
#endif
using namespace std;

// Node Structure
struct Node {
    char character;
    int frequency;
    struct Node *left, *right;

    Node(char c, int f) : character(c), frequency(f),left(nullptr),right(nullptr) {}

    // Overloading the < operator for min heap
    bool operator<(const Node &other) const {
        return frequency > other.frequency;
    }
};


// Function to build min-heap with data given
// chr[] - array of unique characters
// freq[] - array of frequencies of unique characters
priority_queue<Node> buildMinHeap(vector<char> &chr, vector<int> &freq) {
    priority_queue<Node> min_Heap;
    for (int i = 0; i < chr.size(); ++i) {
	    Node* node = new Node(chr[i],freq[i]);
	    min_Heap.push(*node);
    }
    return min_Heap;
}

// Function to build huffman tree
Node* buildHuffman(priority_queue<Node> minHeap){
	while(minHeap.size() > 1){
		Node *left = new Node(minHeap.top());
		minHeap.pop();
		Node *right = new Node(minHeap.top());
		minHeap.pop();

		Node* mergedNode = new Node('$', left->frequency+right->frequency);
		mergedNode->left = left;
		mergedNode->right = right;
		minHeap.push(*mergedNode);
	}
	return new Node(minHeap.top());
}
//--------END--------


// Function to print huffman codes
unordered_map<char,string> huffmanCodes;
unordered_map<char,string> HuffmanCodes(Node* root,string code=""){
	if(root==nullptr){
		return huffmanCodes;
	}
	if(root->character!='$'){
		huffmanCodes[root->character] = code;
	}
	HuffmanCodes(root->left,code+"0");
	HuffmanCodes(root->right,code+"1");
	return huffmanCodes;
}
//--------END-------

// Function to substitude the huffman codes(compressor)
bool compressor(const string& f_name, const string& outputFileName) {
    // Open the output file for writing
    fstream inp_file;
    inp_file.open(f_name, ios::in | ios::binary);
    if (!inp_file.is_open()) {
        std::cerr << "Error opening input file!" << std::endl;
        return false;
    }
    
    std::ofstream outputFile(outputFileName, std::ios::binary);
    if (!outputFile.is_open()) {
        std::cerr << "Error opening output file!" << std::endl;
        return false;
    }

    // Write the size of the Huffman codes map to the output file
    size_t huffmanCodesSize = huffmanCodes.size();
    outputFile.write(reinterpret_cast<const char*>(&huffmanCodesSize), sizeof(size_t));

    // Write the Huffman codes to the output file
    for (const auto& entry : huffmanCodes) {
        outputFile.put(entry.first);  // Write the character
        outputFile.put(entry.second.length());  // Write the code length
        outputFile << entry.second;  // Write the code
    }

    // Write the separator between Huffman codes and encoded text
    outputFile.put('\n');

    // Write the encoded text to the output file using bit manipulation
    string encodedBits;
    char ch;
    while (inp_file.get(ch)) {
        encodedBits += huffmanCodes.at(ch);
    }

    // Calculate the padding (number of bits to be added)
    size_t padding = (8 - (encodedBits.length() % 8)) % 8;
    encodedBits += std::string(padding, '0');  // Pad with zeros

    // Write the size of the encoded text to the output file
    size_t encodedBitsSize = encodedBits.size();
    outputFile.write(reinterpret_cast<const char*>(&encodedBitsSize), sizeof(size_t));

    // Write the encoded text to the output file using bytes
    for (size_t i = 0; i < encodedBitsSize; i += 8) {
        std::bitset<8> bits(encodedBits.substr(i, 8));
        outputFile.put(bits.to_ulong());
    }

    // Close the output file
    outputFile.close();

    std::cout << "File compressed successfully." << std::endl;
    return true;
}
//--------END---------

// Function to decompress the text file
// it takes the file to be decompressed as argument
bool decompressor(const string& inputFileName, const string& outputFileName = "decompressed.txt") {
    // Open the input file for reading
	// ifstream module for input file handling
    std::ifstream inputFile(inputFileName, std::ios::binary);
	//checking existence of file
    if (!inputFile.is_open()) {
        std::cerr << "Error opening input file!" << std::endl;
        return false;
    }

    // Read the size of the Huffman codes map from the input file
    size_t huffmanCodesSize;
    inputFile.read(reinterpret_cast<char*>(&huffmanCodesSize), sizeof(size_t));

    // Read the Huffman codes from the input file
    std::unordered_map<char, std::string> huffmanCodes;
    for (size_t i = 0; i < huffmanCodesSize; ++i) {
        char character;
        inputFile.get(character);

        char codeLength;
        inputFile.get(codeLength);

        std::string code;
        for (int j = 0; j < codeLength; ++j) {
            code += inputFile.get();
        }

        huffmanCodes[character] = code;
    }

    // Read the separator between Huffman codes and encoded text
    inputFile.get();

    // Read the size of the encoded text from the input file
    size_t encodedBitsSize;
    inputFile.read(reinterpret_cast<char*>(&encodedBitsSize), sizeof(size_t));

    // Read the encoded text from the input file using bytes
    std::string encodedBits;
    char byte;
    while (inputFile.get(byte)) {
        encodedBits += std::bitset<8>(byte).to_string();
    }

    // Truncate to the actual size
    encodedBits.resize(encodedBitsSize);

    // Close the input file
    inputFile.close();

    // Decode the text
    std::string decodedText;
    std::string currentCode;

    for (char bit : encodedBits) {
        currentCode += bit;
        for (const auto& entry : huffmanCodes) {
            if (entry.second == currentCode) {
                decodedText += entry.first;
                currentCode.clear();
                break;
            }
        }
    }
    fstream out_file;
    out_file.open(outputFileName, ios::out | ios::binary);
    if (!out_file.is_open()) {
        std::cerr << "Error opening output file!" << std::endl;
        return false;
    }
    out_file << decodedText;
    cout << "File decompressed successfully." <<endl;
    return true;
}

// --------END--------


// UTILITY FUNCTIONS
// Function to store unique characters in a character array
vector<char> buildChar(unordered_map<char, int> map) {
    vector<char> unique_chars;
    for (auto pair : map) {
        unique_chars.push_back(pair.first);
    }
    return unique_chars;
}

// Function to store frequencies of unique characters in an array
vector<int> buildFreq(unordered_map<char, int> map) {
    vector<int> unique_freq;
    for (auto pair : map) {
        unique_freq.push_back(pair.second);
    }
    return unique_freq;
}

// Function to count unique characters and frequencies
unordered_map<char, int> countChar(string& file_name) {
    unordered_map<char, int> charCount;

    fstream file;
    file.open(file_name, ios::in | ios::binary);

    if (!file) {
        cout << "check file name";
        return charCount;
    }

    char c;
    while (file.get(c)) {
        if (charCount.find(c) == charCount.end()) {
            charCount[c] = 1;
        } else {
            charCount[c]++;
        }
    }
    return charCount;
}

// --------END--------

bool compressFlow(const string& inputFile, const string& outputFile) {
    huffmanCodes.clear();
    string mutableInput = inputFile;

    unordered_map<char, int> result = countChar(mutableInput);
    if (result.empty()) {
        cout << "Input file is empty or unavailable." << endl;
        return false;
    }

    vector<char> uniqueChars = buildChar(result);
    vector<int> uniqueFreq = buildFreq(result);
    priority_queue<Node> minHeap = buildMinHeap(uniqueChars, uniqueFreq);
    Node* root = buildHuffman(minHeap);
    HuffmanCodes(root, "");

    return compressor(inputFile, outputFile);
}

#if defined(_WIN32) && defined(ENABLE_GUI)
enum ControlId {
    ID_PATH_EDIT = 101,
    ID_BROWSE_BUTTON = 102,
    ID_COMPRESS_BUTTON = 103,
    ID_DECOMPRESS_BUTTON = 104,
    ID_STATUS_LABEL = 105
};

std::string pickFile(HWND owner) {
    char fileName[MAX_PATH] = {0};
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Text/Compressed Files\0*.txt;*.bin;*.huff;*.*\0All Files\0*.*\0";
    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

    if (GetOpenFileNameA(&ofn)) {
        return string(fileName);
    }
    return "";
}

std::string pickSaveFile(HWND owner, bool forCompression, const std::string& inputPath) {
    char fileName[MAX_PATH] = {0};
    OPENFILENAMEA ofn;
    ZeroMemory(&ofn, sizeof(ofn));
    ofn.lStructSize = sizeof(ofn);
    ofn.hwndOwner = owner;
    ofn.lpstrFile = fileName;
    ofn.nMaxFile = MAX_PATH;

    std::string defaultName = inputPath + (forCompression ? ".zip" : ".decoded.txt");
    strncpy(fileName, defaultName.c_str(), MAX_PATH - 1);

    if (forCompression) {
        ofn.lpstrFilter = "ZIP Files\0*.zip\0All Files\0*.*\0";
        ofn.lpstrDefExt = "zip";
    } else {
        ofn.lpstrFilter = "Text Files\0*.txt\0All Files\0*.*\0";
        ofn.lpstrDefExt = "txt";
    }

    ofn.nFilterIndex = 1;
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;

    if (GetSaveFileNameA(&ofn)) {
        return string(fileName);
    }
    return "";
}

bool endsWithZip(const std::string& path) {
    if (path.size() < 4) {
        return false;
    }
    std::string suffix = path.substr(path.size() - 4);
    for (char& c : suffix) {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return suffix == ".zip";
}

std::string escapeForPowerShellSingleQuoted(const std::string& value) {
    std::string escaped;
    escaped.reserve(value.size() + 8);
    for (char c : value) {
        if (c == '\'') {
            escaped += "''";
        } else {
            escaped += c;
        }
    }
    return escaped;
}

bool createZipFile(const std::string& inputFile, const std::string& zipFile) {
    std::string in = escapeForPowerShellSingleQuoted(inputFile);
    std::string out = escapeForPowerShellSingleQuoted(zipFile);
    std::string command =
        "powershell -NoProfile -ExecutionPolicy Bypass -Command \"Compress-Archive -LiteralPath '" +
        in + "' -DestinationPath '" + out + "' -Force\"";
    return system(command.c_str()) == 0;
}

bool extractZipFile(const std::string& zipFile, const std::string& destinationFolder) {
    std::string in = escapeForPowerShellSingleQuoted(zipFile);
    std::string out = escapeForPowerShellSingleQuoted(destinationFolder);
    std::string command =
        "powershell -NoProfile -ExecutionPolicy Bypass -Command \"New-Item -ItemType Directory -Path '" +
        out + "' -Force | Out-Null; Expand-Archive -LiteralPath '" + in + "' -DestinationPath '" + out + "' -Force\"";
    return system(command.c_str()) == 0;
}

LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_CREATE: {
            CreateWindowA("STATIC", "File:", WS_VISIBLE | WS_CHILD,
                          20, 20, 40, 24, hwnd, nullptr, nullptr, nullptr);

            CreateWindowA("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL,
                          60, 18, 360, 24, hwnd, (HMENU)ID_PATH_EDIT, nullptr, nullptr);

            CreateWindowA("BUTTON", "Browse", WS_VISIBLE | WS_CHILD,
                          430, 18, 80, 24, hwnd, (HMENU)ID_BROWSE_BUTTON, nullptr, nullptr);

            CreateWindowA("BUTTON", "Compress", WS_VISIBLE | WS_CHILD,
                          120, 65, 140, 34, hwnd, (HMENU)ID_COMPRESS_BUTTON, nullptr, nullptr);

            CreateWindowA("BUTTON", "Decompress", WS_VISIBLE | WS_CHILD,
                          290, 65, 140, 34, hwnd, (HMENU)ID_DECOMPRESS_BUTTON, nullptr, nullptr);

            CreateWindowA("STATIC", "Ready", WS_VISIBLE | WS_CHILD,
                          20, 120, 500, 24, hwnd, (HMENU)ID_STATUS_LABEL, nullptr, nullptr);
            break;
        }
        case WM_COMMAND: {
            int controlId = LOWORD(wParam);
            HWND pathEdit = GetDlgItem(hwnd, ID_PATH_EDIT);
            HWND statusLabel = GetDlgItem(hwnd, ID_STATUS_LABEL);

            if (controlId == ID_BROWSE_BUTTON) {
                string selected = pickFile(hwnd);
                if (!selected.empty()) {
                    SetWindowTextA(pathEdit, selected.c_str());
                }
            } else if (controlId == ID_COMPRESS_BUTTON || controlId == ID_DECOMPRESS_BUTTON) {
                char buffer[MAX_PATH] = {0};
                GetWindowTextA(pathEdit, buffer, MAX_PATH);
                string input = buffer;

                if (input.empty()) {
                    MessageBoxA(hwnd, "Please select a file first.", "File Compressor", MB_OK | MB_ICONWARNING);
                    break;
                }

                bool ok = false;
                string outPath;
                if (controlId == ID_COMPRESS_BUTTON) {
                    outPath = pickSaveFile(hwnd, true, input);
                    if (outPath.empty()) {
                        break;
                    }
                    ok = createZipFile(input, outPath);
                } else {
                    if (endsWithZip(input)) {
                        outPath = input + "_extracted";
                        ok = extractZipFile(input, outPath);
                    } else {
                        outPath = pickSaveFile(hwnd, false, input);
                        if (outPath.empty()) {
                            break;
                        }
                        ok = decompressor(input, outPath);
                    }
                }

                if (ok) {
                    string status = "Done. Output: " + outPath;
                    SetWindowTextA(statusLabel, status.c_str());
                    MessageBoxA(hwnd, status.c_str(), "File Compressor", MB_OK | MB_ICONINFORMATION);
                } else {
                    SetWindowTextA(statusLabel, "Operation failed.");
                    MessageBoxA(hwnd, "Operation failed. Check console/log output.", "File Compressor", MB_OK | MB_ICONERROR);
                }
            }
            break;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

int runGui() {
    const char CLASS_NAME[] = "FileCompressorWindowClass";

    WNDCLASSA wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = GetModuleHandleA(nullptr);
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);

    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0,
        CLASS_NAME,
        "Huffman File Compressor",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 550, 210,
        nullptr,
        nullptr,
        GetModuleHandleA(nullptr),
        nullptr
    );

    if (hwnd == nullptr) {
        return 1;
    }

    ShowWindow(hwnd, SW_SHOW);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageA(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }

    return 0;
}
#endif


// integration of all the functions and debugging
int main(int argc, char** argv) {
#if defined(_WIN32) && defined(ENABLE_GUI)
    if (argc == 1 || (argc > 1 && string(argv[1]) == "--gui")) {
        return runGui();
    }
#endif

    int ch;
    string f_name;
    string file;

    cout << "x-x-x-x-x-x-x-x-x" << endl;
    cout << "|     MENU      |" << endl;
    cout << "x-x-x-x-x-x-x-x-x" << endl;
    cout << "| 1.Compress    |" << endl;
    cout << "| 2.Decompress  |" << endl;
    cout << "x-x-x-x-x-x-x-x-x" << endl;
    cout << "Enter choice :";
    cin >> ch;

    if (ch == 1) {
        cout << "Enter Filename :";
        cin >> f_name;

        // Process1-6 : complete compression flow
        compressFlow(f_name, "output.txt");
    }
    if(ch == 2){
    	cout<<"Enter filename: ";
    	cin>>file;
    	cout<<"Decompressing the file..."<<endl;
    	// Process7 : decompress
	decompressor(file, "decompressed.txt");
    }
    return 0;
}
