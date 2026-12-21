/* 
* FIXME: Code to import data
* I believe it's something like while !eodoffile cin
*/

//============================================================================
// Name        : ABCU Course Catalogue
// Author      : John O'Brien
// Description : Final Project for CS320
//				 Creates a catalogue of courses
//				 and stores them in a binary tree
//============================================================================

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <cctype>

using namespace std;

// define a structure to hold course information
struct Course {
	string courseId;
	string courseName;
	vector<string> prerequisites;
};

// Internal structure for tree node
struct Node {
	Course course;
	Node* left;
	Node* right;

	// default constructor
	Node() {
		left = nullptr;
		right = nullptr;
	}

	// initialize with a course
	Node(Course aCourse) :
		Node() {
		course = aCourse;
	}
};

void printCourse(const Course& course) { // Helper function to print a course
    cout << course.courseId << ", " << course.courseName << endl;
}

//============================================================================
// Binary Search Tree class definition
//============================================================================

/**
 * Define a class containing data members and methods to
 * implement a binary search tree
 */
class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);
    void postOrder(Node* node);
    void preOrder(Node* node);
    Node* removeNode(Node* node, string courseId);
    void purgeTree(Node* node); // Helper function that can be recursively called for the destructor

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void PostOrder();
    void PreOrder();
    void Insert(Course course);
    void Remove(string courseId);
    Course Search(string courseId);
};

/*
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}

void BinarySearchTree::purgeTree(Node* node) {
    if (node != nullptr) {
        purgeTree(node->left);
        purgeTree(node->right);
        delete node;
    }
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
    purgeTree(root);
}

/**
 * Traverse the tree in order
 */
void BinarySearchTree::InOrder() { // Public default functions that tell the tree to privately call the function with the root
    inOrder(root);
}

/**
 * Traverse the tree in post-order
 */
void BinarySearchTree::PostOrder() { // Public default functions that tell the tree to privately call the function with the root
    postOrder(root);
}

/**
 * Traverse the tree in pre-order
 */
void BinarySearchTree::PreOrder() { // Public default functions that tell the tree to privately call the function with the root
    preOrder(root);
}

/**
 * Insert a course
 */
void BinarySearchTree::Insert(Course course) { // Public insert function
    if (root == nullptr) { root = new Node(course); } // If tree is empty, course becomes the root
    else { addNode(root, course); } // Else, use the addNode function to locate the correct place to add the new node
}

/**
 * Remove a course
 */
void BinarySearchTree::Remove(string courseId) { // Simple public function that receives a string and hands that, and the root node, over to a recursive search and remove function
    removeNode(root, courseId);
}

/**
 * Search for a course
 */
Course BinarySearchTree::Search(string courseId) {
    Node* current = root; // Start from the root
    while (current != nullptr) { // While there is still tree to search
        if (current->course.courseId == courseId) { return current->course; } // If match, return
        else if (current->course.courseId > courseId) { current = current->left; } // If current too big, move left
        else { current = current->right; } // If current too small, move right
    }
    Course course; // No match has been found. Return default constructor course
    return course;
}

/**
 * Add a course to some node (recursive)
 *
 * @param node Current node in tree
 * @param course Course to be added
 */
void BinarySearchTree::addNode(Node* node, Course course) { // Recursive call that narrows in on where to place the ne wnode
    if (node->course.courseId > course.courseId) { // The node is larger than our course
        if (node->left == nullptr) { node->left = new Node(course); } // Left if empty
        else { addNode(node->left, course); } // Narrow range and recurse
    }
    else {
        if (node->right == nullptr) { node->right = new Node(course); } // The node is smaller than our course and right is empty
        else { addNode(node->right, course); } // Or narrow range and recurse
    }
}


void BinarySearchTree::inOrder(Node* node) { // Private function that recursively prints nodes from smallest to greatest
    if (node != nullptr) {
        inOrder(node->left);
        printCourse(node->course);
        inOrder(node->right);
    }
}

