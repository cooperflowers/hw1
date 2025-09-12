/*
CSCI 104: Homework 1 Problem 1

Use this file to test your split.cpp file.

Create linked lists and split them with your split() function.

You can compile this file like this:
g++ split.cpp test_split.cpp -o test_split
*/

#include "split.h"
#include <iostream>
using namespace std;

void print(Node* head) { //helper fucntion to easily print the lists
    if (head == nullptr) {//base case
        cout << endl;
        return;
    }
    cout << head->value << " "; //otherwise prints the value
    print(head->next);//moves on
}

int main(int argc, char* argv[])
{
    //even and odd test case
    cout << "Even and odd testing" << endl;
    Node n5{5, nullptr};
    Node n4{4, &n5};
    Node n3{3, &n4};
    Node n2{2, &n3};
    Node n1{1, &n2};
    
    Node* in1 = &n1; //this makes in1 the head pointer for the list
    Node* odds1 = nullptr;
    Node* evens1 = nullptr;

    split(in1, odds1, evens1); //calling function

    
    cout << "Odds: ";
    print(odds1);
    cout << endl;

    
    cout << "Evens: ";
    print(evens1);
    cout << endl;

    // all evens test case
    cout << "all evens" << endl;
    Node e3{6, nullptr};
    Node e2{4, &e3};
    Node e1{2, &e2};

    Node*in2 = &e1;
    Node* odds2 = nullptr;
    Node* evens2 = nullptr;

    split(in2, odds2, evens2); 
    
    cout << "Odds: ";
    print(odds2);
    cout << endl;

    
    cout << "Evens: ";
    print(evens2);
    cout << endl;

    // all odd test case
    cout << "all odds" << endl;
    Node o3{7, nullptr};
    Node o2{5, &o3};
    Node o1{3, &o2};

    Node*in3 = &o1;
    Node* odds3 = nullptr;
    Node* evens3 = nullptr;

    split(in3, odds3, evens3); 
    cout << "Odds: ";
    print(odds3);
    cout << endl;
    
    cout << "Evens: ";
    print(evens3);
    cout << endl;

    // null test case 
    cout <<"NULL test case" << endl;  

    Node*in4 = nullptr;
    Node* odds4 = nullptr;
    Node* evens4 = nullptr;

    split(in4, odds4, evens4); //calling function
    
    cout << "Odds: ";
    print(odds4);
    cout << endl;

    
    cout << "Evens: ";
    print(evens4);
    cout << endl;


    return 0;
}