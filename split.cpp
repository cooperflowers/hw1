/*
CSCI 104: Homework 1 Problem 1

Write a recursive function to split a sorted singly-linked
list into two sorted linked lists, where one has the even 
numbers and the other contains the odd numbers. Students 
will receive no credit for non-recursive solutions. 
To test your program write a separate .cpp file and #include
split.h.  **Do NOT add main() to this file**.  When you submit
the function below should be the only one in this file.
*/

#include "split.h"

/* Add a prototype for a helper function here if you need */

//notes:
//in will need to be Null for a recursion to end -> in == nullptr is base case
//I need to be able to grab the value, test if odd or even, then put it in the correct list (only by manipulating pointers)
//1, 2, 3 , 4, 5 - save as temp to manipulate so temp = in - I dont think I will have to temp save it //yes
//How do you pull the first number to test if odd or even - temp->value % 2
//single linked list O(1): push_back, pop_front
//when I call the recursive function, code before it is called until the rewind, code after is rewinded until finished 1234 - 4321
//so before recursion I will need to isolate each value in the list, then after recursion each value will be tested odd or even and then added to its respective list
//^    //nah//i can isolate by just calling split(in->next, odds, evens) mainly becuase the recursion will iterate until the end, then test the last value for odd or even and will add it to the correct list
//this works backwards, adding the last element of in first


void split(Node*& in, Node*& odds, Node*& evens) //pass by reference on all
{
  /* Add code here */
// WRITE YOUR CODE HERE  

  Node* INtemp = in; //save in inside a temp list 
  //base case
  if(INtemp == nullptr){ //need the base case after the assignment above in case the in is nullptr
    return;
  }

  in = in->next; //move in forward since this is what we are passing thru recuesive function, this will progressively get it closer to Null // making in null in the end

  INtemp->next = nullptr; //makes intemp only have the single value we want to test
  
  split(in, odds, evens); //recurse again, this will go until we grab the last value, then it checks from the last value to the first whether it is odd or even
  
  if(INtemp->value % 2 == 0){
    INtemp->next = evens; //makes intemp have the evens list after the value we test is pulled
    evens = INtemp;  //sets evens to the value we test as well as the rest of the evens list from before that, puts that value at the start
    
  }else{
    INtemp->next = odds; //same as above
    odds = INtemp; 
  }  
  
  //in = nullptr; //at the very end set in to null, clears it up // it cleans itself up
}

/* If you needed a helper function, write it here */
