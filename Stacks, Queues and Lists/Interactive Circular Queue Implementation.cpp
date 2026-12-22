#include<iostream>
#include<limits>
using namespace std;

class queue{
	private:
		int front=0, rear=0;

	public:
		char elements[5];

		// Insert a character at the rear of the queue
		void push(char value){
			if((rear+1)%5==front){
				cout<<"\nError: The queue is full. Cannot insert '" 
				    << value << "'.\n";
			}
			else{
				rear=(rear+1)%5;
				elements[rear]=value;
				cout<<"\nCharacter '" << value 
				    << "' was successfully added to the queue.\n";
			}
		}

		// Remove the character at the front of the queue
		void pop(){
			if(front==rear){
				cout<<"\nError: The queue is empty. There is no character to remove.\n";
			}
			else{
				front=(front+1)%5;
				cout<<"\nCharacter '" << elements[front] 
				    << "' was successfully removed from the queue.\n";
			}
		}

		// Display all characters currently stored in the queue
		void display(){
			if(front==rear){
				cout<<"\nThe queue is currently empty.\n";
			}
			else{
				cout<<"\nCurrent queue contents (Front to Rear): ";

				int i=(front+1)%5;

				while(true){
					cout<<elements[i]<<" ";

					if(i==rear)
						break;

					i=(i+1)%5;
				}

				cout<<"\n";
			}
		}
};

int main(){
	queue obj1;
	int choice;
	char value;

	do{
		cout<<"\n========== CIRCULAR QUEUE MENU ==========\n";
		cout<<"1. Insert a character into the queue\n";
		cout<<"2. Remove a character from the queue\n";
		cout<<"3. Display the queue contents\n";
		cout<<"4. Exit\n";
		cout<<"=========================================\n";
		cout<<"Enter your choice: ";

		if(!(cin>>choice)){
			cout<<"\nInvalid input! Please enter a number between 1 and 4.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			continue;
		}

		switch(choice){
			case 1:
				cout<<"Enter a character to insert: ";
				cin>>value;
				obj1.push(value);
				break;

			case 2:
				obj1.pop();
				break;

			case 3:
				obj1.display();
				break;

			case 4:
				cout<<"\nProgram terminated. Thank you!\n";
				break;

			default:
				cout<<"\nInvalid choice! Please select a number between 1 and 4.\n";
		}

	}while(choice!=4);

	return 0;
}