
#include<iostream>
#include<vector>
#include<string.h>
#include<cstdlib>
#include<time.h>
using namespace std;

class hanoi {
	private:
		int diskCount;
		vector<int> pegA, pegB, pegC;

	public:
		hanoi(int diskCount);
		void showC();
		void AtoC();
};

// Initializes the Tower of Hanoi game and places all disks on peg A.
hanoi::hanoi(int diskCount) {
	cout << "========================================\n";
	cout << "       TOWER OF HANOI SIMULATION\n";
	cout << "========================================\n";
	cout << "This program simulates a randomized Tower of Hanoi game.\n";
	cout << "Disks are moved randomly between the three pegs until\n";
	cout << "all disks are successfully transferred to peg C.\n\n";

	int isCompleted = 0;
	this->diskCount = diskCount;

	for (int diskNumber = 1; diskNumber <= diskCount; diskNumber++) {
		pegA.push_back(diskNumber);
	}

	cout << "Number of disks: " << diskCount << endl;
	cout << "Initial configuration: All disks are placed on peg A.\n";
}

// Displays the disks currently stored on peg C.
void hanoi::showC() {
	cout << "\n\n========================================\n";
	cout << "          FINAL CONFIGURATION\n";
	cout << "========================================\n";

	cout << "Disks on peg C: ";

	for (int index = 0; index < diskCount; index++) {
		cout << pegC[index] << " ";
	}

	cout << "\nAll disks have been transferred to peg C.\n";
}

// Checks whether all disks on peg C are arranged in the expected order.
int check(vector<int> peg, int diskCount) {
	int expectedDisk, index;

	for (expectedDisk = 1, index = 0;
	     expectedDisk <= diskCount;
	     expectedDisk++, index++) {

		if (peg[index] != expectedDisk) {
			break;
		}
	}

	if (index == diskCount) {
		return 1;
	}

	return 0;
}

// Randomly moves disks between the three pegs until peg C contains
// all disks in the expected order.
void hanoi::AtoC() {
	srand(time(0));

	char sourcePeg, destinationPeg, push, pop;
	int isCompleted = 0, diskNumber;

	cout << "\nStarting random disk movements...\n";
	cout << "----------------------------------------\n";

	while (isCompleted == 0) {

		// Select a non-empty peg and remove its top disk.
		while (1) {
			sourcePeg = rand() % 3 + 97;

			if (sourcePeg == 'a') {
				if (pegA.size() != 0) {
					pop = 'a';
					diskNumber = pegA[pegA.size() - 1];
					pegA.pop_back();
					break;
				}
			}

			if (sourcePeg == 'b') {
				if (pegB.size() != 0) {
					pop = 'b';
					diskNumber = pegB[pegB.size() - 1];
					pegB.pop_back();
					break;
				}
			}

			if (sourcePeg == 'c') {
				if (pegC.size() != 0) {
					pop = 'c';
					diskNumber = pegC[pegC.size() - 1];
					pegC.pop_back();
					break;
				}
			}
		}

		// Select a different peg that has available capacity.
		while (1) {
			destinationPeg = rand() % 3 + 97;

			if (destinationPeg != sourcePeg) {
				if (destinationPeg == 'a') {
					if (pegA.size() != diskCount) {
						push = 'a';
						pegA.push_back(diskNumber);
						break;
					}
				}

				if (destinationPeg == 'b') {
					if (pegB.size() != diskCount) {
						push = 'b';
						pegB.push_back(diskNumber);
						break;
					}
				}

				if (destinationPeg == 'c') {
					if (pegC.size() != diskCount) {
						push = 'c';
						pegC.push_back(diskNumber);
						break;
					}
				}
			}
		}

		// Display the disk movement.
		cout << "\nDisk " << diskNumber << ": Peg "
		     << pop << " -> Peg " << push;

		// Check whether peg C contains all disks in the correct order.
		if (pegC.size() == diskCount) {
			isCompleted = check(pegC, diskCount);
		}
	}

	cout << "\n\n----------------------------------------\n";
	cout << "Target configuration successfully reached!\n";
}

// Main function: creates and runs the Tower of Hanoi simulation.
int main() {
	hanoi game(3);
	game.AtoC();
	game.showC();
}
