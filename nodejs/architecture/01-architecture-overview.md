---
title: "Architectural Overview of Node Js"
description: "Introductory note on Node.js runtime architecture, covering the execution flow across the JS layer, C++ bindings, V8, libuv, native dependencies, and the OS kernel"
date: 2026-12-06
tags: [nodejs-internals, v8, libuv]
status: in-progress
order: 1
---


## What is Node.js ?

**Node.js** is an open-source, cross-platform JavaScript runtime environment built on Google Chrome’s V8 engine that provides an asynchronous, event-driven, non-blocking I/O platform for building scalable network applications. Architecturally, it is characterized by a **single-threaded JavaScript execution model** that is decoupled from a **multi-threaded operating system and C/C++ subsystem layer**, mediated by an event loop and a thread pool.

## Execution Process

Execution begins with the **Application and Standard Library** layer where the javascript/typescript is executed synchronously. When the application requests an asynchronous operation (for example: fs.readFile), the request crosses the boundary from JavaScript environment into native code via the **Node.Js C++ Bindings**. Then the bindings route to the request to the **Core Native Dependencies**. **libuv** takes the control. **libuv** passes the requests to **Operating System Kernel**: (two cases arises)

1. *Non-Blocking*: libuv passes the request to OS Kernel to monitor socket or file descriptor.
2. *Blocking*: libuv delegates the task to its internal thread pool or uses **Specialized C/C++ Libraries**.

While the OS or Background threads process the I/O, the main JavaScript thread continues executing other synchronous code. After background task completion, libuv signals the event loop. The event loop retrives the completed result, passes it back through the C++ Bindings and pushes the callback onto the V8 call stack for execution in the Application layer.

![alt text](../assets/01-architecture-of-node.png)

### Application and Standard Library (JavaScript/TypeScript)

It consists of user-authored application code and Node.Js's built-in core modules.
It represents the API layer where developers are working for the application that includes ECMAScript primitives and Node.js standard library modules (example, node:http, node:fs, node:path). The standard library is written in JavaScript and is compiled directly into the Node.js binary. node: modules are loaded ahead of any third-party packages.

### Node.js C++ Bindings

It connects the JavaScript execution environment to underlying C/C++ native dependencies. JavaScript cannot natively call C++ functions or interact with system memory directly. The bindings act as the bridge, translating JavaScript structures and function call into C++ equivalents and vice-versa. Earlier they were written direclty against V8 and libuv internals but Node.js recommends using Node-API and node-addon-api C++ wrapper.

### Core Native Dependencies

These dependencies provides the fundamental C/C++ libraries required to run the Node.js runtime. This layer is the Engine of the Node.js it consists of three primary components:

#### i) V8 Engine

It is the Google's open-source, high-performance JavaScript and WebAssembly engine, written in C++. V8 is the actual javaScript engine that compiles js into native machine code using Just-In-Time (JIT) compilation. It manages the js call stack, handles object allocation and perform garbage collection. It only knows ECMAScript (but completely blind to  OS and I/O). It has no concepts of the file-system, network-sockets, timers.

#### ii) libuv

It is Multiplatform C library that provides asynchronous I/O and event loop capabilities. It is the orchestrator of the async model. It implements the **Event Loop**.

Event Loop is a mechanism that continually checks for completed I/O operations and executes their associated callbacks. It also provides **Thread Pool** to offload heavy blocking operations that the OS cannot handle asynchronously.

**libuv** provides a unifies, POSIX-like API across Windows, Linux and macOS that allows to write platform-independent programs.

#### iii) Specialized C/C++ Libraries

These are the external C/C++ libraries integrated into The Node.js binary to handle specific computational domains.
some examples:

* **OpenSSL**: for cryptography and TLS/SSL protocols
* **zlib**: for compression and decompression
* **llhttp**: lightweight HTTP parser written in C.

### Operating System Kernel

OS Kernel is the core interface between the Node.js runtime and the computer's hardware. It manages system resources, memory and hardware. **libuv** communicates with kernel using non-blocking system calls.

libuv utilizes advances event notification mechanism provided by the OS kernel:

* **Linux**: `epoll`
* **macOS/BSD**: `kqueue`
* **Windows**: `IOCP`

### References

1. <https://nodejs.org/learn/getting-started/introduction-to-nodejs>
2. <https://nodejs.org/api>
3. <https://nodejs.org/api/addons.html>
4. <https://v8.dev/docs>
5. <https://docs.libuv.org/en/v1.x/design.html>
6. <https://nodejs.org/learn/getting-started/the-v8-javascript-engine>
