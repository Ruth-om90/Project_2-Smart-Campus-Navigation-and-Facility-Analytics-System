
/*
 * File: DepartmentTree.cpp
 * Purpose: Implements the department general tree.
 * Author: Member C
 */

#include "DepartmentTree.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <cctype>
#include <string>

using namespace std;

// Removes whitespace from the beginning and end of a string.
static string trim(const string& text)
{
    size_t start = 0;
    size_t end = text.size();

    while (start < end &&
           isspace(static_cast<unsigned char>(text[start])))
    {
        start++;
    }

    while (end > start &&
           isspace(static_cast<unsigned char>(text[end - 1])))
    {
        end--;
    }

    return text.substr(start, end - start);
}

// Converts a string to uppercase for case-insensitive comparison.
static string normalize(const string& text)
{
    string result = trim(text);

    for (char& character : result)
    {
        character = static_cast<char>(
            toupper(static_cast<unsigned char>(character)));
    }

    return result;
}

// Creates a department node.
DepartmentNode::DepartmentNode(
    const string& departmentName,
    DepartmentNode* parentNode)
{
    name = departmentName;
    parent = parentNode;
}

// Creates an empty department tree.
DepartmentTree::DepartmentTree()
{
    root = nullptr;
}

// Releases all dynamically allocated tree nodes.
DepartmentTree::~DepartmentTree()
{
    deleteTree(root);
}

// Deletes a node and all its children recursively.
void DepartmentTree::deleteTree(DepartmentNode* current)
{
    if (current == nullptr)
    {
        return;
    }

    for (DepartmentNode* child : current->children)
    {
        deleteTree(child);
    }

    delete current;
}

// Checks whether the tree is empty.
bool DepartmentTree::isEmpty() const
{
    return root == nullptr;
}

// Searches recursively for a department.
DepartmentNode* DepartmentTree::findDepartment(
    DepartmentNode* current,
    const string& departmentName) const
{
    if (current == nullptr)
    {
        return nullptr;
    }

    if (normalize(current->name) == normalize(departmentName))
    {
        return current;
    }

    for (DepartmentNode* child : current->children)
    {
        DepartmentNode* result =
            findDepartment(child, departmentName);

        if (result != nullptr)
        {
            return result;
        }
    }

    return nullptr;
}

// Searches for a department by name.
DepartmentNode* DepartmentTree::searchDepartment(
    const string& departmentName) const
{
    if (trim(departmentName).empty())
    {
        return nullptr;
    }

    return findDepartment(root, departmentName);
}

// Adds a department to the tree.
bool DepartmentTree::addDepartment(
    const string& departmentName,
    const string& parentName)
{
    string cleanName = trim(departmentName);
    string cleanParent = trim(parentName);

    // Department names cannot be empty.
    if (cleanName.empty())
    {
        cout << "Error: Department name cannot be blank.\n";
        return false;
    }

    // Reject duplicate department names.
    if (searchDepartment(cleanName) != nullptr)
    {
        cout << "Error: Department already exists: "
             << cleanName << "\n";
        return false;
    }

    // The first department becomes the root.
    if (root == nullptr)
    {
        if (!cleanParent.empty() &&
            normalize(cleanParent) != "NONE")
        {
            cout << "Error: The root department cannot have a parent.\n";
            return false;
        }

        root = new DepartmentNode(cleanName);

        cout << "Root department added: "
             << cleanName << "\n";

        return true;
    }

    // Existing trees require a valid parent.
    if (cleanParent.empty() ||
        normalize(cleanParent) == "NONE")
    {
        cout << "Error: A valid parent department is required.\n";
        return false;
    }

    // Find the requested parent.
    DepartmentNode* parentNode =
        searchDepartment(cleanParent);

    if (parentNode == nullptr)
    {
        cout << "Error: Unknown parent department: "
             << cleanParent << "\n";
        return false;
    }

    // Create and attach the new department.
    DepartmentNode* newNode =
        new DepartmentNode(cleanName, parentNode);

    parentNode->children.push_back(newNode);

    cout << "Department added: "
         << cleanName << "\n";

    return true;
}

// Loads departments from a text file.
void DepartmentTree::loadFromFile(const string& filename)
{
    ifstream inputFile(filename);

    int accepted = 0;
    int rejected = 0;
    int lineNumber = 0;

    if (!inputFile.is_open())
    {
        cout << "Error: Cannot open file: "
             << filename << "\n";

        cout << filename
             << ": 0 accepted, 0 rejected\n";

        return;
    }

    string line;

    while (getline(inputFile, line))
    {
        lineNumber++;

        // Remove surrounding whitespace and Windows carriage returns.
        line = trim(line);

        // Ignore blank lines.
        if (line.empty())
        {
            continue;
        }

        // Ignore comment lines.
        if (line[0] == '#')
        {
            continue;
        }

        // Find the field delimiter.
        size_t delimiter = line.find('|');

        // Reject records without a delimiter.
        if (delimiter == string::npos)
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Incorrect field count.\n";

            rejected++;
            continue;
        }

        // Reject records containing additional delimiters.
        if (line.find('|', delimiter + 1) != string::npos)
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Too many fields.\n";

            rejected++;
            continue;
        }

        // Extract the department and parent names.
        string departmentName =
            trim(line.substr(0, delimiter));

        string parentName =
            trim(line.substr(delimiter + 1));

        // Reject empty required fields.
        if (departmentName.empty() || parentName.empty())
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Empty required field.\n";

            rejected++;
            continue;
        }

        // Reject duplicate department names.
        if (searchDepartment(departmentName) != nullptr)
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Duplicate department name: "
                 << departmentName << "\n";

            rejected++;
            continue;
        }

        // The first accepted record must be the root.
        if (root == nullptr)
        {
            if (normalize(parentName) != "NONE")
            {
                cout << "Warning: " << filename
                     << ", line " << lineNumber
                     << ": First department must have parent NONE.\n";

                rejected++;
                continue;
            }

            root = new DepartmentNode(departmentName);

            accepted++;
            continue;
        }

        // NONE is not allowed as a later parent.
        if (normalize(parentName) == "NONE")
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Unknown parent NONE.\n";

            rejected++;
            continue;
        }

        // The parent must already exist in the tree.
        DepartmentNode* parentNode =
            searchDepartment(parentName);

        if (parentNode == nullptr)
        {
            cout << "Warning: " << filename
                 << ", line " << lineNumber
                 << ": Unknown parent: "
                 << parentName << "\n";

            rejected++;
            continue;
        }

        // Create and attach the new department.
        DepartmentNode* newNode =
            new DepartmentNode(departmentName, parentNode);

        parentNode->children.push_back(newNode);

        accepted++;
    }

    inputFile.close();

    // Display loading summary.
    cout << filename << ": "
         << accepted << " accepted, "
         << rejected << " rejected\n";
}

