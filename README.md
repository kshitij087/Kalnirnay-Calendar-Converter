# 📅 Kalnirnay Calendar Converter

A comprehensive **Gregorian to Hindi Calendar** conversion system implemented in C programming language using **Linked List** data structure.

## 🎯 Features

- ✅ Convert Gregorian dates to Hindi (Vikram Samvat) calendar
- ✅ Display Hindu months, Paksha, and Tithi
- ✅ Store conversion history using Linked List
- ✅ Search previously converted dates
- ✅ Display monthly calendar
- ✅ User-friendly text-based interface
- ✅ Windows/Linux/macOS compatible

## 🛠️ Technologies Used

- **Language:** C
- **Data Structure:** Singly Linked List
- **Concepts:** Dynamic Memory Allocation, Struct Manipulation

## 🚀 How to Run

### Compile the code:
```bash
gcc kalnirnay.c -o kalnirnay
```

### Run the program:
```bash
./kalnirnay          # Linux/macOS
kalnirnay.exe        # Windows
```

## 💡 How It Works

1. **Linked List Implementation**: Each date conversion is stored as a node
2. **Conversion Algorithm**: Calculates Vikram Samvat year (+57 years from Gregorian)
3. **Hindu Calendar Mapping**: Maps to 12 Hindu months with Paksha and Tithi
4. **History Management**: Maintains conversion history using linked list

## 📸 Features Overview

### Main Menu Options:
1. Convert Gregorian Date to Hindi Calendar
2. View Conversion History
3. Search for Specific Date
4. Display Monthly Calendar
5. Clear Conversion History
6. Exit

## 👨‍💻 Author

Created as part of Data Structures learning project

## 📝 License

This project is open source and available under the MIT License.
```

4. Save the file (`Ctrl+S`)

### **Create .gitignore:**

1. Click **File** → **New File**
2. Save it as `.gitignore` (note the dot at the beginning)
3. Copy and paste this:
```
# Compiled files
*.exe
*.out
*.o
kalnirnay

# VS Code settings
.vscode/

# System files
.DS_Store
Thumbs.db

# Temporary files
*.tmp
*.temp