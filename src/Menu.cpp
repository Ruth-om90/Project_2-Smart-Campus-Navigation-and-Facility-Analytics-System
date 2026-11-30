#include "Menu.h"

#include "Facility.h"

#include <iostream>
#include <sstream>
#include <string>

namespace
{
enum class RequiredLineStatus
{
    Value,
    Empty,
    EndOfInput
};

bool readMenuChoice(
    const std::string& prompt,
    int minimum,
    int maximum,
    int& choice)
{
    std::cout << prompt;

    std::string line;
    if (!std::getline(std::cin, line))
    {
        return false;
    }


    std::istringstream input(line);
    int parsedChoice;
    char extraCharacter;

    if (!(input >> parsedChoice) ||
        (input >> extraCharacter) ||
        parsedChoice < minimum ||
        parsedChoice > maximum)
    {
        std::cout << "Invalid choice. Enter a number from "
                  << minimum << " to " << maximum << ".\n";
        return true;
    }

    choice = parsedChoice;
    return true;
}

RequiredLineStatus readRequiredLine(
    const std::string& prompt,
    std::string& value)
{
    std::cout << prompt;
    if (!std::getline(std::cin, value))
    {
        return RequiredLineStatus::EndOfInput;
    }

    value = trimWhitespace(value);
    if (value.empty())
    {
        std::cout << "Input cannot be empty.\n";
        return RequiredLineStatus::Empty;
    }

    return RequiredLineStatus::Value;
}

}

void displayMenu(
    CampusGraph& graph,
    FacilityHashTable& facilities,
    DepartmentTree& departments)
{
    while (true)
    {
        std::cout << "\nSmart Campus Navigation and Facility Analytics\n"
                  << "1. View all facilities\n"
                  << "2. Search facility by ID\n"
                  << "3. Search facility by name\n"
                  << "4. Search facility by category\n"
                  << "5. View campus graph\n"
                  << "6. Display graph counts and degrees\n"
                  << "7. Find reachable buildings (BFS)\n"
                  << "8. Find shortest path (BFS)\n"
                  << "9. Add department\n"
                  << "10. Search department\n"
                  << "11. Display department hierarchy\n"
                  << "12. Preorder traversal\n"
                  << "13. Postorder traversal\n"
                  << "14. Level-order traversal\n"
                  << "15. Department statistics\n"
                  << "16. Facility category report\n"
                  << "17. Graph connectivity report\n"
                  << "0. Exit\n";

        int choice = -1;
        if (!readMenuChoice("Choice: ", 0, 17, choice))
        {
            return;
        }

        switch (choice)
        {
        case 0:
            return;
        case 1:
            printFacilities(facilities, std::cout);
            break;
        case 2:
        {
            std::string id;
            const RequiredLineStatus status = readRequiredLine("Facility ID: ", id);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            const FacilityLookupResult result = facilities.lookup(id);
            if (result.status == FacilityLookupStatus::Found && result.facility != 0)
            {
                std::cout << "Found: " << result.facility->name
                          << " | " << result.facility->building
                          << " | " << result.facility->category << '\n';
            }
            else if (result.status == FacilityLookupStatus::InvalidFormat)
            {
                std::cout << "Invalid facility ID format. Use F followed by exactly three digits.\n";
            }
            else
            {
                std::cout << "Not found: no facility with ID "
                          << result.normalizedId << '\n';
            }
            break;
        }
        case 3:
        {
            std::string name;
            const RequiredLineStatus status = readRequiredLine("Facility name: ", name);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            searchFacilitiesByName(facilities, name, std::cout);
            break;
        }
        case 4:
        {
            std::string category;
            const RequiredLineStatus status = readRequiredLine("Facility category: ", category);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            searchFacilitiesByCategory(facilities, category, std::cout);
            break;
        }
        case 5:
            graph.displayGraph();
            break;
        case 6:
            graph.displayDegrees();
            break;
        case 7:
        {
            std::string start;
            const RequiredLineStatus status = readRequiredLine("Starting building: ", start);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            graph.BFS(start);
            break;
        }
        case 8:
        {
            std::string start;
            std::string destination;
            RequiredLineStatus status = readRequiredLine("Starting building: ", start);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            status = readRequiredLine("Destination building: ", destination);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            graph.shortestPath(start, destination);
            break;
        }
        case 9:
        {
            std::string name;
            RequiredLineStatus status = readRequiredLine("New department name: ", name);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            std::string parent;
            if (!departments.isEmpty())
            {
                status = readRequiredLine("Parent department name: ", parent);
                if (status == RequiredLineStatus::EndOfInput)
                {
                    return;
                }
                if (status == RequiredLineStatus::Empty)
                {
                    break;
                }
            }
            departments.addDepartment(name, parent);
            break;
        }
        case 10:
        {
            std::string name;
            const RequiredLineStatus status = readRequiredLine("Department name: ", name);
            if (status == RequiredLineStatus::EndOfInput)
            {
                return;
            }
            if (status == RequiredLineStatus::Empty)
            {
                break;
            }
            const DepartmentNode* department = departments.searchDepartment(name);
            if (department == 0)
            {
                std::cout << "Department not found.\n";
            }
            else
            {
                int depth = 0;
                const DepartmentNode* current = department;
                while (current->parent != 0)
                {
                    ++depth;
                    current = current->parent;
                }
                std::cout << "Department found: " << department->name
                          << " | Parent: "
                          << (department->parent == 0
                              ? "None"
                              : department->parent->name)
                          << " | Child count: " << department->children.size()
                          << " | Depth: " << depth << '\n';
            }
            break;
        }
        case 11:
            departments.displayHierarchy();
            break;
        case 12:
            departments.preorderTraversal();
            break;
        case 13:
            departments.postorderTraversal();
            break;
        case 14:
            departments.levelOrderTraversal();
            break;
        case 15:
            departments.displayStatistics();
            break;
        case 16:
            printFacilityCategoryReport(facilities, std::cout);
            break;
        case 17:
            graph.connectivityReport();
            break;
        default:
            break;
        }
    }
}
