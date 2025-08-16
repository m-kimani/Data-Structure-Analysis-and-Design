//============================================================
// Name: ProjectTwo.cpp
// Author: Kimani Muhammad
// Date: 08/15/2025
// Version: 1.0
// Description: This program implements a binary search tree to manage course data.
// It reads course information from a file, stores it in a binary search tree,
// and provides options to display courses and their prerequisites.
//============================================================

#include <iostream> 
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

//============================================================================
// Global definitions visible to all methods and classes
//============================================================================


// Define a structure to hold course information.
struct Course {
    string courseId; // Unique identifier.
    string title;
    vector<string> prerequisites; // Vector of prerequisite course IDs.
    Course() {
        courseId = "";
    }
};

// Internal structure for tree node.
struct Node {
    Course course;
    Node *left;
    Node *right;

    // Default constructor.
    Node() {
        left = nullptr;
        right = nullptr;
    }

    // Initialize with a course.
    Node(Course aCourse) :
            Node() {
        course = aCourse;
    }
};

//============================================================================
// Binary Search Tree class definition
//============================================================================
/**
 * Define a class containing data members and methods to
 * implement a binary search tree.
 */
class BinarySearchTree {

private:
    Node* root;
    void addNode(Node* node, Course course);
    void inOrderPrint(Node* node);
    void removeInvalidCourses(BinarySearchTree& courseTree);
    Node* removeNode(Node* node, string courseId);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrderPrint();
    void Insert(Course course);
    void Remove(string courseId);
    Course Search(string courseId) const;
    void printCourseDetails(const BinarySearchTree& courseTree, const string& courseId);
};

/**
 * Default constructor
 */
BinarySearchTree::BinarySearchTree() {
    // Set root equal to nullptr
    this->root = nullptr;
}

/**
 * Destructor
 */
BinarySearchTree::~BinarySearchTree() {
    // Recurse from root deleting every node
    // If root is not equal to null 
    if(this->root != nullptr) {
        // Call removeNode to delete the root
        this->root = removeNode(this->root, this->root->course.courseId);
    }
}

/**
 * Traverse the tree in order
 */
void BinarySearchTree::InOrderPrint() {
    // Call inOrderPrint(root) passing the root parameter.
    inOrderPrint(this->root);
}

/**
 * Insert a course
 */
void BinarySearchTree::Insert(Course course) {
    // If root equal to null 
    if(this->root == nullptr) {
      // Root is equal to new node course
        this->root = new Node(course);
    } else {
      // Add Node root and course
        addNode(this->root, course);
    }
}

/**
 * Remove a course
 */
void BinarySearchTree::Remove(string courseId) {
    // remove node root courseID
    this->root = removeNode(this->root, courseId);
}

/**
 * Search for a course
 */
Course BinarySearchTree::Search(string courseId) const {
    // Set current node equal to root
    Node* current = this->root;

    // Keep looping downwards until bottom reached or matching courseId found
    while(current != nullptr) {
        // If match found, return current course
        if(current->course.courseId == courseId) {
            return current->course;
        }

        // If course is smaller than current node then traverse left
        if(current->course.courseId > courseId) {
            current = current->left;
        
        }
        // Else larger so traverse right
        else {
            current = current->right;
        }
    }
    Course course;
    return course;
}

/**
 * Add a course to some node (recursive)
 *
 * @param node Current node in tree
 * @param course Course to be added
 */
void BinarySearchTree::addNode(Node* node, Course course) {    // If node is larger then add to left
    if(node->course.courseId > course.courseId) {
        // If no left node
        if(node->left == nullptr) {
            // This node becomes left
            node->left = new Node(course);
        }
        // Else recurse down the left node
        else {
            addNode(node->left, course);
        }
    } else {

        // If no right node
        if(node->right == nullptr) {
            // This node becomes right
            node->right = new Node(course);
        } else {
            // Recurse down the left node
            addNode(node->right, course);
        }
    }
}

/**
 * Print the courses in order
 *
 * @param node Current node in tree
 */
void BinarySearchTree::inOrderPrint(Node* node) {
      // If node is not equal to null ptr
      if(node != nullptr) {
        // Call inOrderPrint(node->left) recursively with the left child node.
        inOrderPrint(node->left);

        // Output the node’s course information.
        cout << node->course.courseId << ", "
                << node->course.title << endl; 
                
        // Call inOrderPrint(node->right) recursively with the right child node.
        inOrderPrint(node->right);
      }
}

/**
 * Remove a course from some node (recursive)
 */
