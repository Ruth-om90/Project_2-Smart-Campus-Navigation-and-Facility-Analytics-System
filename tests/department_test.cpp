
/*
 * File: department_test.cpp
 * Purpose: Tests the DepartmentTree module.
 * Author: Member C
 */

#include "DepartmentTree.h"

#include <iostream>
#include <string>

using namespace std;

int main()
{
    DepartmentTree tree;

    cout << "\n===== LOADING DEPARTMENTS =====\n";

    tree.loadFromFile("data/departments.txt");

    cout << "\n===== HIERARCHY =====\n";
    tree.displayHierarchy();

    cout << "\n===== PREORDER =====\n";
    tree.preorderTraversal();

    cout << "\n===== POSTORDER =====\n";
    tree.postorderTraversal();

    cout << "\n===== LEVEL ORDER =====\n";
    tree.levelOrderTraversal();

    cout << "\n===== STATISTICS =====\n";
    tree.displayStatistics();

    cout << "\n===== SEARCH TEST =====\n";

    DepartmentNode* result =
        tree.searchDepartment("computer science");

    if (result != nullptr && result->name == "Computer Science")
    {
        cout << "[PASS] Case-insensitive department search\n";
    }
    else
    {
        cout << "[FAIL] Case-insensitive department search\n";
    }

    cout << "\n===== INVALID SEARCH TEST =====\n";

    DepartmentNode* missing =
        tree.searchDepartment("department does not exist");

    if (missing == nullptr)
    {
        cout << "[PASS] Nonexistent department search\n";
    }
    else
    {
        cout << "[FAIL] Nonexistent department search\n";
    }

    return 0;
}