// Displays the hierarchy with four spaces per depth.
void DepartmentTree::displayPreorderIndented(
    DepartmentNode* current,
    int depth) const
{
    if (current == nullptr)
    {
        return;
    }

    for (int i = 0; i < depth; i++)
    {
        cout << "    ";
    }

    cout << current->name << "\n";

    for (DepartmentNode* child : current->children)
    {
        displayPreorderIndented(child, depth + 1);
    }
}

// Displays the entire department hierarchy.
void DepartmentTree::displayHierarchy() const
{
    if (root == nullptr)
    {
        cout << "No departments are loaded.\n";
        return;
    }

    cout << "\nDepartment Hierarchy\n";

    displayPreorderIndented(root, 0);
}

// Preorder traversal: parent before children.
void DepartmentTree::preorder(DepartmentNode* current) const
{
    if (current == nullptr)
    {
        return;
    }

    cout << current->name << " ";

    for (DepartmentNode* child : current->children)
    {
        preorder(child);
    }
}

// Displays preorder traversal.
void DepartmentTree::preorderTraversal() const
{
    if (root == nullptr)
    {
        cout << "No departments are loaded.\n";
        return;
    }

    cout << "\nPreorder Traversal:\n";

    preorder(root);

    cout << "\n";
}

// Postorder traversal: children before parent.
void DepartmentTree::postorder(DepartmentNode* current) const
{
    if (current == nullptr)
    {
        return;
    }

    for (DepartmentNode* child : current->children)
    {
        postorder(child);
    }

    cout << current->name << " ";
}

// Displays postorder traversal.
void DepartmentTree::postorderTraversal() const
{
    if (root == nullptr)
    {
        cout << "No departments are loaded.\n";
        return;
    }

    cout << "\nPostorder Traversal:\n";

    postorder(root);

    cout << "\n";
}

// Displays departments using level-order traversal.
void DepartmentTree::levelOrderTraversal() const
{
    if (root == nullptr)
    {
        cout << "No departments are loaded.\n";
        return;
    }

    cout << "\nLevel-Order Traversal:\n";

    queue<DepartmentNode*> departmentQueue;

    departmentQueue.push(root);

    while (!departmentQueue.empty())
    {
        DepartmentNode* current =
            departmentQueue.front();

        departmentQueue.pop();

        cout << current->name << " ";

        for (DepartmentNode* child : current->children)
        {
            departmentQueue.push(child);
        }
    }

    cout << "\n";
}

// Counts all departments in the tree.
int DepartmentTree::countDepartments(
    DepartmentNode* current) const
{
    if (current == nullptr)
    {
        return 0;
    }

    int total = 1;

    for (DepartmentNode* child : current->children)
    {
        total += countDepartments(child);
    }

    return total;
}

// Counts leaf departments.
int DepartmentTree::countLeaves(
    DepartmentNode* current) const
{
    if (current == nullptr)
    {
        return 0;
    }

    // A node with no children is a leaf.
    if (current->children.empty())
    {
        return 1;
    }

    int total = 0;

    for (DepartmentNode* child : current->children)
    {
        total += countLeaves(child);
    }

    return total;
}

// Calculates tree height.
int DepartmentTree::calculateHeight(
    DepartmentNode* current) const
{
    // An empty tree has height -1 internally.
    if (current == nullptr)
    {
        return -1;
    }

    // A leaf has height 0.
    int maximumHeight = -1;

    for (DepartmentNode* child : current->children)
    {
        int childHeight = calculateHeight(child);

        if (childHeight > maximumHeight)
        {
            maximumHeight = childHeight;
        }
    }

    return maximumHeight + 1;
}

// Displays department tree statistics.
void DepartmentTree::displayStatistics() const
{
    if (root == nullptr)
    {
        cout << "\nDepartment Statistics\n";
        cout << "Total departments: 0\n";
        cout << "Leaf departments: 0\n";
        cout << "Tree height: N/A\n";

        return;
    }

    cout << "\nDepartment Statistics\n";

    cout << "Total departments: "
         << countDepartments(root) << "\n";

    cout << "Leaf departments: "
         << countLeaves(root) << "\n";

    cout << "Tree height: "
         << calculateHeight(root) << "\n";
}
