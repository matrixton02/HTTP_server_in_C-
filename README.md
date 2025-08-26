# Simple C++ HTTP Server (Windows)

This project is a minimal **HTTP server written in C++** using **Winsock2** on Windows.  
It can serve static files like **HTML, CSS, JS**, and plain text.  

---

## 🚀 Features
- Handles **basic HTTP GET requests**.
- Serves files from the current working directory.
- Supports:
  - `.html` → `text/html`
  - `.css` → `text/css`
  - `.js` → `application/javascript`
  - Other files → `text/plain`
- Returns a `404 Not Found` response for missing files.
- Run/stop the server by sending a `GET /END` request.

---

## 📂 Project Structure
```
.
├── server.cpp # Main C++ server code
├── index.html # Default served page (example file)
└── README.md # Documentation
```
## ⚙️ Requirements
- Windows OS
- A C++ compiler (e.g., **MinGW g++** or MSVC)
- Winsock2 (already included in Windows SDK)

---

## 🛠️ Compilation

### Using g++ (MinGW):
```sh
g++ server.cpp -o server.exe -lws2_32
```

## ▶️ Usage

# Place your index.html (and any other static files) in the same directory as the server.

Run the server:
```sh
./server.exe
```
Open your browser and go to:
```
http://localhost:8080
```
To stop the server, visit:
```
http://localhost:8080/END
```
## 📌 Example

Request:
```
GET /index.html HTTP/1.1
```
Response:
```
HTTP/1.1 200 OK
Content-Type: text/html
Content-Length: 1234

<html> ... </html>
```
## ⚠️ Notes

The server only supports single-threaded sequential requests.

File serving is limited to the directory where the program runs.

This is not production-ready — intended for learning and experimentation.

## 📖 Learning Concepts

Winsock2 socket programming

Basic HTTP protocol handling

File I/O in C++

Request parsing and response formatting
