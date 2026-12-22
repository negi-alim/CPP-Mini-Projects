
#include <iostream>
#include <stdlib.h>
#include <string.h>
#include <vector>
#include <fstream>
using namespace std;

class node{
	public:
		int rankingScore;
		string phoneNumber; // Phone number
		node* next;
};

class phonenum{
	private:
		ifstream inputFile;
		ofstream outputFile;

	public:
		node* head=NULL;

		// Read phone numbers and arrange them based on their scores
		void arrange();

		// Save the arranged phone numbers into the output file
		void put();
};

// Create a new linked-list node for a phone number
node* create(string phoneNumber){
	node* newNode;
	newNode=new node;
	newNode->phoneNumber=phoneNumber;
	newNode->rankingScore=0;
	newNode->next=NULL;
	return newNode;
}

// Insert a node into the linked list according to its score
node* add(node* newNode,node* headNode){
	node* currentNode=headNode;

	if((newNode->rankingScore)>=(headNode->rankingScore)){
		newNode->next=headNode;
		return newNode;
	}

	for(;currentNode->next!=NULL;currentNode=currentNode->next){
		if((newNode->rankingScore)>=(currentNode->next->rankingScore)){
			newNode->next=currentNode->next;
			currentNode->next=newNode;
			return headNode;
		}
	}

	currentNode->next=newNode;
	newNode->next=NULL;
	return headNode;
}

// Calculate the score of a phone number based on its digit patterns
void score(node* currentNode){
	char digit;
	vector<char> repeatedDigits;
	int occurrenceCount, sequenceState=1;

	for(digit='0',occurrenceCount=0;digit<='9';digit++){
		for(int index=4;index<currentNode->phoneNumber.size();index++){
			if(currentNode->phoneNumber[index]==digit){
				occurrenceCount++;
			}
		}

		if(occurrenceCount==2){
			repeatedDigits.push_back(digit);
		}

		if(occurrenceCount==3){
			currentNode->rankingScore+=10;
		}

		if(occurrenceCount==4){
			currentNode->rankingScore+=20;
		}
	}

	for(int digitIndex=0,matchedDigit=0;digitIndex<repeatedDigits.size();digitIndex++){
		for(int index=4;index<currentNode->phoneNumber.size();index++){
			if(sequenceState==1){
				if(currentNode->phoneNumber[index]==repeatedDigits[digitIndex]){
					for(int repeatedIndex=0;repeatedIndex<repeatedDigits.size();repeatedIndex++){
						if((index+1)!=currentNode->phoneNumber.size()){
							if(currentNode->phoneNumber[index+1]==repeatedDigits[repeatedIndex]){
								sequenceState=2;
								matchedDigit=repeatedDigits[repeatedIndex];
							}
						}
					}
				}
			}

			if(sequenceState==2){
				if(currentNode->phoneNumber[index]==repeatedDigits[digitIndex]){
					if((index+1)!=currentNode->phoneNumber.size()){
						if(currentNode->phoneNumber[index+1]==matchedDigit){
							currentNode->rankingScore+=15;
						}
					}
				}
			}
		}
	}

	// Check for four consecutive ascending digits
	for(int index=4,nextIndex;index<currentNode->phoneNumber.size();index++){
		digit=currentNode->phoneNumber[index];

		if(currentNode->phoneNumber.size()-index>=4){
			for(nextIndex=index+1;nextIndex<index+4;nextIndex++){
				if(currentNode->phoneNumber[nextIndex]!=digit+1){
					break;
				}
				digit=currentNode->phoneNumber[nextIndex];
			}

			if(nextIndex==index+4){
				currentNode->rankingScore+=30;
			}
		}
	}

	// Check for four consecutive descending digits
	for(int index=4,nextIndex;index<currentNode->phoneNumber.size();index++){
		digit=currentNode->phoneNumber[index];

		if(currentNode->phoneNumber.size()-index>=4){
			for(nextIndex=index+1;nextIndex<index+4;nextIndex++){
				if(currentNode->phoneNumber[nextIndex]!=digit-1){
					break;
				}
				digit=currentNode->phoneNumber[nextIndex];
			}

			if(nextIndex==index+4){
				currentNode->rankingScore+=30;
			}
		}
	}
}

// Read phone numbers from the input file and sort them by score
void phonenum::arrange(){
	string phoneNumber;
	node* currentNode=NULL;

	inputFile.open("phone_numbers.txt");

	getline(inputFile,phoneNumber);
	head=create(phoneNumber);

	while(getline(inputFile,phoneNumber)){
		currentNode=create(phoneNumber);
		score(currentNode);
		head=add(currentNode,head);
	}

	inputFile.close();
}

// Write the sorted phone numbers to the output file
void phonenum::put(){
	outputFile.open("ranked_phone_numbers.txt");

	node* currentNode=head;

	for(;currentNode->next!=NULL;currentNode=currentNode->next){
		outputFile<<currentNode->phoneNumber<<"\n";
	}

	outputFile<<currentNode->phoneNumber<<"\n";

	outputFile.close();
}

int main(){
	phonenum phoneManager;

	cout<<"Starting phone number ranking process...\n";

	cout<<"Reading phone numbers from 'phone_numbers.txt' and calculating their scores...\n";
	phoneManager.arrange();

	cout<<"Sorting completed successfully.\n";

	cout<<"Saving ranked phone numbers to 'ranked_phone_numbers.txt'...\n";
	phoneManager.put();

	cout<<"Process completed successfully!\n";
	cout<<"Please check 'ranked_phone_numbers.txt' for the results.\n";

	return 0;
}
