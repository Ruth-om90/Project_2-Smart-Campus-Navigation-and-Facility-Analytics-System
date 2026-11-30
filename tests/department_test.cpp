
/*
 * File: department_test.cpp
 * Purpose: Tests the DepartmentTree module.
 * Author: Member C
 */

#include "DepartmentTree.h"

#include <iostream>
#include <fstream>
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


    // TEST 1: Case-insensitive department search
    cout << "\n===== CASE-INSENSITIVE SEARCH TEST =====\n";

    DepartmentNode* result =
        tree.searchDepartment("computer science");

    if (result != nullptr &&
        result->name == "Computer Science")
    {
        cout << "[PASS] Case-insensitive department search\n";
    }
    else
    {
        cout << "[FAIL] Case-insensitive department search\n";
    }


    // TEST 2: Nonexistent department search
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


    // TEST 3: Duplicate department prevention
    cout << "\n===== DUPLICATE DEPARTMENT TEST =====\n";

    bool duplicateResult =
        tree.addDepartment("Computer Science", "Engineering");

    if (!duplicateResult)
    {
        cout << "[PASS] Duplicate department prevention\n";
    }
    else
    {
        cout << "[FAIL] Duplicate department prevention\n";
    }


    // TEST 4: Invalid department file records
    cout << "\n===== INVALID FILE RECORD TEST =====\n";

    ofstream invalidFile("data/invalid_departments_test.txt");

    if (!invalidFile.is_open())
    {
        cout << "[FAIL] Could not create invalid test file\n";
    }
    else
    {
        invalidFile << "University|NONE\n";
        invalidFile << "Engineering\n";
        invalidFile << "|University\n";
        invalidFile << "Science|\n";
        invalidFile << "Mathematics|University\n";

        invalidFile.close();

        DepartmentTree invalidTree;

        invalidTree.loadFromFile(
            "data/invalid_departments_test.txt");

        if (invalidTree.searchDepartment("Mathematics") != nullptr &&
            invalidTree.searchDepartment("Engineering") == nullptr &&
            invalidTree.searchDepartment("Science") == nullptr)
        {
            cout << "[PASS] Invalid department records rejected\n";
        }
        else
        {
            cout << "[FAIL] Invalid department records rejected\n";
        }
    }


    // TEST 5: Unknown parent validation
    cout << "\n===== UNKNOWN PARENT TEST =====\n";

    ofstream parentFile("data/unknown_parent_test.txt");

    if (!parentFile.is_open())
    {
        cout << "[FAIL] Could not create parent test file\n";
    }
    else
    {
        parentFile << "University|NONE\n";
        parentFile << "Engineering|Unknown Department\n";

        parentFile.close();

        DepartmentTree parentTree;

        parentTree.loadFromFile(
            "data/unknown_parent_test.txt");

        if (parentTree.searchDepartment("University") != nullptr &&
            parentTree.searchDepartment("Engineering") == nullptr)
        {
            cout << "[PASS] Unknown parent department rejected\n";
        }
        else
        {
            cout << "[FAIL] Unknown parent department rejected\n";
        }
    }


    // TEST 6: Invalid root validation
    cout << "\n===== INVALID ROOT TEST =====\n";

    ofstream rootFile("data/invalid_root_test.txt");

    if (!rootFile.is_open())
    {
        cout << "[FAIL] Could not create root test file\n";
    }
    else
    {
        rootFile << "Engineering|Unknown Parent\n";
        rootFile << "University|NONE\n";

        rootFile.close();

        DepartmentTree rootTree;

        rootTree.loadFromFile(
            "data/invalid_root_test.txt");

        if (rootTree.searchDepartment("University") != nullptr &&
            rootTree.searchDepartment("Engineering") == nullptr)
        {
            cout << "[PASS] Invalid root record rejected\n";
        }
        else
        {
            cout << "[FAIL] Invalid root record rejected\n";
        }
    }


    cout << "\n===== TESTING COMPLETE =====\n";

    return 0;
}
