# Netflix Watch History with Undo

This project is a simple, locally-hosted web application built to learn about and demonstrate the **Stack** data structure in a real-world scenario. It uses a lightweight C++ HTTP server backend and a vanilla HTML/CSS/JS frontend styled like Netflix.

## How it Works
The core logic relies on a C++ `std::stack` (Last-In, First-Out or LIFO).
- **Push (Watch)**: When you input a show you just watched, it pushes that title to the top of the stack.
- **Pop (Undo)**: If you accidentally clicked watch, or want to undo your action, popping removes the most recently watched show from the top of the stack.

## Technology Stack
- **Backend:** C++11 using the [`cpp-httplib`](https://github.com/yhirose/cpp-httplib) library.
- **Frontend:** Vanilla HTML5, CSS3, and JavaScript interacting with simple JSON-based REST APIs.

## How to Fork and Run

### Prerequisites
- A C++ Compiler (like `g++` or `clang++`) supporting C++11.
- macOS or Linux environment (Windows users may need WSL or MingW).
- Make sure `httplib.h` is downloaded in the project root.

### Setup Instructions

1. **Fork and Clone the Repository:**
   ```bash
   git clone <your-fork-url>
   cd "Netflix Watch History"
   ```

2. **Download Dependencies (if missing):**
   We use `httplib.h` which is a single-header HTTP server.
   ```bash
   curl -L "https://raw.githubusercontent.com/yhirose/cpp-httplib/master/httplib.h" -o "httplib.h"
   ```

3. **Compile the Backend Server:**
   Compile `main.cpp` using your C++ compiler. 
   ```bash
   g++ -O3 -std=c++11 -I. main.cpp -o server -pthread
   ```

4. **Run the Server:**
   ```bash
   ./server
   ```
   You should see terminal output indicating: `Server starting at http://localhost:8080`

5. **Interact:**
   Open your preferred web browser and navigate to:
   [http://localhost:8080](http://localhost:8080)

## API Endpoints
The server exposes the following REST(ish) API endpoints:
- `GET /api/history` - Returns a JSON array of the stack contents from top to bottom.
- `POST /api/watch` - Pushes a new item onto the stack. Accepts the text body.
- `POST /api/undo` - Pops the top item off the stack.
