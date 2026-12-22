
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int main() {
    // Create a file stream object
    fstream file;

    // Open the file and write text into it
    file.open("test.txt");

    cout << "Writing data to test.txt..." << endl;

    file << "girl is here" << "\n" << "not boy";

    file.close();

    cout << "Data successfully written to the file." << endl;

    // Reopen the file to read its contents
    file.open("test.txt");

    string word;

    /* Read the file line by line
    while(getline(file,word)!=NULL){
        cout<<word<<"\n";
    }*/

    // Read and display the file content word by word
    cout << "\nReading data from test.txt:" << endl;
    cout << "--------------------------------" << endl;

    while(!file.eof()){
        file >> word;
        cout << word << " ";
    }

    cout << "\n--------------------------------" << endl;
    cout << "File reading completed." << endl;

    file.close();

    return 0;
}
