# File Search Engine (C++)

**Language:** C++  
**Type:** Multi-threaded, Menu-driven Project  

---

## Project Overview
The File Search Engine is a C++ application designed to efficiently index and search files in a directory.  
It supports **keyword-based search**, optional **file type filtering**, **searching file contents**, and **CSV export**.  
The project demonstrates **multi-threading, file I/O, STL, OOP, and CLI interface design**, making it ideal for portfolios and GitHub projects.

---

## Features
1. **Multi-threaded Indexing:** Uses multiple threads to index all files in a directory recursively for faster performance.  
2. **Metadata Storage:** Tracks file path, name, size, and last modified timestamp.  
3. **Flexible Search:** Search by keyword, file type, or content.  
4. **Menu-Driven CLI:** Interactive menu for searching and exporting results.  
5. **CSV Export:** Save search results in CSV format.  
6. **Cross-Platform:** Uses standard C++17 libraries and filesystem.

---

## Project Structure

```text
FileSearchEngine/
├── include/
│   └── FileSearchEngine.h   # Header file with class declarations
├── src/
│   ├── FileSearchEngine.cpp # Implementation of search logic
│   └── main.cpp             # Entry point and CLI handling
├── Makefile                 # Build system configuration
├── .gitignore               # Files to be excluded from Git
└── README.md                # Project documentation


## ⚙️ How to Build & Run

### Step 1: Compile
```bash
# Compile the project using Make
make

**Step 2: Run**

```md
### Step 2: Run
```bash
# Run the File Search Engine
./FileSearchEngine

**Windows note**

```md
> On Windows, run:
```bash
FileSearchEngine.exe


🖥️ Usage

Enter the folder path to index files.
Choose an option from the menu:
1 – Search by keyword
2 – Search by keyword + file type
3 – Export the last search results to CSV
4 – Exit

💡 Example

Enter folder path to index files: /home/user/docs
Indexing files (multi-threaded)...
Indexing complete!

=== File Search Menu ===
1. Search by keyword
2. Search by keyword + file type
3. Export last search result to CSV
4. Exit

Enter your choice: 1
Enter keyword to search: report
Found 3 file(s):
File Path                                         File Name                     Size(B)    Last Modified
----------------------------------------------------------------------------------------------------------
/home/user/docs/2025_report.txt                  2025_report.txt               1024       2025-08-07 14:22:01
/home/user/docs/project_notes.txt                project_notes.txt             2048       2025-08-05 10:11:45
/home/user/docs/summary.txt                      summary.txt                   512        2025-08-03 09:30:22

🧠 Concepts Used

C++17 (std::filesystem)
Multi-threading (std::thread, std::mutex)
Data Structures (vector, queue)
File Handling (ifstream, ofstream)
Object-Oriented Programming (OOP)
Command Line Interface (CLI)


🔮 Future Improvements

GUI-based interface
Fuzzy search / regex support
Ranking results by relevance
Persistent indexing (save/load index)


👩‍💻 Author:Aakriti Srivastava
Pre-final Year CSE Student
