#include <iostream>
#include "json.hpp"

#include "priorityqueue.h"
using namespace std;

// Heap constructor containing nodes, maxSize of heap, and size
PriorityQueue::PriorityQueue(std::size_t max_size) : nodes_(max_size + 1, KeyValuePair()), // vector to store heap nodes
                                                     max_size_(max_size),                  // largest heap can be
                                                     size_(0)
{
} // size of heap

// overload to call insert with only key
void PriorityQueue::insert(Key k)
{
    insert(std::make_pair(k, std::make_pair(0, 0)));
}

void PriorityQueue::insert(KeyValuePair kv)
{
    // TODO: complete this function

    /*Implementation steps
    1.Check that we are not going over maxSize
    2. increment size
    3. Place elem to insert in the end
    4. call heapifyUp*/

    // 1. Checking size
    if (size_ == max_size_)
    {
        cout << "Heap is full";
        return;
    }
    size_++;              // Increase counter
    (nodes_[size_]) = kv; // Place new elem at the enf of the heap
    heapifyUp(size_);     // call heapifyUp
}

KeyValuePair PriorityQueue::min()
{
    // TODO: complete this function

    // if size is empty, send message
    if (size_ < 1)
    {
        cout << "Heap is empty. Can't return anything";
        return KeyValuePair(); // returns default pair
    }

    // Else return node at 1 because heapifyup places min elem to top
    return nodes_[1];
}

KeyValuePair PriorityQueue::removeMin()
{
    // TODO: complete this function
    // checking if node is empty
    if (size_ < 1)
    {
        cout << "Heap is empty. Can't return anything";
        return KeyValuePair(); // returns default pair
    }

    // Before removing, we save the node we will be deleting as a keyvaluepair
    KeyValuePair minCopy = (nodes_[1]);
    // Move last elem to root
    nodes_[1] = nodes_[size_];

    // Decrement size since we just removed one elem
    size_--;

    // call heapifdown to sort the heap to its min heap
    heapifyDown(1);

    // Now we return the deleted node

    return minCopy;
}

bool PriorityQueue::isEmpty() const
{
    // TODO: complete this function

    return (size_ == 0) ? true : false; // return true if size = 0(heap empty) else false
}

size_t PriorityQueue::size() const
{
    // TODO: complete this function

    return size_; // returns number of elems in the heap
}

nlohmann::json PriorityQueue::JSON() const
{
    nlohmann::json result;
    for (size_t i = 1; i <= size_; i++)
    {
        nlohmann::json node;
        KeyValuePair kv = nodes_[i];
        node["key"] = kv.first;
        node["value"] = kv.second;
        if (i != ROOT)
        {
            node["parent"] = std::to_string(i / 2);
        }
        if (2 * i <= size_)
        {
            node["leftChild"] = std::to_string(2 * i);
        }
        if (2 * i + 1 <= size_)
        {
            node["rightChild"] = std::to_string(2 * i + 1);
        }
        result[std::to_string(i)] = node;
    }
    result["metadata"]["max_size"] = max_size_;
    result["metadata"]["size"] = size_;
    return result;
}

void PriorityQueue::heapifyUp(size_t i)
{
    // TODO: complete this function
    while (i > 1)
    {
        size_t parent = i / 2;                          // parent node
        KeyValuePair currParenNode = nodes_[parent]; // current node parent

        // since we are doing min, we want to swap when curParentNode first < child first
        if (nodes_[i].first < currParenNode.first)
        {
            swap(nodes_[i], nodes_[parent]); // swap the parent and child
            i = parent;                      // i now is the current parent which moves up
        }

        else
        {
            break;
        }
    }
}
void PriorityQueue::heapifyDown(size_t i)
{
    // TODO complete this function

    while (true)
    {
        // Similar to heapifyUp, but down
        // Obtaining left and right child
        int parent = i ; // parent node
        size_t L = 2 * i;      // left child
        size_t R = 2 * i + 1;  // right child

        // Check if node has a child
        if (L > size_)
        {
            break; // stop program if no child exist
        }

        // Get smallest child
        // Checking if two child exist and which is the smallest 
            int smallestChild = (R <= size_ && (nodes_[R].first) < nodes_[L].first) ? R : L; // if right child exist and its index is greater than left, smallest is Right else left

        //This is were we stop: Check if smallest child is greater or equal to parent then stop
        if(nodes_[smallestChild].first >= nodes_[parent].first){
            break; 
        }
        else{
            swap(nodes_[smallestChild], nodes_[parent]);
            i = smallestChild;
        }
    }
}

//Removes node at any element specified 
void PriorityQueue::removeNode(size_t i)
{
    // TODO: complete this function

    //make a copy of node of given elem because it will be overwritten soon
    KeyValuePair minCopy = nodes_[i];

    //Replace last node with given node
    nodes_[i] = nodes_[size_];

    //Decrease size 
    size_--;

    //If key is larger than the key of node removed, call heapifyDown, else UP
    if(nodes_[i].first > minCopy.first){
        heapifyDown(i);
    }
    else{
        heapifyUp(i); 
    }
}

Key PriorityQueue::getKey(size_t i)
{
    // TODO: complete this function
    //Returns key associated with each node
    return nodes_[i].first; 
}
