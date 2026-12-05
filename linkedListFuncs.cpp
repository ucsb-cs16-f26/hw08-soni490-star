#include "linkedListFuncs.h"
#include <stddef.h>

using namespace std;

/*All functions MUST be implemented recursively
* No credit will be given for non-recursive solutions
*/


//head: ptr to a Node * which is the head of a linked list
//return sum of all values in linked list using a recursive approach
//if head is null return 0
int recursiveSum(Node* head) {
    // base case: if at the last node, return the value of the last node
    if (!head->next)
        return head->data;    
    return head->data + recursiveSum(head->next);
}


//head: ptr to a Node* which is the head of a linked list
//return the largest value in the linked list using a recursive approach
//you may assume the list has at least one element
int recursiveLargestValue(Node* head) {
    if(head->next==NULL)
        return head->data;
    else if(recursiveLargestValue(head->next)>head->data)
        return recursiveLargestValue(head->next);
    else
        return head->data;    
}


/*Given the head of a linked list, find and return the kth node of the linked list
 *Assume head is the first node
 *If k is larger than the size of the linked list, return NULL
 *
 * Example: n1 -> n2 -> n3 -> n4 -> n5, k = 3
 * Return &n3
 */
Node* recursiveFindKthNode(Node *head, int k){
    // base cases: head==NULL (k ended up being larger than list size), 
    // k=1 (found the node)
    if (head==NULL) return NULL;
    if (k==1) return head;
    // recursive case: going to next, decreasing k by 1
    return recursiveFindKthNode(head->next, k-1);
}


/*Given the head of a linked list, delete the kth node from the linked list
 *k will always be less than the length of the linked list
* 
* Return the head of the new linked list
*
* Example: n1 -> n2 -> n3 -> n4, k = 2
* Delete n2 and return &n1
* New list should look like this: n1 -> n3 -> n4
*/
Node* recursiveDeleteKthNode(Node *head, int k) {
    // base cases: k is 1 (node found),
    // head is NULL (somehow reached the end of the list)
    if (k==1) {
        Node* temp = head->next;
        delete head;
        return temp;
    }
    // recursive case: going through linked list using ->next and then
    // re-link while going back
    head->next = recursiveDeleteKthNode(head->next,k-1);
    return head;
}


/*Given the head of a linked list, delete the first k nodes from the linked list
 *k will always be less than the length of the linked list
* 
* Return the head of the new linked list
*
* Example: n1 -> n2 -> n3 -> n4, k = 2
* Delete n1, n2 and return &n3
*/
Node* recursiveRemoveKFromFront(Node *head, int k) {
    // base case: k==1 (enough nodes have been deleted)
    if (k==0){
        return head;
    }
    // recursive case: storing ->next into a temp var,
    // deleting head and then returning temp
    Node *temp = recursiveRemoveKFromFront(head->next,k-1);
    delete head;
    return temp;
}


/*Given two linked lists, return a NEW linked-list where each element is the sum of the corresponding elements of the input
 * If a linked list has a longer length than the other, treat the corresponding NULL element as a node with value 0
 * 
 * Example: List 1: 1 -> 2 -> 3 -> 12
 * 	    List 2: 4 -> 5 -> 6
 * Return &head of the linked list 5 -> 7 -> 9 -> 12
 */
Node* recursiveElementwiseSum(Node *head1, Node *head2) {
    if (head1 == nullptr && head2 == nullptr) return nullptr;
    
    // creating values for elementwise sum (0 if null)
    int val1 = (head1 != nullptr) ? head1->data : 0;
    int val2 = (head2 != nullptr) ? head2->data : 0;
    // as well as ->next for each node
    Node* next1 = (head1 != nullptr) ? head1->next : nullptr;
    Node* next2 = (head2 != nullptr) ? head2->next : nullptr;
    // recursive code: setting up a node to store the elementwise sum
    Node* newNode = new Node;
    newNode->data = val1 + val2;
    newNode->next = recursiveElementwiseSum(next1, next2);

    return newNode;

}


/*BONUS: Given the heads of two linked lists, splice the second linked list into the first, alternating elements from each list
 * 
 * The first element of the newly arranged linked list will always be head1, unless head1 is NULL (in which case just return head2)
 *
 * You MUST modify the linked lists themselves and DO NOT create another list or any new nodes
 *
 * Example: List 1: 1->2->3, List 2: 4 -> 5 -> 6
 * Return &head of 1 -> 4 -> 2 -> 5 -> 3 -> 6
 */
Node* recursiveSplice(Node *head1, Node *head2) {
    // base cases
    if (head1 == nullptr) return head2;
    if (head2 == nullptr) return head1;

    Node* next1 = head1->next;
    Node* next2 = head2->next;
    head1->next = head2;
    
    // recursive cases
    if (next1 == nullptr) {
        head2->next = next2;
    } else if (next2 == nullptr) {
        head2->next = next1;
    } else {
        head2->next = recursiveSplice(next1, next2);
    }

    return head1;

}
