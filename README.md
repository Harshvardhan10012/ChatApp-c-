# 💬 ChatApp — Real-time C++ Chat Application

A lightweight **real-time chat application** built in **C++** using **WebSocket++**, **Boost.Asio**, and **CMake**.  
It enables multiple clients to connect to a central server and exchange text messages instantly.

[![Build Status](https://img.shields.io/badge/build-passing-brightgreen?style=for-the-badge&logo=cmake)]()
[![C++](https://img.shields.io/badge/C%2B%2B-17-blue?style=for-the-badge&logo=c%2B%2B)]()
[![Boost](https://img.shields.io/badge/Boost-1.89.0-orange?style=for-the-badge&logo=boost)]()
[![Platform](https://img.shields.io/badge/Platform-Windows%20x64-lightgrey?style=for-the-badge&logo=windows)]()

---

## 🚀 Features

- 🖧 **Real-time messaging** using WebSockets  
- 💻 **Client–Server architecture** (supports multiple clients simultaneously)  
- ⚙️ **Cross-platform build system** using CMake  
- 🧩 **Dependency management** with vcpkg  
- 📦 **Boost.Asio & WebSocket++ integration** for high-performance network I/O  
- 🪶 Lightweight, fast, and minimal dependencies  

---

## 🧱 Project Structure

ChatApp/
│
├── CMakeLists.txt # CMake build configuration
├── client.cpp # WebSocket client implementation
├── server.cpp # WebSocket server implementation
└── build/ # (auto-generated build folder)


---

## 🧰 Dependencies

| Library | Purpose | Installed via |
|----------|----------|---------------|
| [Boost](https://www.boost.org/) | Provides `random`, `system`, `thread` for networking | vcpkg |
| [WebSocket++](https://github.com/zaphoyd/websocketpp) | WebSocket client/server API | vcpkg |
| [Asio](https://think-async.com/) | Asynchronous I/O for networking | vcpkg |
| [CMake](https://cmake.org/) | Build system generator | Manual |
| [Visual Studio 2022](https://visualstudio.microsoft.com/) | Compiler & IDE | Manual |
| [vcpkg](https://github.com/microsoft/vcpkg) | C++ package manager | Manual |

---

## ⚙️ Installation & Setup

### 1️⃣ Clone the Repository

```bash
git clone https://github.com/yourusername
cd ChatApp
2️⃣ Install Dependencies (via vcpkg)

Make sure you have vcpkg installed:
git clone https://github.com/microsoft/vcpkg.git
cd vcpkg
bootstrap-vcpkg.bat
Then, install required libraries:
vcpkg install boost:x64-windows
vcpkg install websocketpp:x64-windows
vcpkg install asio:x64-windows
3️⃣ Build the Project

Run the following commands in PowerShell:
cd C:\ChatApp
rmdir /s /q build  # (optional: clean previous build)
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake"
cmake --build build --config Release
4️⃣ Locate Executables

After successful compilation, executables will be found here:
C:\ChatApp\build\Release\
  ├── chat_server.exe
  └── chat_client.exe
▶️ Running the Chat Application
🖥️ Step 1: Start the Server

In PowerShell:
cd C:\ChatApp\build\Release
.\chat_server.exe
You should see:
Server started on port 9002
💬 Step 2: Run Clients

Open another PowerShell window for each client and run:
cd C:\ChatApp\build\Release
.\chat_client.exe
🧩 How It Works
🏗️ Architecture Overview
          ┌──────────────┐
          │ chat_server  │
          │ (C++)        │
          └──────┬───────┘
                 │
     ┌───────────┴───────────┐
     │                       │
┌────────────┐         ┌────────────┐
│ chat_client│         │ chat_client│
│  (User A)  │         │  (User B)  │
└────────────┘         └────────────┘
Server (chat_server.cpp)

Listens on a WebSocket port (default: 9002)

Accepts multiple client connections

Broadcasts incoming messages to all connected clients

Client (chat_client.cpp)

Connects to the WebSocket server

Sends user messages

Displays incoming broadcasts
🧰 Troubleshooting
| Issue                                    | Cause                       | Fix                                                                                 |
| ---------------------------------------- | --------------------------- | ----------------------------------------------------------------------------------- |
| `'vcpkg' is not recognized`              | vcpkg not added to PATH     | Run with full path: `C:\vcpkg\vcpkg.exe install ...`                                |
| `Cannot open include file: boost/...hpp` | Boost not found             | Reinstall Boost: `vcpkg install boost:x64-windows`                                  |
| `chat_server.exe not recognized`         | PowerShell restriction      | Run with `.\chat_server.exe` instead                                                |
| Build fails                              | CMake not linked with vcpkg | Ensure `-DCMAKE_TOOLCHAIN_FILE="C:/vcpkg/scripts/buildsystems/vcpkg.cmake"` is used |


🧩 Future Enhancements

🔒 Add user authentication

💾 Persistent chat logs (via SQLite or file)

🌐 WebSocket over SSL (wss://)

📱 GUI client using Qt or ImGui

🧠 AI message summarization using NLP

👨‍💻 Author
   Harshvardhan