Node* BinarySearchTree::removeNode(Node* node, string courseId) {
    // If node = nullptr return node
    if(node == nullptr) {
        return node;
    }
    // (otherwise recurse down the left subtree)
    // Check for match and if so, remove left node using recursive call 
    else if(node->course.courseId > courseId) {
        node->left = removeNode(node->left, courseId);
    } 
    // (otherwise recurse down the right subtree)
    // Check for match and if so, remove right node using recursive call
    else if(node->course.courseId < courseId) {
        node->right = removeNode(node->right, courseId);
    }
    // (otherwise no children so node is a leaf node)
    // If left node == nullptr && right node == nullptr delete node 
    else if( node->left == nullptr && node->right == nullptr) {
        delete node;
        return nullptr;
    }
    // (otherwise check one child to the left)
    // If left node != nullptr && right node == nullptr delete node 
    else if(node->left != nullptr && node->right == nullptr) {
        Node* temp = node->left;
        delete node;
        return temp;
    }
    // (otherwise check one child to the right)
    // If left node == nullptr && right node != nullptr delete node
    else if(node->left == nullptr && node->right != nullptr) {
        Node* temp = node->right;
        delete node;
        return temp;
    }
    // (otherwise more than one child so find the minimum)
    else {
        // Create temp node to right
        Node* temp = node->right;
        // While left node is not nullptr keep moving temp left
        while(temp != nullptr && temp->left != nullptr) {
            temp = temp->left;
        }

        // Make node course (right) equal to temp course (left)
        node->course = temp->course;
        // Remove right node using recursive call
        node->right = removeNode(node->right, temp->course.courseId);
        // Return node
        return node;
    }
    return node; // Return the modified node pointer
}

/**
 * Remove invalid courses from the binary search tree
 *
 * @param courseTree The binary search tree containing course data
 */
void BinarySearchTree::removeInvalidCourses(BinarySearchTree& courseTree) {
    // Traverse each value in courseTree:
    Node* current = this->root;
    while(current != nullptr){
        // 	For each prerequisite in the node’s course’s prerequisite vector:
        for(const string& prerequisite : current->course.prerequisites) {
                // Search the binary search tree for the current prerequisite as a courseID. 
                Course prerequisiteCourse = courseTree.Search(prerequisite);
                
                // 	If the node’s courseID is not null:
                if(prerequisiteCourse.courseId.empty()) {
                    // 	Remove the current course from courseTree.
                    current = removeNode(current, current->course.courseId);
                    // 	Break out of the loop.
                    break;
                }       
        }
        // Move to the next node in the tree.
        if(current->left != nullptr) {
            current = current->left;
        } else if(current->right != nullptr) {
            current = current->right;
        } else {
            // If no left or right child, break the loop.
            // End traversal if no left or right child
            return;
        }   
    }   
}

void BinarySearchTree::printCourseDetails(const BinarySearchTree& courseTree, const string& courseId) {
    // Traverse each value in courseTree:
    Course current = courseTree.Search(courseId);
    // If current is null, output an error message and return.
    if(current.courseId.empty()) {
        cout << "No course found with ID: " << courseId << endl;
        return;
    }

    // Output the course’s courseID, title for the node.
    cout << endl;
    cout << " " << current.courseId << ", " << 
    current.title << endl;
    // Output the prerequisites for the course.
    cout << " Prerequisites: ";
    // If the first prerequisite is empty, output "None".
    if(current.prerequisites[0].empty()) {
        cout << "None";
    } 
    // If the first prerequisite is not empty, output each prerequisite.
    else {
        // For each prerequisite in the prerequisite vector:
        for(size_t i = 0; i < current.prerequisites.size(); i++) {
            // Output the prerequisite course.
            if(i == current.prerequisites.size() - 1) {
                cout << current.prerequisites[i]; // No comma after the last prerequisite
            } else {
                cout << current.prerequisites[i] << ", ";
            }
        }
    }
    // End the line.
    cout << endl;
}


//============================================================================
// Function definitions
//============================================================================

/**
 * Load courses from a file into the binary search tree
 *
 * @param courseTree The binary search tree to load courses into
 * @param filename The name of the file containing course data
 */
