// LibraryManagementSystem.cpp
#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Book {
public:
    int id;
    char title[50];
    char author[50];
    bool issued;
};

void addBook() {
    Book b;
    ofstream f("library.dat", ios::binary|ios::app);
    cout<<"Book ID: "; cin>>b.id;
    cin.ignore();
    cout<<"Title: "; cin.getline(b.title,50);
    cout<<"Author: "; cin.getline(b.author,50);
    b.issued=false;
    f.write((char*)&b,sizeof(b));
    f.close();
    cout<<"Book Added!\n";
}

void displayBooks(){
    Book b;
    ifstream f("library.dat", ios::binary);
    while(f.read((char*)&b,sizeof(b))){
        cout<<"\nID: "<<b.id<<"\nTitle: "<<b.title<<"\nAuthor: "<<b.author
            <<"\nStatus: "<<(b.issued?"Issued":"Available")<<"\n";
    }
    f.close();
}

void searchBook(){
    Book b; char key[50]; bool found=false;
    cin.ignore();
    cout<<"Enter Title: "; cin.getline(key,50);
    ifstream f("library.dat",ios::binary);
    while(f.read((char*)&b,sizeof(b))){
        if(strcmp(b.title,key)==0){
            cout<<"Found!\nID:"<<b.id<<"\nAuthor:"<<b.author<<"\nStatus:"<< (b.issued?"Issued":"Available")<<"\n";
            found=true;
        }
    }
    if(!found) cout<<"Book not found\n";
    f.close();
}

void issueBook(){
    int id; Book b;
    fstream f("library.dat",ios::binary|ios::in|ios::out);
    cout<<"Enter ID: "; cin>>id;
    while(f.read((char*)&b,sizeof(b))){
        if(b.id==id){
            if(b.issued){ cout<<"Already issued\n"; break; }
            b.issued=true;
            f.seekp(-((int)sizeof(b)),ios::cur);
            f.write((char*)&b,sizeof(b));
            cout<<"Issued!\n"; break;
        }
    }
    f.close();
}

void returnBook(){
    int id; Book b;
    fstream f("library.dat",ios::binary|ios::in|ios::out);
    cout<<"Enter ID: "; cin>>id;
    while(f.read((char*)&b,sizeof(b))){
        if(b.id==id){
            b.issued=false;
            f.seekp(-((int)sizeof(b)),ios::cur);
            f.write((char*)&b,sizeof(b));
            cout<<"Returned!\n"; break;
        }
    }
    f.close();
}

int main(){
    int ch;
    do{
        cout<<"\n=== Library Management System ===\n";
        cout<<"1.Add Book\n2.Display Books\n3.Search Book\n4.Issue Book\n5.Return Book\n0.Exit\nChoice: ";
        cin>>ch;
        switch(ch){
            case 1:addBook();break;
            case 2:displayBooks();break;
            case 3:searchBook();break;
            case 4:issueBook();break;
            case 5:returnBook();break;
            case 0:cout<<"Thank You!\n";break;
            default:cout<<"Invalid Choice\n";
        }
    }while(ch!=0);
    return 0;
}
