# History / Background

This project originated more than two decades ago in an **industrial engineering context**, not as an academic exercise or a hobby project.

At the time, the author was **Head of Engineering** in a major plant engineering company specializing in **chemical and process plants**, including **distillation units**.

## Industrial Motivation

The core problem was concrete and recurring:

* Process plants are described through **P&ID diagrams** and process schematics
* Each component (columns, exchangers, valves, lines) implies:

  * Mass balance equations
  * Energy balance equations
  * Physical constraints (pressure, temperature, flow)
* Manual dimensioning and validation of these systems is error-prone and time-consuming

The goal was to create a **computational engine** able to:

1. Derive a mathematical model directly from engineering drawings
2. Build a dependency graph of components and connections
3. Solve the resulting **system of non-linear equations** deterministically

## From Drawings to Mathematics

Using AutoCAD-based workflows, process diagrams were converted automatically into **XML descriptions**, where:

* Components became **nodes**
* Connections became **edges**
* Annotations defined equations, limits, and initial conditions

This XML was fed into the engine, which:

* Built a computational graph
* Associated equations and variables to each node
* Solved the full system to support **plant dimensioning and verification**

## Evolution

Over time, the engine evolved beyond its original industrial deployment:

* Separation of interpreter, solver, and system layers
* Support for both compiled and interpreted equations
* Increased portability and abstraction

Today, the same core engine:

* Runs natively in C++
* Operates as a CGI service
* Executes directly in the browser via **WebAssembly**, unchanged

The design reflects its origins: **engineering-driven, deterministic, and built to solve real problems** rather than to showcase frameworks or trends.
