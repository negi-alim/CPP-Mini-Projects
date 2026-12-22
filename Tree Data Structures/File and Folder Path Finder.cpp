
#include<iostream>
#include<string.h>
using namespace std;

class Node{
    public:
    Node(string value,Node*lchi,Node*rsi):lch(lchi),rs(rsi),v(value){
    }

    string v;
    Node*lch; // Pointer to the first child
    Node*rs;  // Pointer to the next sibling
    Node*p=NULL; // Pointer to the parent node
};

struct STR{
    string str;
};

bool found = false;

// Assigns the parent pointer to each node in the tree
void parentp(Node*parent,Node*child){
    if(child!=NULL){
        child->p=parent;
        parentp(parent,child->rs);
        parent=child;
        parentp(parent,parent->lch);
    }
}

// Displays the directory structure using indentation
void display(Node*node,int level=0){
    while(node!=NULL){
        for(int i=0;i<level;i++){
            cout<<"    ";
        }

        cout<<"|-- "<<node->v<<endl;

        display(node->lch,level+1);
        node=node->rs;
    }
}

// Displays the path from the root to the selected node
void show(STR a[20],int i){
    for(int j=i;j>=0;j--){
        cout<<a[j].str<<"/";
    }
}

// Saves and displays the address (path) of the selected node
int save_a(Node*node){ // Save the node's address
    STR a[20];
    int i=0;
    if(node!=NULL){
        a[i].str=node->v;
        i++;
        save_a(node->p);
    }
    show(a,i-1);
}

// Searches the tree for a node with the specified name
void find(Node*node,string value){
    Node*here=node;
    Node*flag;
    if(node!=NULL){
        if(value==here->v){
            flag=here;
            found=true;
            cout<<"\nFound! The requested file/folder is located at:\n";
            save_a(flag);
            cout<<endl;
        }
        find(node->lch,value);
        find(node->rs,value);
    }
}

int main(){
    Node*first;
    string value;

    first=new Node("A"
                    ,new Node(
                        "document"
                        ,new Node(
                            "hana"
                            ,NULL
                            ,new Node
                                ("usc"
                                ,new Node(
                                    "tamrin.cpp"
                                    ,NULL
                                    ,new Node(
                                        "math.pdf",
                                        NULL,
                                        NULL)
                                    )
                                ,NULL)
                        )
                        ,new Node(
                            "music"
                            ,NULL
                            ,new Node(
                                "1.txt"
                                ,NULL
                                ,new Node("decstop",NULL,NULL)
                                )
                        )
                    )
                ,NULL);

    // Display the available directory structure
    cout<<"========== FILE DIRECTORY ==========\n\n";
    cout<<"A\n";
    display(first->lch);
    cout<<"====================================\n";

    // Get the file or folder name from the user
    cout<<"\nEnter the name of the file or folder you want to search for: ";
    cin>>value;

    parentp(NULL,first);

    // Search for the requested node
    cout<<"\nSearching the directory...\n";
    find(first,value);

    // Display a message if the requested node does not exist
    if(!found){
        cout<<"\nSorry! The requested file or folder was not found in the directory.\n";
    }
}