void BinarySearchTree::postOrder(Node* node) { // Strange sort of print order. Print all subtrees of a node before printing that node. Likely training for destructor
    if (node != nullptr) {
        postOrder(node->left);
        postOrder(node->right);
        printCourse(node->course);
    }
}

void BinarySearchTree::preOrder(Node* node) { // Print function that starts at the root and completely prints each subtree before moving to the next. Great for file folders.
    if (node != nullptr) {
        printCourse(node->course);
        preOrder(node->left);
        preOrder(node->right);
    }
}

/*
 * Remove a course from some node (recursive)
 */

Node* BinarySearchTree::removeNode(Node* node, string courseId) {
    if (node == nullptr) { return nullptr; } // If we receive nullptr, return nullptr to close the stack
    else if (node->course.courseId > courseId) { // If node is too big, move left if possible
        node->left = removeNode(node->left, courseId);
    }
    else if (node->course.courseId < courseId) {
        node->right = removeNode(node->right, courseId);
    } // If node is too small, move right if possible
    else if (node->course.courseId == courseId) { // Matching case should be only remaining case, included for clarity and consistency
        if (node->left == nullptr && node->right == nullptr) { // Remove leaf
            delete node;
            return nullptr;
        }
        else if (node->left == nullptr) { // Only right child, delete and return right child
            Node* value = node->right;
            delete node;
            return value;
        }
        else if (node->right == nullptr) { // Only left child, delete and return left child
            Node* value = node->left;
            delete node;
            return value;
        }
        else { // Two children. Convert this node into copy of successor, then delete successor
            Node* successor = node->right;
            while (successor->left != nullptr) {
                successor = successor->left;
            }
            node->course = successor->course;
            node->right = removeNode(node->right, successor->course.courseId);
            return node;
        }
    }
    return node;
}

char menu() {
	char selection;
	
	cout << endl << "1. Load Data Structure." << endl;
	cout << "2. Print Course List." << endl;
	cout << "3. Print Course." << endl;
	cout << "9. Exit" << endl << endl;
	cout << "What would you like to do? ";

	cin >> selection;
    cin.ignore(10000, '\n'); // Clear input buffer if user enters more than one char
	return selection;
}

string capitalizeId(string str) { // Helper function to ensure course IDs are always capitalized, for matchings later
    for (int i = 0; i < str.size(); i++) { str[i] = toupper(str[i]); }
    return str;
}

bool validateCourse(const vector<Course>& catalogue, int coursesValidated) {
    for (int i = 0; i < catalogue[coursesValidated].prerequisites.size(); i++) { // For each prerequisite
        bool found = false;
        for (int j = 0; j < catalogue.size(); j++) { // For each course, check for a matching courseId

            if (catalogue[j].courseId == catalogue[coursesValidated].prerequisites[i]) { 
                found = true; 
                break; // Terminate j loop, continue i loop
            }
        }
        if (!found) { return false; } // No match found. Course invalid 
    }

    return true; // No prerequisite without a matching course
}

