# Exam of Programming in C/C++ (2nd year - Bachelor's) - 20/07/2026

Exam project for the Programming course (Bachelor's Degree in Computer Science, UniMoRe). The program models an urban road network as a weighted, undirected graph using adjacency lists in C++.

> **Note on the exam prompt:** The original exam assignment PDF/text is not included in this repository, as distributing it is not permitted by the professor.

## AI Usage & Exam Methodology

This exam was developed **primarily with the assistance of AI (Gemini Pro)**, in full compliance with the official exam rules.

* **Exam regulations:** AI tools were permitted provided that all submitted code was completely correct and strictly aligned with the course syllabus.
* **Verification policy:** Any discrepancy, bug, or use of constructs not covered in class triggered an extra oral exam. A single error or unexplained line of code would result in the exam being voided.
* **Workflow & outcome:** At every commit, I manually reviewed every line across all files, verified compliance with the syllabus, and modified the code where needed. Because everything was accurate and clean, I was **exempted from the extra oral exam and awarded a 30/30 directly**.

## Project Structure

- `compito.cc` — Input file parsing, terminal interface, and graph analysis functions.
- `grafo.h` / `grafo.cc` — Adjacency-list graph library (provided as exam base).
- `tipo.h` / `tipo.cc` — Definition of the `tipo` struct associated with each node (`descrizione`).
- `luoghi.txt` / `collegamenti.txt` — Sample input files containing nodes (locations) and weighted edges (travel times).
- `Makefile` — Build automation with `g++ -Wall -g`.
- `Doxyfile` — Configuration for generating HTML documentation with Doxygen.

## Implemented Features

1. **Loading and Display (`creaNodi`, `stampa`)**: reads nodes from `luoghi.txt`, loads weighted edges from `collegamenti.txt` with index validation, and prints the network.
2. **Node Degree (`grado_luogo`)**: computes the number of direct connections for a given location.
3. **Average Travel Time (`media_collegamenti`)**: computes the arithmetic mean of edge weights adjacent to a given location.
4. **Two-Edge Paths (`percorsi_due_archi`)**: finds and prints all paths of exactly two edges between a starting and a destination location, showing the intermediate node and total travel time.

## Build & Run

```bash
make
./compito
```