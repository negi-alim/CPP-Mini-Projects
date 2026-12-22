
#include<iostream>
#include<string.h>
using namespace std;

// Shifts the elements of an integer array one position to the left.
void shift_i(int numbers[250],int position){
	for(int i=position;numbers[i]!=NULL;i++){
		numbers[i]=numbers[i+1];
	}
}

// Shifts the elements of a character array one position to the left.
void shift_ch(char expression[250],int position){
	for(int i=position;expression[i]!=NULL;i++){
		expression[i]=expression[i+1];
	}
}

// Performs arithmetic operations on the expression according to operator precedence.
void operations(char expression[250],int numbers[250],int start,int end){
	int i=start;
	if(expression[start]=='+'){
		shift_ch(expression,i);
		shift_i(numbers,i);
		i=start;
		end--;
	}
	if(expression[start]=='-'){
		numbers[i+1]=0-numbers[i+1];
		shift_ch(expression,i);
		shift_i(numbers,i);
		i=start;
		end--;
	}
	for(;i<end;i++){
		if(expression[i]=='*' || expression[i]=='/'){
			if(expression[i]=='*'){
				numbers[i-1]=numbers[i-1]*numbers[i+1];
				shift_i(numbers,i);
				shift_i(numbers,i);
				shift_ch(expression,i);
				shift_ch(expression,i);
				i=start;
				end=end-2;
			}
			if(expression[i]=='/'){
				numbers[i-1]=numbers[i-1]/numbers[i+1];
				shift_ch(expression,i);
				shift_ch(expression,i);
				shift_i(numbers,i);
				shift_i(numbers,i);
				i=start;
				end=end-2;
			}	
		}
	}
	for(i=start;i<end;i++){
		if(expression[i]=='+' || expression[i]=='-'){
			if(expression[i]=='+'){
				numbers[i-1]=numbers[i-1]+numbers[i+1];
				shift_ch(expression,i);
				shift_ch(expression,i);
				shift_i(numbers,i);
				shift_i(numbers,i);
				i=start;
				end=end-2;
			}
			if(expression[i]=='-'){
				numbers[i-1]=numbers[i-1]-numbers[i+1];
				shift_ch(expression,i);
				shift_ch(expression,i);
				shift_i(numbers,i);
				shift_i(numbers,i);
				i=start;
				end=end-2;
			}	
		}
	}
	
}

// Manages opening and closing parentheses using a stack.
class stack{
	private:
		int openTop=-1,closeTop=-1;
	public:
		char openingStack[100];
		char closingStack[100];
		
		// Pushes an opening parenthesis onto the stack.
		void push(){
			openTop++;
			openingStack[openTop]='(';
		}
		
		// Removes an opening parenthesis or records an unmatched closing parenthesis.
		void pop(){
			if(openTop==-1){
				closeTop++;
				closingStack[closeTop]=')';
			}
			else{
				openTop--;
			}
		}
		
		// Returns the current position of the opening-parenthesis stack.
		int top_returner(){
			int position;
			position=openTop;
			return position;
		}
		
		// Returns the current position of the unmatched closing-parenthesis stack.
		int top2_returner(){
			int position;
			position=closeTop;
			return position;
		}
};

class calculator{
	private:
		int openingCount,closingCount;//Counts unmatched opening and closing parentheses.
	public:
		int parenthesesChecked=0,variablesAssigned=0,errorFlag=0;
		char expression[250],variableList[150];
		int numberValues[250],temporaryNumbers[100];
		stack parenthesisStack;
		
		// Checks whether all opening and closing parentheses are correctly matched.
		void paranthesis_check(){
			parenthesesChecked=1;
			for(int i=0;expression[i]!=NULL;i++){
				if(expression[i]=='('){
					parenthesisStack.push();
				}
			}
			for(int i=0;expression[i]!=NULL;i++){
				if(expression[i]==')'){
					parenthesisStack.pop();
				}
			}
			openingCount=parenthesisStack.top_returner();
			closingCount=parenthesisStack.top2_returner();
			
			if(openingCount!=-1){
				int count;
				for(count=0;count<openingCount+1;count++){
				}
				cout<<"\nThere are "<<count<<" unmatched opening parentheses '('.";
			}
			if(closingCount!=-1){
				int count;
				for(count=0;count<closingCount+1;count++){
				}
				cout<<"\nThere are "<<count<<" unmatched closing parentheses ')'.";
			}
			if(openingCount==-1 && closingCount==-1){
				cout<<"\nThe parentheses are correctly balanced.";
			}
			else
				errorFlag=1;
		}
		