void loadCourses(BinarySearchTree& courseTree, const string& filename) {
    // Open the file stream.
    ifstream file(filename);
    // Verify the file stream is open.
    if(!file.is_open()) {
        cerr << "Error: Could not open file " << filename << endl;
        return;
    }

    // Declare a string variable to hold each line.
    string courseStr;

    // Declare a vector of strings, courseVec.
    vector<string> courseVec;   

    // For each line in the file:
    while(getline(file, courseStr)){
        // 	Get the next line and store it in the string variable courseStr.
        // 	If the line is empty, continue to the next iteration.
        if(courseStr.empty()) {
            continue;
        }

        // 	Split the line by commas and store each part in courseVec.
        courseVec.clear(); // Clear the vector for new data
        stringstream ss(courseStr);
        string element;
        while(getline(ss, element, ',')) {
            // 	Trim whitespace from the token.
            element.erase(0, element.find_first_not_of(" \t"));
            element.erase(element.find_last_not_of(" \t") + 1);
            // 	Add the token to courseVec.
            courseVec.push_back(element);
        }
        
        // If the vector course length is at least 2:
        if(courseVec.size() >= 2) {
            // Declare an empty Course object, course with courseID, title, and prerequisite vector fields.
            Course course = Course();
            // Set the courseID field of course to the first element.
            course.courseId = courseVec[0];
            // 	Set the title field of course to the second element.
            course.title = courseVec[1];
            // 	For each of the remaining elements starting at index 2:
            for(size_t i = 2; i < courseVec.size(); i++) {
                // 	Add each element to the prerequisite vector field of course.
                course.prerequisites.push_back(courseVec[i]);
            }
                

            // 	Insert the course into courseTree using the root and courseID.
            courseTree.Insert(course);
            
        } else {
            continue; // Skip if not enough elements
        }
        // Clear the courseVec for the next line.
        courseVec.clear();
    }
    // Close the file stream.
    file.close();
}

/**
 * Print the menu for the course management system.
 */
void printMenu() {
    cout << endl;
    // Output "1. Load Data Structure” to the console.
    cout << "1. Load Data Structure" << endl;
    // Output “2. Print Course List” to the console.
    cout << "2. Print Course List" << endl;
    // Output “3. Print Course” to the console.
    cout << "3. Print Course" << endl;
    // Output “9. Exit” to the console.
    cout << "9. Exit" << "\n" << endl;
}

//============================================================================
// Main program logic
//============================================================================
/**
 * Run the main program logic.
 */
void runProgram() {
    // Create a BinanrySearchTree object named courseTree.
    BinarySearchTree courseTree = BinarySearchTree();
    // Declare a string variable named filename and set it to "CS 300 ABCU_Advising_Program_Input.csv".
    string filename = "CS 300 ABCU_Advising_Program_Input.csv";
    // Declare a string variable named courseId.
    string courseId;        
    // Declare an integer variable named option.
    int userOption = 0;
    // Welcome the user to the program.
    cout << endl;
    cout << "Welcome to the ABCU course planner." << endl;
    // Print the menu.
    printMenu();
    // While userOption is not equal to 9:
    while(userOption != 9) {
        // Output the menu prompt.
        cout << "What would you like to do? ";
        // Read the user input into userOption.
        cin >> userOption;

        // Check for invalid input
        if(cin.fail()) {
            cin.clear(); // Clear the error 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard invalid input
            cout << "Invalid option. Please try again." << endl;
            continue; // Go back to the input prompt
        }

        // Check the value of userOption.
        switch(userOption) {
            case 1: {
                // Load the courses from the csv file into the courseTree.
                loadCourses(courseTree, filename);
                // Output a message indicating that the courses have been loaded.
                cout << endl;
                cout << "Courses loaded successfully." << endl;
                break;
            }

            case 2: {
                // Output a message indicating that a sample schedule will be printed.
                cout << endl;
                cout << "Here is a sample schedule: " << endl;
                // Print the courses in alphanumerical order.
                courseTree.InOrderPrint();
                break;
            }

            case 3: {
                // Prompt user for course ID and print course details
                cout << endl;
                cout << "Enter course ID: ";
                cin >> courseId;
                transform(courseId.begin(), courseId.end(), courseId.begin(), ::toupper); // Convert to uppercase
                courseTree.printCourseDetails(courseTree, courseId);
                break;
            }

            case 9: {
                // Output a message indicating that the program is exiting.
                cout << endl;
                cout << "Exiting program." << endl;
                break;
            }

            default: {
                // Output an error message for invalid option.}
                cout << "Invalid option. Please try again." << endl;
                break;
            }
        }

        // If userOption is not equal to 9, print the menu again.
        if(userOption != 9) {
            printMenu();
        }
    }
}



int main(int argc, char* argv[]) {
    runProgram(); // Run the main program 
    return 0;
}