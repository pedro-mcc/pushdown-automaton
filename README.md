# Pushdown Automaton
his project implements a Pushdown Automaton (Autômato com Pilha) in C to recognize context-free languages. It simulates the behavior of a theoretical machine that uses a stack to keep track of its state and memory during the processing of an input string.

How it works:

* **Stack ADT (Pilha)**: A custom stack data structure (Pilha.c/h) is implemented to serve as the automaton's auxiliary memory. It handles standard operations like push, pop, and top to manage the automaton's symbols.

* **Automaton Logic (AP)**: The core logic of the Pushdown Automaton (AP.c/h) processes the state transitions. For each read character, it checks the current state and the top of the stack to determine the next state and the corresponding stack operation.

* **File Processing**: The automaton reads its input data (such as the strings to be tested or the transition rules) dynamically from entrada.txt.

* **String Acceptance**: After consuming the entire input string, the automaton checks if it has reached an accepting state or if the stack is empty (depending on the specific acceptance criteria defined in the project).
