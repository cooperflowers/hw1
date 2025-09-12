#include <cstddef>
#include <stdexcept>
#include "ulliststr.h"

ULListStr::ULListStr()
{
  head_ = NULL;
  tail_ = NULL;
  size_ = 0;
}

ULListStr::~ULListStr()
{
  clear();
}

bool ULListStr::empty() const
{
  return size_ == 0;
}

size_t ULListStr::size() const
{
  return size_;
}
//dont edit above
// WRITE YOUR CODE HERE
//accessing index (first or last) thru node: head_->val[head_->first] - this should get the first index of that array in the item
//                                                              ^first being part of the item needs to be called with ->
std::string const& ULListStr::back() const{
  return tail_->val[tail_->last-1]; //go to tail node, vals[last-1] is the actual back so access that, assume user knows
}

std::string const& ULListStr::front() const{
  return head_->val[head_->first];    //same idea as above, dont need to handle case of empty list (from vid)
}

std::string* ULListStr::getValAtLoc(size_t loc) const{ //MUST BE O(n), need to somehow iterate thru until loc, possibly jumping items
  //returning string*, needs to return an adress.
  if(size_ <= loc){return NULL;}    //check for if loc is trying to access index that is out of range, return null to show not found

  Item* search = head_;     //create a temp to search thru the entire list
  while(search != NULL){    //keep searching until end of list, so we return null for not finding it if loop runs out
    size_t range = search->last - search->first;  //gives us a value for the range of the crrent search
    
    if(loc < range){                        //the location is within the range of the current search
      size_t locIndex = search->first + loc;       //variable for the index of loc 
      std::string* valueAtLoc = &(search->val[locIndex]);     //needed the address of the value at locIndex
      return valueAtLoc;
    }
    //if we never found the value in this search range, update search
    search = search->next;
    loc = loc - range;    //this updates loc by removing range amount to show that loc needs to go loc-range more times to reach the index
  }

  return NULL; //didnt find it
}
//pushback will run in O(1), adding a value to the back of the list, need to use mainly tail_
//based on video, first check if there is space at the end of the array
//also will need to check if the list is empty to start
void ULListStr::push_back(const std::string& val){
  if(tail_ == NULL){
    tail_ = new Item();   //need to create a new item, since there were none to start
    head_ = tail_;  //there is only one item so head would equal tail
  }

  //I have checked for empty list and created a new item if it was empty, now check if there is space after the last value in the array in the tail item
  if(tail_->last < ARRSIZE){  //there is space
    tail_->val[tail_->last] = val;  //accesses the value of tail at the index of last, which is already the next index over from the actual last index (0 if it was just created)
    tail_->last++;        //update the last index;

  }else{//if there is no space, we will need to create a new tail node, then put the value in tehe first index of that new tail    
    Item* newTail = new Item();
    tail_->next = newTail;  // this puts the new tail at the end of the list
    newTail->prev = tail_;  // this puts the old tail as the previous to the new tail
    tail_ = newTail;    //this just updates the names so tail_ only ever pointst to the last in the list

    tail_->val[0] = val;  //now we update the value of the new node at the first index
    tail_->first = 0;   //update the values of first and last for the new tail item
    tail_->last = 1;
  }
  size_++;  //this updates to the total list size (number of values in all arrays)
}

void ULListStr::push_front(const std::string& val){
  if(head_ == NULL){       //same as push_back, check for empty
    head_ = new Item();     //but since first = last = 0, we need to treat a bit differently than push_back so no empty nodes are made
    tail_ = head_;
    head_->first = ARRSIZE-1;
    head_->last = ARRSIZE;         //now when we get to the next if statement down, it will treat this new node as having space before the first
    head_->val[head_->first] = val;
    size_++;       //need to update size here becuase we return right after
    return;        //use this so we don't accidently double add the same value, without return it would go to the next if statement and add again since ARRSIZE-1>0
  }

  if(head_->first > 0){     //since [0, ARRSIZE) we check if first still at least has one spot before it
    head_->val[head_->first-1] = val; //make sure you are adding to the index before first, since we know we have at least one spot before it^
    head_->first--; //update the first index 

  }else{    //we will need to make a new head to add the val to the last element in that new array
    Item* newHead = new Item();
    newHead->next = head_;    //new head next is now pointing at head
    head_->prev = newHead;    //head previous is now pointing at new head
    head_ = newHead;    //head is now set to new head, updating the head_ to actually point at the first item

    head_->val[ARRSIZE-1] = val; //puts the value in the correct spot at end of array
    head_->first = ARRSIZE-1; //updates values of first and last
    head_->last = ARRSIZE;
  }
  size_++; //update size_
}

void ULListStr::pop_back(){
  if(empty()){return;}      //there is nothing in the list, no remove neeeded

  tail_->last--; //this will shrink 
  size_--;    //update size as well

  //still need a case for if the entire item is empty, check for tail first = last
  if(tail_->first == tail_->last){
    Item* freeUp = tail_;     //need to save the node we will be freeing up, so no memory is lost
    if(tail_->prev != NULL){ //tests if it is not the only node in the list
      tail_ = tail_->prev;
      tail_->next = NULL; //this removes our route to the pop_backed node
    }else{
      tail_ = NULL;
      head_ = NULL;     //this means it was the only node in the list, so removing it would make the whole thing empty
    }
    delete freeUp;
  }
}

void ULListStr::pop_front(){ //similiar implementation as pop_back, only just performing on head this time
  if(empty()){return;}      

  head_->first++; 
  size_--;    

  //still need a case for if the entire item is empty, check for head first = last
  if(head_->first == head_->last){
    Item* freeUp = head_;     //need to save the node we will be freeing up, so no memory is lost
    if(head_->next != NULL){ //tests if it is not the only node in the list
      head_ = head_->next;
      head_->prev = NULL; //removes our route to the pop_fronn node
    }else{
      tail_ = NULL;
      head_ = NULL;     //only node in the list, so removing it would make the whole thing empty
    }
    delete freeUp;
  }
}


//given don't edit
void ULListStr::set(size_t loc, const std::string& val)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  *ptr = val;
}

std::string& ULListStr::get(size_t loc)
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

std::string const & ULListStr::get(size_t loc) const
{
  std::string* ptr = getValAtLoc(loc);
  if(ptr == NULL){
    throw std::invalid_argument("Bad location");
  }
  return *ptr;
}

void ULListStr::clear()
{
  while(head_ != NULL){
    Item *temp = head_->next;
    delete head_;
    head_ = temp;
  }
  tail_ = NULL;
  size_ = 0;
}
