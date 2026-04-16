#include <iostream> 
#include <string>
#include <vector>
using namespace std;

//implementing the Josephus problem with recursion cases M = 0 and M = 1
int Josephus1(vector<int> allPeople, int killStep, int killIndex) {

	//base case: the function will stop once there is only one person in the circle and return that person 
	if (allPeople.size() == 1) {
		return allPeople[0];
	}

	//recursive case: this will run until the base case is achieved
	killIndex = (killIndex + killStep) % allPeople.size(); //setting kill index
    allPeople.erase(allPeople.begin() + killIndex); //removing eliminated people from the allPeople vector
	
	return Josephus1(allPeople, killStep, killIndex);
}

//general cases M != 1 or 0
int Josephus2(vector<int> allPeople, int killStep, int killIndex) {

	//base case: the function will stop once there is only one person in the circle and return that person 
	if (allPeople.size() == 1) {
		return allPeople[0];
	}

	//recursive case: this will run until the base case is achieved
	killIndex = (killIndex + killStep - 1) % allPeople.size(); //setting kill index
	allPeople.erase(allPeople.begin() + killIndex); //removing eliminated people from the allPeople vector

	return Josephus2(allPeople, killStep, killIndex);
}


int main() {
	cout << "Welcome to the Josephus Problem! " << endl << "Please enter number of participants and steps to begin!" << endl;
	
	int numberPeople;  //number of participants 
	int killStep; //steps in which people will be eliminated
	
	cout << "Enter number of participants: ";
	cin >> numberPeople;
	cout << "Enter steps for elimination: ";
	cin >> killStep;
	cout << endl;


	//creating and po[ulating the vector/circle with people 
	vector<int> allPeople = {};
	for (int i = 1; i <= numberPeople; i++) {
		allPeople.push_back(i);
	}

	int index = 0;
	int winner;

	if (killStep == 0 || killStep == 1) {
		winner = Josephus1(allPeople, killStep, index);
	}
	else {
		winner = Josephus2(allPeople, killStep, index);
	}


	cout << "Congratulations player" << winner << "! You have won!";
	

	return 0;
}

//int main()
//{
//    cout << "Welcome to the Josephus Problem! " << endl << "Please enter number of participants and steps to begin!" << endl;
//
//    int numberPeople;  //number of participants 
//    int killStep; //steps in which people will be eliminated
//
//    cout << "Enter number of participants: ";
//    cin >> numberPeople;
//    cout << "Enter steps for elimination: ";
//    cin >> killStep;
//    cout << endl;
//
//    vector<int> allPeople = {}; //vector acting as people in a circle
//
//    int killCounter = killStep; //variable to keep track of eliminations
//
//    //filling vector with people 
//    for (int i = 1; i <= numberPeople; i++) {
//        allPeople.push_back(i);
//    }
//
//    vector<int> eliminatedPeople = {}; // array to keep track of eliminated people
//
//    int killIndex = 0; // variable to keep track of elimination
//    
//    //loop to keep looping until one person is left
//    while (allPeople.size() > 1) {        
//        killIndex = (killIndex + killStep - 1) % allPeople.size(); //setting kill index
//        eliminatedPeople.push_back(allPeople[killIndex]); //adding eliminated people to the eliminatedPeople vector 
//        allPeople.erase(allPeople.begin() + killIndex); //removingv eliminated people from the allPeople vector
//    }
//
//    cout << "Order of elimination: ";
//    for (int i : eliminatedPeople) {
//        cout << i << " ";
//    }
//    cout << endl;
//    cout << "Congratulations!!! The winner is player: " << allPeople[0] << endl;
//
//
//
//
//}
//