int importCatalogue(string fileName, BinarySearchTree &courseCatalogue) {
    ifstream file(fileName);

    if (!file.is_open()) {
        cout << "File name invalid. Please try again." << endl;
        return -1; // Negative value communicates to main an unsuccessful load
    }

    vector<Course> catalogueBuffer; // This vector stores courses while validating input
    int courseFailure = 0; // Variable to hold how many lines from the file failed any stage of validation
    string lineBuffer; // String that holds a line of text while being read

    while (getline(file, lineBuffer)) { // Runs as long as there is another line of text
        stringstream ss(lineBuffer); // Wrap lineBuffer in a string stream
        string token; // Holds each value
        vector<string> tokens; // Holds all values from the line

        while (getline(ss, token, ',')) { tokens.push_back(token); }
        if (tokens.size() >= 2 && !tokens[0].empty() && !tokens[1].empty()) {
            Course newCourse;
            newCourse.courseId = capitalizeId(tokens[0]); // Ensures IDs are capitalized, for use later
            newCourse.courseName = tokens[1];
            for (int i = 2; i < tokens.size(); i++) {
                if (!tokens[i].empty()) { newCourse.prerequisites.push_back(tokens[i]); }
            }
            catalogueBuffer.push_back(newCourse);
        }
        else courseFailure++;
    } // At this point, first round of validation has taken place. All data is now in the form of courses with at least 2 strings

    // Next: Confirm all courses have prerequisites present
    bool invalidFound = true; // This is a bool storing if secondary validation is needed.
    while (invalidFound) {
        invalidFound = false; // If no more errors found, end at completion of loop
        int coursesValidated = 0;

        while (coursesValidated < catalogueBuffer.size()) {
            if (validateCourse(catalogueBuffer, coursesValidated)) { // If next course is valid
                coursesValidated++;
            }
            else {
                invalidFound = true; // Secondary validation will need to run again in case a prerequisite is deleted
                catalogueBuffer.erase(catalogueBuffer.begin() + coursesValidated);
                courseFailure++;
            }
        }
    }

    // At this point, all courses remaining in catalogueBuffer have all their prerequisites and are ready to be stored in our tree
    for (int i = 0; i < catalogueBuffer.size(); i++) { courseCatalogue.Insert(catalogueBuffer[i]); }

    return courseFailure; // BST populated. Since it was passed by reference, it doesn't need to be returned. Return the number of failed lines
}

int main() {
    cout << "Welcome to the course planner.";
    bool dataLoaded = false;
    BinarySearchTree* courseCatalogue = new BinarySearchTree();
    char selection = '0';

    while (selection != '9') {
        selection = menu();
        switch (selection) {

        case '1': {
            if (dataLoaded) {
                cout << "Would you like to erase the current catalogue and repopulate from file? (Y/N) ";
                char yn;
                cin >> yn;
                cin.ignore(10000, '\n'); // Clearing input buffer
                if (yn == 'n' || yn == 'N') {
                    cout << endl << "Returning to menu." << endl;
                    break;
                }
                if (yn != 'y' && yn != 'Y') {
                    cout << endl << "Invalid input. Returning to menu." << endl;
                    break;
                }
                delete courseCatalogue;
                courseCatalogue = new BinarySearchTree();
            } // Regardless, we should now have a completely empty courseCatalogue

            cout << "Please enter the name of the file containing the course data:" << endl;
            string fileName;
            getline(cin, fileName);
            int errors = importCatalogue(fileName, *courseCatalogue);
            if (errors < 0) { cout << "File failed to load" << endl; }

            else if (errors == 0) {
                cout << "All courses successfully loaded" << endl;
                dataLoaded = true;
            }

            else {
                cout << errors << " courses failed to load" << endl;
                dataLoaded = true;
            }

            break;
        }

        case '2': {
            if (dataLoaded) {
                cout << "Here is a sample schedule:" << endl << endl;
                courseCatalogue->InOrder();
            }
            else { cout << "No data has been loaded." << endl; }
            break;
        }

        case '3': {
            if (!dataLoaded) {
                cout << "No data has been loaded." << endl;
                break;
            }

            cout << "What course do you want to know about? ";
            string searchId;
            cin >> searchId;
            cin.ignore(10000, '\n');
            searchId = capitalizeId(searchId); // Capitalize for caseless match
            Course match = courseCatalogue->Search(searchId);
            if (match.courseId.empty()) { // Check if a match was found
                cout << "Course not found." << endl;
                break;
            }

            printCourse(match);
            if (match.prerequisites.size() > 0) {
                cout << "Prerequisites: ";
                for (int i = 0; i < match.prerequisites.size(); i++) {
                    cout << match.prerequisites[i];
                    if (i != match.prerequisites.size() - 1) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
            break;
        }

        case '9': {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }

        default: {
            cout << "Entry invalid. Please try again." << endl;
            break;
        }
        }
    }

    delete courseCatalogue;
    return 0;
}



