
#include <iostream>
#include <stdlib.h>
#include <string.h>
using namespace std;

// Converts a numeric string into an integer
int StringToInt(char scoreString[10]){
    int x;
    int i,j;

    for(i=strlen(scoreString)-1,j=1;i>=0;i--){
        scoreString[i]-=48;
        x+=scoreString[i]*j;
        j=j*10;
    }
    return x;
}

// Converts an integer into a numeric string
void IntToString(int score,char scoreString[10]){
    char temp[10];
    int i,j;

    for(i=0;score>0;i++){
        temp[i]=48+score%10;
        score/=10;
    }
    temp[i]='\0';

    for(i=strlen(temp)-1,j=0;i>=0;i--,j++){
        scoreString[j]=temp[i];
    }
    scoreString[j]='\0';
}

// Checks whether the player already has a record
// Updates the record only if the new score is higher
int replace(char playerName[10],int score,char scoreString[10]){
    int i,j,found=0,oldScore;
    char temp[50],tempName[10],oldScoreString[10];

    FILE*recordFile=fopen("gamerecord.txt","r+");
    FILE*tempFile=fopen("temp.txt","w+");

    while(fgets(temp,50,recordFile)!=NULL){
        for(i=0;temp[i]!=' ';i++){
            oldScoreString[i]=temp[i];
        }
        oldScoreString[i]='\0';
        oldScore=StringToInt(oldScoreString);

        for(j=0,i++;temp[i]!='\n';i++,j++){
            tempName[j]=temp[i];
        }
        tempName[j]='\0';

        if(strcmp(playerName,tempName)==0){
            if(oldScore<score){
                fputs(scoreString,tempFile);
                fputs(" ",tempFile);
                fputs(playerName,tempFile);
                fputs("\n",tempFile);
            }
            else
                fputs(temp,tempFile);

            found=1;
        }
        else
            fputs(temp,tempFile);
    }

    fclose(tempFile);
    fclose(recordFile);

    return found;
}

// Inserts a new player record in descending score order
void arrange(char playerName[10],int score,char scoreString[10]){
    char inserted=0;
    int i;
    char temp[50],scoreStringFromFile[10];
    int oldScore;

    FILE*recordFile=fopen("gamerecord.txt","r+");
    FILE*tempFile=fopen("temp.txt","w+");

    while(fgets(temp,50,recordFile)!=NULL){
        for(i=0;temp[i]!=' ';i++){
            scoreStringFromFile[i]=temp[i];
        }
        scoreStringFromFile[i]='\0';
        oldScore=StringToInt(scoreStringFromFile);

        if(oldScore<=score && inserted==0){
            fputs(scoreString,tempFile);
            fputs(" ",tempFile);
            fputs(playerName,tempFile);
            fputs("\n",tempFile);
            inserted=1;
        }

        fputs(temp,tempFile);
    }

    if(inserted==0){
        fputs(scoreString,tempFile);
        fputs(" ",tempFile);
        fputs(playerName,tempFile);
        fputs("\n",tempFile);
    }

    fclose(tempFile);
    fclose(recordFile);
}

// Adds a new record or updates an existing player's score
void record(char playerName[10],int score){
    FILE*tempFile=fopen("temp.txt","w+");
    char scoreString[10],temp[50];

    IntToString(score,scoreString);

    int found=replace(playerName,score,scoreString);

    if(found==0){
        arrange(playerName,score,scoreString);
    }

    FILE*recordFile=fopen("gamerecord.txt","w+");

    while(fgets(temp,50,tempFile)!=NULL){
        fputs(temp,recordFile);
    }

    fclose(recordFile);
    fclose(tempFile);
}

int main(){
    // Initialize the game record file
    cout<<"Initializing game score records..."<<endl;
    fopen("gamerecord.txt","w+");

    // Add players and register their scores
    cout<<"\nAdding player records..."<<endl;

    cout<<"Recording ali1 with score 60."<<endl;
    record("ali1",60);

    cout<<"Recording ali2 with score 23."<<endl;
    record("ali2",23);

	cout<<"Submitting a new score of 9 for ali2 (the record will only be updated if the new score is higher)."<<endl;
    record("ali2",9);

    cout<<"Recording ali3 with score 90."<<endl;
    record("ali3",90);

    // Remove the temporary file after completing the operations
    remove("temp.txt");

    cout<<"\nAll record operations completed successfully."<<endl;
    cout<<"Updated records are stored in gamerecord.txt."<<endl;
}
