# 🖥️ Mini OS Shell (C Project)

A simple custom **Mini Operating System Shell** built in C that simulates basic functionalities of a command-line interface. It includes user authentication, command execution, logging, and background process handling.

---

## 🚀 Features

- 🔐 **Owner Authentication System**
  - Secure login for owner using password
  - Owner gets special privileges

- 👤 **User Logging System**
  - Stores usernames with timestamps in `users.log`
  - Tracks all users who access the system

- 📂 **Built-in Commands**
  - `cd` → Change directory
  - `pwd` → Show current directory
  - `exit` → Exit shell
  - `showusers` → View logged users (Owner only)

- ⚙️ **Command Execution**
  - Executes system commands using `execvp()`

- 🔄 **Background Process Support**
  - Run commands in background using `&`
  - Example: `sleep 5 &`

---

## 🛠️ Technologies Used

- Language: **C**
- System Calls:
  - `fork()`
  - `execvp()`
  - `waitpid()`
  - `chdir()`
- File Handling in C

---

## 📦 How to Run

### Step 1: Compile the Code
```bash
gcc mini_os.c -o mini_os

## 📘 Example Uses

developer@mini-os> pwd
/home/developer

developer@mini-os> cd ..

developer@mini-os> sleep 10 &
[Running in background | PID: 1234]

developer@mini-os> showusers
Access Denied! Only owner can view users.
