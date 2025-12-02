# Webserv - HTTP Server Implementation

A custom HTTP/1.1 web server implementation written in C++98 for the 42 School curriculum.

## 📋 Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Requirements](#requirements)
- [Installation](#installation)
- [Configuration](#configuration)
- [Usage](#usage)
- [Project Structure](#project-structure)
- [Testing](#testing)
- [Technical Details](#technical-details)
- [Contributing](#contributing)

## 🎯 Overview

Webserv is a fully functional HTTP server that implements core web server functionality including request handling, response generation, CGI execution, file serving, and error handling. The project demonstrates understanding of network programming, HTTP protocol, and system-level programming concepts.

## ✨ Features

- **HTTP/1.1 Protocol Support**: Complete implementation of HTTP/1.1 specifications
- **Multiple Server Configurations**: Support for multiple virtual servers on different ports
- **Static File Serving**: Efficient serving of HTML, CSS, JS, and other static content
- **CGI Support**: Execute PHP and Python scripts via Common Gateway Interface
- **File Upload Handling**: Support for POST requests with file uploads
- **Directory Listing**: Automatic directory index generation when enabled
- **Error Page Customization**: Custom error pages for different HTTP status codes
- **URL Redirection**: Support for 30x redirects (internal and external)
- **Non-blocking I/O**: Uses `poll()` for efficient connection handling
- **Request Size Limiting**: Configurable maximum request body size
- **Multi-location Routing**: Different configurations for different URL paths

## 🔧 Requirements

- **C++ Compiler**: Supporting C++98 standard
- **Operating System**: Linux/Unix-based systems
- **Build Tool**: Make
- **Optional**: PHP-CGI and Python3 for CGI script execution

## 🚀 Installation

1. **Clone the repository**:
   ```bash
   git clone <repository-url>
   cd webserv
   ```

2. **Compile the project**:
   ```bash
   make
   ```

3. **Run the server**:
   ```bash
   ./webserv [config_file]
   ```
   If no config file is specified, `default.conf` will be used.

## ⚙️ Configuration

The server uses configuration files similar to Nginx syntax.

### Configuration Directives

#### Server Block
- `listen`: Port number (1-65535)
- `host`: IP address or hostname
- `server_name`: Server identifier
- `root`: Document root directory
- `index`: Default index file
- `client_max_body_size`: Maximum request body size in bytes
- `error_page`: Custom error pages for specific HTTP codes
- `default_error_page`: Fallback error page

#### Location Block
- `methods`: Allowed HTTP methods (GET, POST, DELETE)
- `root`: Override server root for this location
- `index`: Override server index for this location
- `autoindex`: Enable/disable directory listing (on/off)
- `upload_dir`: Directory for file uploads
- `cgi_extension`: File extension for CGI scripts (.php, .py)
- `cgi_path`: Path to CGI interpreter
- `client_max_body_size`: Override server setting for this location
- `return`: HTTP redirection (code + URL)

## 📖 Usage

### Basic Server Start
```bash
# Use default configuration
./webserv

# Use custom configuration
./webserv custom.conf
```

### Testing the Server
```bash
# Basic GET request
curl http://localhost:8080/

# POST request with data
curl -X POST http://localhost:8080/upload -F "file=@test.txt"

# Test CGI script
curl http://localhost:8080/script/test.php

# Test directory listing
curl http://localhost:8080/upload/
```

## 📁 Project Structure

```
webserv/
├── main.cpp                    # Entry point
├── Makefile                    # Build configuration
├── default.conf               # Default server configuration
├── alternate.conf             # Alternative configuration
│
├── config/                    # Configuration parsing
│   ├── ConfigParser.hpp
│   ├── ConfigParser_*.cpp     # Configuration parser implementation
│   ├── ServerConfig2.hpp      # Server configuration structures
│   └── ServerConfig2.cpp
│
├── Requests/                  # Core server functionality
│   ├── server.hpp
│   ├── server.cpp             # Main server logic
│   ├── startsetup.cpp         # Server initialization
│   ├── handleReadEvent.cpp    # Request reading
│   ├── handleWriteEvent.cpp   # Response writing
│   ├── utils.cpp              # Utility functions
│   └── utilsReadEvent.cpp     # Reading utilities
│
├── RequestHandler/            # HTTP request processing
│   ├── RequestHandler.hpp
│   ├── RequestHandler.cpp     # Request parsing and response generation
│   └── RequestHandlerExtra.cpp # Additional request handling
│
└── www/                       # Web content directory
    ├── index.html             # Default homepage
    ├── css/                   # Stylesheets
    ├── js/                    # JavaScript files
    ├── error/                 # Error pages
    ├── upload/                # Upload directory
    ├── script/                # CGI scripts (PHP)
    └── scriptpy/              # CGI scripts (Python)
```

## 🧪 Testing

### Manual Testing
1. **Static File Serving**:
   ```bash
   curl http://localhost:8080/index.html
   ```

2. **Directory Listing**:
   ```bash
   curl http://localhost:8080/upload/
   ```

3. **File Upload**:
   ```bash
   curl -X POST http://localhost:8080/upload -F "file=@test.txt"
   ```

4. **CGI Execution**:
   ```bash
   curl http://localhost:8080/script/test.php
   ```

5. **Error Handling**:
   ```bash
   curl http://localhost:8080/nonexistent
   ```

### Automated Testing
Use tools like siege, ab (Apache Bench), or wrk for load testing:
```bash
# Siege test
siege -c 10 -r 100 http://localhost:8080/

# Apache Bench test
ab -n 1000 -c 10 http://localhost:8080/
```

## 🔧 Technical Details

### HTTP Methods Supported
- **GET**: Retrieve resources
- **POST**: Submit data, file uploads
- **DELETE**: Remove resources

### HTTP Status Codes
- **200**: OK
- **301/302/307**: Redirections
- **400**: Bad Request
- **403**: Forbidden
- **404**: Not Found
- **405**: Method Not Allowed
- **413**: Payload Too Large
- **500**: Internal Server Error
- **508**: Loop Detected

### CGI Implementation
- Supports PHP and Python scripts
- Environment variables passed to CGI processes
- Standard input/output redirection
- Timeout handling for CGI execution

### Performance Features
- Non-blocking I/O using `poll()`
- Efficient memory management
- Configurable connection limits
- Request size validation

## 🤝 Contributing

This is a 42 School project. If you're a 42 student working on webserv:

1. Understand the HTTP/1.1 specification
2. Test extensively with different browsers and tools
3. Handle edge cases properly
4. Ensure compliance with C++98 standard
5. Test memory management (no leaks)
