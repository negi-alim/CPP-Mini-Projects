# Stacks, Queues and Lists

This folder contains C++ programs focused on linear data structures and their practical applications. The projects demonstrate queue implementations, generic data structures, linked lists, and the use of data structures for organizing and processing information.

### Projects

**[Generic Queue Implementation Using STL Vector.cpp](./Generic%20Queue%20Implementation%20Using%20STL%20Vector.cpp)**

This program implements a generic queue using the C++ STL vector container.
It uses a class template to support different data types.
The push() function inserts elements, while pop() removes and returns the oldest element.
The show() function displays all elements in their current queue order

**[Interactive Circular Queue Implementation.cpp](./Interactive%20Circular%20Queue%20Implementation.cpp)**

This program implements an interactive circular queue using a fixed-size character array.
It allows users to insert characters, remove the oldest character, and display the current queue contents.
The circular structure enables efficient reuse of available array positions.
It also handles full and empty queue conditions and validates user menu input.

**[Phone Number Pattern Scoring and Ranking System.cpp](./Phone%20Number%20Pattern%20Scoring%20and%20Ranking%20System.cpp)**

This program reads phone numbers from an input file(phone_numbers.txt) and evaluates them based on their digit patterns.
It assigns scores to numbers containing repeated digits and consecutive ascending or descending sequences.
A linked list is used to arrange phone numbers in descending order based on their calculated scores.
Finally, the sorted phone numbers are saved to an output file(ranked_phone_numbers.txt).

**Supporting Files**

- **[phone_numbers.txt](./phone_numbers.txt)** – Input file containing the phone numbers to be evaluated.
- **[ranked_phone_numbers.txt](./ranked_phone_numbers.txt)** – Output file containing the phone numbers sorted by their calculated scores.