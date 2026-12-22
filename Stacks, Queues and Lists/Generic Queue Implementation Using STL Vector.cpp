#include<iostream>
#include<vector>
#include<limits>
using namespace std;

template <class T> class queue1{
	private:
		vector<T> elements;

	public:
		// Insert a new element at the rear of the queue
		void push(T value){
			elements.push_back(value);
			cout<<"\nSuccess: Element "<<value<<" was added to the queue.\n";
		}

		// Remove and return the oldest element in the queue
		T pop(){
			if(elements.size()!=0){
				T removedValue=elements[0];

				for(int index=0;index+1<elements.size();index++){
					elements[index]=elements[index+1];
				}

				elements.pop_back();
				return removedValue;
			}
			else{
				cout<<"\nError: The queue is empty. No element is available for removal.\n";
				return T();
			}
		}

		// Display all elements currently stored in the queue
		void show(){
			if(elements.size()!=0){
				cout<<"\nCurrent queue contents (Front -> Rear): ";

				for(int index=0;index<elements.size();index++){
					cout<<elements[index]<<" ";
				}

				cout<<"\n";
			}
			else{
				cout<<"\nThe queue is empty. There are no elements to display.\n";
			}
		}
};

int main(){
	queue1<int> obj1;
	int choice, value;

	do{
		cout<<"\n========== QUEUE MENU ==========\n";
		cout<<"1. Insert an element into the queue\n";
		cout<<"2. Remove the first element from the queue\n";
		cout<<"3. Display queue contents\n";
		cout<<"4. Exit\n";
		cout<<"================================\n";
		cout<<"Enter your choice (1-4): ";

		if(!(cin>>choice)){
			cout<<"\nInvalid input! Please enter a number.\n";
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(),'\n');
			continue;
		}

		switch(choice){
			case 1:
				cout<<"\nEnter an integer to insert: ";
				if(cin>>value){
					obj1.push(value);
				}
				else{
					cout<<"\nInvalid input! Please enter an integer.\n";
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(),'\n');
				}
				break;

			case 2:
				cout<<"\n";
				cout<<"Removed element: "<<obj1.pop()<<"\n";
				break;

			case 3:
				obj1.show();
				break;

			case 4:
				cout<<"\nProgram terminated. Thank you!\n";
				break;

			default:
				cout<<"\nInvalid choice! Please select an option from 1 to 4.\n";
		}

	}while(choice!=4);

	return 0;
}