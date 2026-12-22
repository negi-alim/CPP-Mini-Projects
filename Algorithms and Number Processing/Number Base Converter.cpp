
#include<iostream>
#include<string.h>
using namespace std;

class change{
	public:
	
	// Converts a decimal number to the specified base.
	void Dto(int base){
		int i,powerValue,number,remainingValue;
		
		cout<<"Enter the decimal number you want to convert: ";
		cin>>number;
		
		remainingValue=number;
		
		// Calculates the number of digits required in the target base.
		for(i=1,powerValue=0;i<number;i=i*base,powerValue++){}
		
		int digits[powerValue];
		char convertedDigits[powerValue];
		
		// Extracts the digits of the number in the target base.
		for(int j=powerValue-1;j>=0;j--){
			digits[j]=remainingValue%base;
			remainingValue=remainingValue/base;
		}
		
		// Converts numeric digits into their corresponding characters.
		for(i=0;i<powerValue;i++){
			if(digits[i]>=10){
				convertedDigits[i]=digits[i]+55;
			}
			else {
				convertedDigits[i]=digits[i]+48;
			}
		}
		
		cout<<"Converted number (base "<<base<<"): ";
		for(int j=0;j<powerValue;j++)
			cout<<convertedDigits[j];
	}
	
	// Converts a number from the specified base to decimal.
	void toD(int base){
		int i,placeValue=1,decimalResult=0;
		char inputNumber[30];
		
		cout<<"Enter the number you want to convert to decimal: ";
		cin>>inputNumber;
		
		int digits[strlen(inputNumber)];
		
		// Converts each character into its corresponding numeric value.
		for(i=0;inputNumber[i]!='\0';i++){
			if('0'<=inputNumber[i] && inputNumber[i]<='9'){
				digits[i]=inputNumber[i]-48;	
			}
			else{
				digits[i]=inputNumber[i]-55;
			}
		}
		
		// Calculates the initial positional value of the first digit.
		for(i=1;i<strlen(inputNumber);i++){
			placeValue*=base;
		}
		
		// Calculates the decimal value using positional notation.
		for(i=0;i<strlen(inputNumber);i++){
			decimalResult+=digits[i]*placeValue;
			placeValue/=base;
		}
		
		cout<<"Decimal equivalent: ";
		cout<<decimalResult;
	}
};

int main(){
	change converter;
	int option,base;
	
	cout<<"Number Base Converter\n";
	cout<<"---------------------\n";
	cout<<"Choose the conversion you want to perform:\n";
	cout<<"1) Convert a number from another base to decimal\n";
	cout<<"2) Convert a decimal number to another base\n";
	cout<<"Enter your option: ";
	cin>>option;
	
	if(option==2){
		cout<<"You can choose a target base from 2 to 32.\n";
		cout<<"For example, enter 2 to convert the number to binary.\n";
		cout<<"Enter the target base: ";
		cin>>base;
		converter.Dto(base);
	}
	else if(option==1){
		cout<<"Enter the base of your input number(You can choose a target base from 2 to 32).\n";
		cout<<"For example, enter 2 if your number is binary.\n";
		cout<<"Enter the source base: ";
		cin>>base;
		converter.toD(base);
	}
}
