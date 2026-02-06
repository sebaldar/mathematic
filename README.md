# Math WASM Engine

A **portable mathematical computation engine** written in C++ and compiled to **WebAssembly**, designed to evaluate expressions and solve systems of non‑linear equations directly in the browser.

The same core engine is reused unchanged across native, server-side, and web environments.

---

## Features

* Runtime evaluation of mathematical expressions
* Support for systems of non‑linear equations
* Native C++ performance, compiled to WebAssembly
* Unified engine for CLI, CGI, and browser execution
* Interpreted and compiled functions handled transparently
* Deterministic numerical behavior across platforms

---

## Project Structure

```
.
├── math/                # C++ core engine
├── public/
│   └── wasm/            # Generated .js and .wasm artifacts
├── ARCHITECTURE.md
├── Makefile
└── README.md
```

The `public/` directory is intended to be published as-is and contains the WebAssembly runtime files and JavaScript glue code.

---

## WebAssembly Build

The project is compiled using **Emscripten**.

Key characteristics of the build:

* Embind bindings enabled (`--bind`)
* Exceptions supported
* Dynamic memory growth enabled
* Same source code as native builds

The generated output:

* `math.js`
* `math.wasm`

is placed in:

```
public/wasm/
```

---

## Live Demo

The WebAssembly version is deployed at:

**[https://math.baldoweb.it/wasm](https://math.baldoweb.it/wasm)**

---

## Industrial Origins and Use Case

This engine was originally developed in an **industrial process‑engineering context**, while serving as head of engineering for a company specialized in **distillation plants**.

Process flow diagrams and **P&ID drawings** (produced with AutoCAD) provided the primary input model:

* **Components** in the process diagram were mapped to *nodes* in a computational graph
* **Process lines** became *edges*, carrying shared physical quantities (e.g. temperature, pressure, flow)
* Each component was associated with its own **mass and energy balance equations**
* Variables could belong to nodes, edges, or both

From the drawings, an intermediate **XML description** was automatically generated. This XML was then consumed by the engine to:

1. Build the process graph
2. Attach variables and equations to nodes and edges
3. Assemble a global system of **non‑linear equations**
4. Solve the system deterministically
5. Enable **plant sizing and verification**

The same architecture now powers the WebAssembly version, demonstrating that a solver originally designed for large‑scale industrial engineering can run unchanged inside a browser.

---

## Design Philosophy

* Mathematical correctness first
* Clear separation between model, solver, and execution
* Graph‑based representation of physical systems
* Runtime‑defined equations with deterministic evaluation
* No platform‑specific logic in the core engine
* Explicit abstractions to control complexity

For architectural details, see **ARCHITECTURE.md**.

---

## License

Private project — all rights reserved.
