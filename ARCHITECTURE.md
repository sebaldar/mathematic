# Architecture

## Overview

The system is a **general-purpose mathematical engine** designed to evaluate expressions and solve systems of non‑linear equations. Its architecture originates from real industrial use cases, specifically the **simulation and dimensioning of chemical process plants** (e.g. distillation units), and has since evolved into a portable computation core deployable in native, server, and WebAssembly environments.

At its core, the engine transforms a **process description** into a **computational graph**, where:

* **Nodes** represent physical components or logical computation units
* **Edges** represent connections (streams, constraints, shared variables)
* **Equations** encode mass, energy, or custom balance relations

The same architecture is reused unchanged across all targets.

---

## High-Level Flow

```
XML / Text Input
        ↓
   Parser / Formatter
        ↓
  Graph Construction
 (Nodes & Edges)
        ↓
 Expression Interpreter
        ↓
 Non‑Linear Solver
        ↓
   Results & Logs
```

---

## Core Concepts

### Variables (`Variabile`)

`Variabile` represents a scalar unknown with optional constraints:

* Current value
* Min / Max bounds
* Fixed or free state
* Normalization utilities

Variables are shared across equations and graph edges, enabling implicit coupling between components.

---

### Functions (`Funzione`)

`Funzione` is an abstract interface representing a scalar equation:

* `eval()` is virtual and defines the numerical expression
* Callable via `operator()`

Two main categories coexist transparently:

1. **Compiled functions** (C++ subclasses)
2. **Interpreted functions**, parsed and executed at runtime

This allows mixing high‑performance native code with dynamically defined equations.

---

### Interpreted Functions (`$EXT_FUNZ`)

`$EXT_FUNZ` bridges the equation solver with the expression interpreter:

* Wraps a `TINTERPRETE` instance
* Compiles source code on demand
* Supports variable callbacks and command hooks

This mechanism enables:

* Runtime equation definition
* External variable binding
* Deterministic re‑execution and recompilation control

The unconventional naming (`$EXT_FUNZ`) is intentional, used to visually isolate complexity‑heavy components.

---

### Interpreter (`TINTERPRETE`)

The interpreter:

* Parses mathematical expressions
* Builds an internal execution tree (`ITRNode`)
* Resolves variables and functions via callbacks
* Executes expressions deterministically

The `T` prefix follows historical Borland C++ conventions and clearly distinguishes framework‑level classes.

---

## Graph Model

### Nodes

Each node represents a **process component** (e.g. column, exchanger, valve):

* Owns a set of variables
* Owns one or more equilibrium equations
* Encapsulates local behavior

### Edges

Edges represent **connections** between components:

* Shared variables (temperature, pressure, flow, etc.)
* Implicit constraints across nodes

The resulting structure is a **directed computational graph**.

---

## Solver Layer

The solver operates on:

* A vector of variables
* A vector of functions

It iteratively evaluates the system until convergence, respecting:

* Variable bounds
* Fixed variables
* Numerical tolerances

The solver is agnostic of the equation origin (compiled vs interpreted).

---

## Input Formats

### XML (Industrial Mode)

Originally, the engine consumed XML automatically generated from **AutoCAD P&ID diagrams**, where:

* Components → nodes
* Lines → edges
* Annotations → equations and limits

This enabled full plant dimensioning directly from engineering drawings.

### Text / CGI / WASM

The same engine now supports:

* CLI execution
* CGI services
* WebAssembly browser execution

Without architectural changes.

---

## WebAssembly Layer

In WASM builds:

* The core engine is compiled unchanged
* `System` is wrapped by a lightweight WASM adapter
* Logs and results are serialized as HTML fragments

The browser acts purely as a UI and visualization layer.

---

## Architectural Strengths

* Proven industrial origin
* Clear separation of concerns
* Deterministic execution
* Interpreted + compiled equation coexistence
* Graph‑based modeling
* Single codebase, multiple targets

---

## Design Philosophy

* Engineering correctness over syntactic convenience
* Explicit abstractions to manage complexity
* Long‑term maintainability over fashion
* Tooling adapted to the problem, not vice versa
