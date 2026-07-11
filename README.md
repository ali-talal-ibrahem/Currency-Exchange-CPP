# 💱 Currency Exchange Project

A simple and clean **console-based currency exchange application** built in **C++**. This project is designed to simulate basic exchange operations and currency rate management with a strong focus on file-based persistence, user validation, and a professional console interface.

---

## 🔑 Login Credentials

To start the application, use these credentials:
- **Username**: `Admin`
- **Password**: `None`

> ⚠️ **Important**: The stored password in `Users.txt` is **encrypted** and not kept in plain text. If you decide to use this project, you must download the required external libraries from the links shown below.

---

## 📋 Required Libraries

Before running this project, download these four required header files from their repositories. They are essential for utility helpers, input validation, string handling, and date operations.

| Library | Purpose | Repository |
|---------|---------|------------|
| **ClsUtil.h** | General utility functions | [Util-Library-CPP](https://github.com/ali-talal-ibrahem/Util-Library-CPP) |
| **ClsInputValidate.h** | Input validation and error handling | [Input-Library-CPP](https://github.com/ali-talal-ibrahem/Input-Library-CPP) |
| **ClsString.h** | Advanced string manipulation | [String-Library-CPP](https://github.com/ali-talal-ibrahem/String-Library-CPP) |
| **ClsDate.h** | Date handling and operations | [Date-Library-CPP](https://github.com/ali-talal-ibrahem/Date-Library-CPP) |

> 💡 **How to use**: Download or clone these repositories, then place the `.h` files in the project root before compiling.

---

## 🌟 Project Features

- **Secure login** with encrypted password storage.
- **Fixed admin account** that cannot be removed or modified by standard users.
- **Currency management** with a central exchange screen and rate updates.
- **File-based data storage** using `File_Database/` for structured persistence.
- **Simple menu-driven interface** for easy console navigation.
- **Input validation** to avoid invalid entries and reduce runtime errors.
- **Formatted output** for professional console tables and summaries.
- **Login tracking** and audit-friendly operations.

---

## 🧭 How the Project Works

This application works as a console-driven currency exchange system with user authentication and file persistence.

1. The user runs the executable and enters the login screen.
2. The system validates credentials against `Users.txt`.
3. After successful login, the user can access the exchange main menu.
4. Currency rates and user actions are managed through the available screens.
5. All changes are saved in plain text files under `File_Database/`.

The project relies on a lightweight architecture of header files and a single main source file. The logic is split into screens and user classes to keep the code organized and maintainable.

---

## 📂 Project Structure

### Main Entry Point
- **`CurrancyExchange.cpp`**: The main file that starts the application and controls the program flow.

### Supporting Headers (C Header Source Files/)
- **`CalculatorCurrencyScreen.h`**: Handles currency rate calculations and conversion logic.
- **`clsBankUsers.h`**: Manages admin and user credentials with access validation.
- **`clsCurrenciesListScreen.h`**: Displays supported currency rates in a formatted list.
- **`clsCurrency.h`**: Defines currency objects and related operations.
- **`clsCurrencyMainScreen.h`**: Main menu interface for the currency exchange flow.
- **`clsFindCurrencyScreen.h`**: Allows searching for a specific currency rate.
- **`clsLoginScreen.h`**: Handles login validation and user authentication.
- **`clsPerson.h`**: Defines the base person model used by user accounts.
- **`clsScreen.h`**: Base class for console screens and common UI methods.
- **`Global.h`**: Shared constants and global state used across the project.
- **`UpdateCurrencyRateScreen.h`**: Interface for updating currency exchange rates.

### Database Files (File_Database/)
- **`Currencies.txt`**: Stores currency codes, exchange rates, and metadata.
- **`Users.txt`**: Stores system users, encrypted passwords, and permission flags.

---

## 🚀 Installation & Setup

### Step 1: Open the Project
Open the folder in your C++ IDE or editor.

### Step 2: Add Required Library Headers
Download the four required headers from the listed repositories and place them beside `CurrancyExchange.cpp`.

> 📌 Important: Copy all header files from the `C Header Source Files` folder and place them next to `CurrancyExchange.cpp` in the project root. The compiler must see these headers at the same level as the main source file.

### Step 3: Confirm the Folder Structure
Make sure your project contains:
```
CurrancyExchange.cpp
ClsUtil.h
ClsInputValidate.h
ClsString.h
ClsDate.h
CalculatorCurrencyScreen.h
clsBankUsers.h
clsCurrenciesListScreen.h
clsCurrency.h
clsCurrencyMainScreen.h
clsFindCurrencyScreen.h
clsLoginScreen.h
clsPerson.h
clsScreen.h
Global.h
UpdateCurrencyRateScreen.h
File_Database/
```

### Step 4: Compile the Project

**Using g++ on Windows or Linux:**
```bash
g++ -std=c++11 CurrancyExchange.cpp -o CurrencyExchange
```

**Using Visual Studio:**
- Create a new C++ Console Application.
- Add `CurrancyExchange.cpp` and all header files.
- Build the solution.

### Step 5: Run the Executable

**Windows Command Prompt:**
```bash
CurrencyExchange.exe
```

**PowerShell:**
```powershell
.\CurrencyExchange.exe
```

---

## 🔎 How to Use

1. Launch the app.
2. Enter `Admin` as username.
3. Enter `None` as password.
4. Navigate the main menu to view currencies, search rates, or update values.
5. Save changes and exit when finished.

---

## ⚠️ Important Note

If you plan to use this project, you must download the following library headers from their repositories and add them to your project before compiling:

| Library | Purpose | Repository |
|---------|---------|------------|
| **ClsUtil.h** | General utility functions | [Util-Library-CPP](https://github.com/ali-talal-ibrahem/Util-Library-CPP) |
| **ClsInputValidate.h** | Input validation and error handling | [Input-Library-CPP](https://github.com/ali-talal-ibrahem/Input-Library-CPP) |
| **ClsString.h** | Advanced string manipulation | [String-Library-CPP](https://github.com/ali-talal-ibrahem/String-Library-CPP) |
| **ClsDate.h** | Date handling and operations | [Date-Library-CPP](https://github.com/ali-talal-ibrahem/Date-Library-CPP) |

---

## 🛠 Troubleshooting

| Problem | Solution |
|--------|----------|
| Missing header files | Download `ClsUtil.h`, `ClsInputValidate.h`, `ClsString.h`, and `ClsDate.h` from the repositories and place them in the project root. |
| `File_Database` missing | Create the `File_Database` folder next to `CurrancyExchange.cpp`. |
| Login fails | Ensure `Users.txt` exists and use username `Admin` with password `None`. |
| Compile errors | Use `-std=c++11` or newer when building the source file. |

---

## 📌 Final Notes

This project is a focused currency exchange demo with secure admin login and rate management features. It is best used as a starting point for learning C++ console applications, file handling, and simple permissions logic.

Enjoy exploring the system and customizing it for your own currency exchange workflow.

Best regards, Ali Talal Ibrahem | Last Update: July 11, 2026
