#include <iostream>
#include <string>
#include <vector>
using namespace std;

//Implementing self adjusting list as an array 

const int MAXSIZE = 100; //initializing maximum number of elements the list can contain

template <typename dataType> //creatuing a template so that the list can contain any data type 
//function to insert elements at front 
void insertAtFront(dataType arr[], int& size, dataType value) {
	//restricting users to enter more data when the list is already full
	if (size >= MAXSIZE) {
		cout << "List capacity reached! Cannot insert more values" << endl;
	}
	//shifting all elements one space to the right to make space for the new element at index 0
	for (int i = size - 1; i >= 0; i--) {
		arr[i + 1] = arr[i];	}
	//adding new element to index 0
	arr[0] = value;
	//incrementing list size by 1 as new element is inserted
	size++;

	cout << value << " Successfully added to list" << endl;
}

template <typename dataType>
//function to find element and move it to the front 
void findAndMove(dataType arr[], int& size, dataType value) {
	bool found = false; //tracks if value is present in list

	if (arr[0] == value){
		cout << "Element already in front" << endl;
		return;
	}

	if (size == 0){
		cout << "List empty" << endl;
		return;
	}

	for (int i = 0; i < size; i++) {
		if (arr[i] == value) {
			found = true;
			int temp = arr[i]; //setting a temporary variable to store the value if it is present 
			for (int j = i; j > 0; j--) { // shifting all elements to the right to make space for the searched element to be put infront 
				arr[j] = arr[j - 1];
			}
			arr[0] = temp; //setting element as the first element in list 
		}
	}

	if (found) {
		cout << value << " found in list and sucessfully moved to front" << endl;
	}
	else {
		cout << value << " not in list" << endl;
	}
}



int main()
{
	int myArray[MAXSIZE];
	int currentSize = 0;

	insertAtFront(myArray, currentSize, 12);
	insertAtFront(myArray, currentSize, 15);
	insertAtFront(myArray, currentSize, 10);

	cout << "Current elements: ";
	for (int i = 0; i < currentSize; i++) {
		cout << myArray[i] << " ";
	}
	cout << endl;

	findAndMove(myArray, currentSize, 15);

	cout << "Elements after finding and moving: ";
	for (int i = 0; i < currentSize; i++) {
		cout << myArray[i] << " ";
	}
	cout << endl;


	return 0;

};


/*#include <iostream>
#include <string>
using namespace std;

//creating node structure
template <typename dataType>
struct Node {
	dataType data;
	Node* next;
};

//inserting a new node at the front
template <typename dataType>
void InsertAtFront(Node<dataType>*&head, dataType value) {
	Node<dataType>* newNode = new Node<dataType>();
	newNode->data = value;
	newNode->next = head;
	head = newNode;
	cout << value << " Successfully inserted at front" << endl;
}

//finding and moving to front 
template <typename dataType>
void FindAndMove(Node<dataType>*& head, dataType value) {
	bool found = false;
	//checking if the list is empty
	if (!head) {
		cout << "There are no elements in list to search from" << endl;
		return;
	}
	//checking if the emelent is already at front 
	if (head->data == value) {
		cout << "Element already at front" << endl;
		return;
	}
	Node<dataType>* previous = head;
	Node<dataType>* current = head->next;

	while (current) {
		//checking if value is in list 
		if (current-> data == value) {
			previous->next = current->next; //removing the value from its current position
			current->next = head; //moving the value to the front 
			head = current; //assigning thehead pointer to the pointer where the value was found (current)
			cout << value << " found and moved to front" << endl;
			return;
		}
		else {
			previous = current;
			current = current->next;
		}
	}

	cout << value << " not present" << endl;
}




int main() {
	Node<int>* myList = nullptr;

	InsertAtFront(myList, 10);
	InsertAtFront(myList, 20);
	InsertAtFront(myList, 30);

	cout << "List after insertion: ";
	Node<int>* temp = myList;
	while (temp) {
		cout << temp->data << " ";
		temp = temp->next;
	}
	cout << endl;

	FindAndMove(myList, 10);
	cout << "List after find and move: ";
	temp = myList;
	while (temp) {
		cout << temp->data << " ";
		temp = temp->next;
	}
	cout << endl;

}*/