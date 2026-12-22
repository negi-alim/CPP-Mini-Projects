# File Handling

This folder contains C++ programs focused on file input and output operations. The projects demonstrate writing and reading text files, storing records, checking existing data, and updating file contents.

### Projects

**[File Writing and Reading Demonstration.cpp](./File%20Writing%20and%20Reading%20Demonstration.cpp)**

This program demonstrates basic file handling operations in C++. It writes text into a file named test.txt, then reads the stored content and displays it in the console.

**Supporting File**

- **[test.txt](./test.txt)** – Text file used by the program to store and retrieve content.

**[Game Score Record Manager.cpp](./Game%20Score%20Record%20Manager.cpp)**

This program manages game score records using file handling in C++.It converts integer scores into strings and stores player names along with their scores in a text file(gamerecord.txt).It checks whether a player already has a record and updates it only if the new score is higher.New players are added to the records in descending order based on their scores.Temporary files are used to rearrange and update the records without directly modifying the original file.

**Supporting File**

- **[gamerecord.txt](./gamerecord.txt)** – Text file used to store player names and their game scores.