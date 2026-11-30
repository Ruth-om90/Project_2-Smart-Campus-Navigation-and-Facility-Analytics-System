
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "CampusGraph.h"
#include "Facility.h"
#include "FacilityHashTable.h"
#include "DepartmentTree.h"
#include "Menu.h"

using namespace std;

int main(int argc, char* argv[]) {
    string dataDir = "data";

    if (argc > 1) {
        dataDir = argv[1];
    }
    CampusGraph graph;
    FacilityHashTable facilities;
    DepartmentTree departments;

    graph.loadBuildings(dataDir + "/buildings.txt");
    graph.loadConnections(dataDir + "/connections.txt");

    vector<string> buildingNames;
    ifstream buildingFile(dataDir + "/buildings.txt");
    string buildingName;
    
    

    while (getline(buildingFile, buildingName)) {
        buildingName = trimWhitespace(buildingName);

        if (!buildingName.empty() && buildingName[0] != '#' &&
           graph.findBuilding(buildingName) != -1) {
           buildingNames.push_back(buildingName);
       }
    }

     loadFacilities(
        dataDir + "/facilities.txt",
        buildingNames,
        facilities,
        cout
    );


    departments.loadFromFile(dataDir + "/departments.txt");

    cout << "Welcome to the Smart Campus Navigation and Facility Analytics System!" << endl;

    displayMenu(graph, facilities, departments);

    cout << "Thank you for using the system!" << endl;

    return 0;
}

