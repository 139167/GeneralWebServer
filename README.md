Here's the detailed build, run, and feature documentation in Markdown format:

# Simple HTTP Server in C

## Table of Contents
1. [Build Instructions](#build-instructions)
2. [Running the Server](#running-the-server)
3. [Features](#features)
4. [Project Structure](#project-structure)

## Build Instructions

To compile the web server, follow these steps:

```bash
# 1. Create the project directory structure
mkdir -p simple-http-server/{src,build,public}

# 2. Create all the source files as shown in the project structure

# 3. Navigate to the project directory
cd simple-http-server

# 4. Build the project using make
make
```

The build process will:
- Compile all C source files in the `src/` directory
- Place object files in the `build/` directory
- Create the final executable `server` in the `build/` directory

## Running the Server

After successful compilation, start the server with:

```bash
./build/server public
```

This will:
- Start the server on port 8080
- Serve files from the `public/` directory
- Print connection information to stdout

To access the server:
1. Open a web browser
2. Navigate to: `http://localhost:8080/`

To stop the server: Press `Ctrl+C` in the terminal where it's running

## Features

### Implemented Features

- **HTTP/1.1 GET Requests**:
  - Supports basic GET requests for static files
  - Automatically serves `index.html` for root path (`/`)

- **Static File Serving**:
  - HTML, CSS, JavaScript files
  - Common image formats (JPEG, PNG, GIF)
  - Plain text files

- **Error Handling**:
  - 400 Bad Request
  - 404 Not Found
  - 500 Internal Server Error
  - 501 Not Implemented (for non-GET methods)

- **MIME Type Detection**:
  - Automatic Content-Type header based on file extension
  - Supports common web formats

- **Basic HTTP Headers**:
  - Server identification
  - Content-Length
  - Date
  - Connection management

### Technical Details

- Single-threaded, blocking I/O model
- Uses POSIX sockets for network communication
- Simple request parsing
- Memory-safe buffer handling
- Proper file descriptor management

## Project Structure

```
simple-http-server/
├── Makefile                # Build configuration
├── src/                    # Source code
│   ├── main.c              # Entry point
│   ├── server.[ch]         # Server initialization and main loop
│   ├── request.[ch]        # Request parsing and handling
│   ├── response.[ch]       # Response generation
│   └── util.[ch]           # Utility functions
├── build/                  # Build artifacts (created during compilation)
└── public/                 # Web content directory
    ├── index.html          # Default homepage
    └── 404.html            # Custom 404 error page
```

The server is designed to be simple yet extensible, providing a solid foundation for building more complex web applications in C.