		// Identifies unique variables and requests a numeric value for each one.
		void num_geter(){
			variablesAssigned=1;
			strcpy(variableList,expression);
			int index;
			for(index=0;expression[index]!=NULL;index++){
				numberValues[index]=expression[index];
			}
			numberValues[index]='\0';
			
			for(int i=0;expression[i]!=NULL;i++){
				if(expression[i]<97 || expression[i]>122){
					variableList[i]=' ';
				}
				else {
					for(int j=0;expression[j]!=NULL;j++){
						if(variableList[i]==variableList[j] && i!=j){
							variableList[j]=' ';
						}
					}	
				}
			}
			
			for(int i=0;variableList[i]!=NULL;i++){
				if(variableList[i]!=' '){
					cout<<"\nEnter the value of "<<variableList[i]<<": ";
					cin>>numberValues[i];
					for(int j=0;numberValues[j]!=NULL;j++){
						if(variableList[i]==numberValues[j]){
							numberValues[j]=numberValues[i];
						}
					}
				}	
			}
		}
		
		// Evaluates the expression by processing its parenthesized parts and arithmetic operators.
		void solve(){
			int start,end;
			
			cout<<"\nExpression evaluation:\n";
			for(int i=0;numberValues[i]!=NULL;i++){
				if(expression[i]=='('|| expression[i]==')'|| expression[i]=='+'|| expression[i]=='-'|| expression[i]=='*'|| expression[i]=='/')
					printf("%c",expression[i]);
				else
					printf("%d",numberValues[i]);
			}
			
			while(numberValues[1]!=NULL){
				for(start=(strlen(expression)-1);numberValues[start]!='('&& start>0;start--){}
				
				if(numberValues[start]=='('){
					if(numberValues[start+1]=='*'|| numberValues[start+1]=='/'){
						cout<<"\nSyntax error: An arithmetic operator cannot immediately follow an opening parenthesis.";
						break;
					}
					shift_i(numberValues,start);
					shift_ch(expression,start);
				}
				
				for(end=start;numberValues[end]!=')'&& numberValues[end]!=NULL;end++){}
				
				if(numberValues[end]==')'){
					if(numberValues[end-1]=='*'|| numberValues[end-1]=='/' || numberValues[end-1]=='-' || numberValues[end-1]=='+'){
						cout<<"\nSyntax error: An arithmetic operator cannot immediately precede a closing parenthesis.";
						break;
					}
					shift_ch(expression,end);
					shift_i(numberValues,end);
				}
				
				operations(expression,numberValues,start,end);
				
				cout<<"\n";
				for(int i=0;numberValues[i]!=NULL;i++){
					if(expression[i]=='('|| expression[i]==')'|| expression[i]=='+'|| expression[i]=='-'|| expression[i]=='*'|| expression[i]=='/')
						printf("%c",expression[i]);
					else
						printf("%d",numberValues[i]);
				}
			}	
		}	
};

int main(){
	int option;
	
	cout<<"Enter an algebraic expression containing lowercase variables (a-z).\n";
	cout<<"Supported operators: +, -, *, / and parentheses.\n";
	cout<<"Expression: ";
	
	calculator obj1;
	cin>>obj1.expression;
	
	cout<<"\nAvailable options:\n";
	cout<<"1) Check the arrangement of parentheses\n";
	cout<<"2) Enter numeric values for the variables\n";
	cout<<"3) Evaluate the expression\n";
	
	while(1){
		cout<<"\nEnter the option you want to perform: ";
		cin>>option;
		
		if(option==1){
			obj1.paranthesis_check();
		}
		if(option==2)
			obj1.num_geter();
		if(option==3){
			if(obj1.errorFlag==1){
				cout<<"\nThe parentheses are not correctly balanced. Expression evaluation cannot be performed!";
				break;
			}
			else if(obj1.parenthesesChecked==1 && obj1.variablesAssigned==1){
				obj1.solve();
				break;
			}
			else 
				cout<<"\nPlease complete both option 1 (parentheses check) and option 2 (variable assignment) before evaluating the expression.";
		}
	}
	
}
