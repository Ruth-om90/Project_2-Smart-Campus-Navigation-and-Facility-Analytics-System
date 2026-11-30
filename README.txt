Smart campus navigation and facility analytics system

Project overview

Smart campus navigation and facility analytics system is a C++ software
that helps organize the campus data and provides insight into the relationship
between the different buildings and facilities. Our group has divided the
project into three main sections; facility management, campus navigation and
department organization. Each section uses a different data structure to
manage information in an efficient manner. The purpose of this project is to
implement the data structures and algorithms covered in class in a real-world
application in the campus environment and to learn how to collaborate on a
project using GitHub.

Project features

1. Facility management – hash table

The facility management section manages campus facilities in a custom hash
table keyed by normalized ID. Separate chaining resolves collisions. Users
can list facilities, search by ID, exact name, or category, and view a
category report. Invalid records and duplicate IDs are rejected; the first
accepted record is retained.

2. Campus navigation – graph and BFS

The campus navigation section models the buildings and their connections as
an undirected and unweighted graph. The graph uses an adjacency list to
represent buildings and their neighboring locations.

The features include:

-loading buildings and connections from text files.
-displaying buildings and connections in input order.
-breadth first search and depth first search.
-finding shortest path between buildings using BFS.
-number of buildings, connections and reachability.
-finding isolated structures and connected components.
-finding duplicate connections, unknown buildings and capitalization issues.

3. Department organization – tree

The department hierarchy is stored as a general tree, so each department can
have any number of children. The Final version supports insertion, search,
hierarchy display, preorder, postorder, and level-order traversals, plus
department count, leaf count, and height statistics.

Technologies used:

-C++

-git and GitHub

-text files to store the input data

-PuTTY and unt cell server

-gnu C++ compiler (g++)

-vs code

-online C++ compilers

Project organization

Folders have been created in the project to separate the implementation,
data and test files.

Project_2-smart-campus-navigation-and-facility-analytics-system/

|

|-- include/

| |-- CampusGraph.h

| |-- DepartmentTree.h

| |-- Facility.h

| |-- FacilityHashTable.h

| |-- FileLoader.h

| |-- Menu.h

|

|-- src/

| |-- CampusGraph.cpp

| |-- DepartmentTree.cpp

| |-- Facility.cpp

| |-- FacilityHashTable.cpp

| |-- FileLoader.cpp

| |-- Main.cpp

| |-- Menu.cpp

|

|-- data/

| |-- buildings.txt

| |-- connections.txt

| |-- departments.txt

| |-- facilities.txt

|

|-- tests/

| |-- department_test.cpp

| |-- CampusGraphTest.cpp

| |-- FacilityTests.cpp

| |-- MenuTests.cpp

|

|-- testdata/

|   |-- graph_validation/

|   |-- crlf/
|   |-- empty/

|

|-- README.txt

|-- CONTRIBUTIONS.txt

|-- design_document.txt

|-- test_results.txt

(additional input files, test files and documentation may be present in
the repository.)

How to compile and run

The Smart Campus Navigation and Facility Analytics System is
written in C++ and uses the GNU C++ compiler (g++).

To compile and run the program, log into the UNT CELL server
and navigate to the main project directory containing the
src/, include/, and data/ folders.

Compile the full program using:

g++ -std=c++11 -Wall -Wextra -Iinclude src/*.cpp -o smartCampus

Run the program using:

./smartCampus

The program loads the following files from data/ by default:

- buildings.txt
- connections.txt
- facilities.txt
- departments.txt

An optional data directory can be supplied when running the program:

./smartCampus data

To run the program using custom test data:

./smartCampus testdata/graph_validation

./smartCampus testdata/crlf

./smartCampus testdata/empty

Missing data files are reported, but the program continues
running with the available records.

The program provides operations for:

- Facility listing and ID lookup
- Facility name and category searches
- Campus graph display and building degrees
- Breadth-First Search (BFS)
- Shortest-path calculations
- Department insertion and search
- Department hierarchy and tree traversals
- Department statistics
- Facility category reports
- Campus connectivity reports

Enter 0 to exit the program.

Final implementation overview

Facility hash table: FacilityHashTable uses separate chaining with an initial
capacity of 101 buckets. Facility IDs are trimmed and converted to uppercase
before validation, hashing, storage, and comparison. For each normalized ID
character c, the hash is updated as h = (h * 31 + unsigned-char(c)) modulo
the table capacity, starting with h = 0. The default capacity is 101. A
collision is counted once when an accepted, nonduplicate
ID is inserted into a bucket that is already nonempty. Duplicate or invalid
records do not increase the collision count. Chaining grows dynamically, so
the table does not impose a fixed maximum number of facilities. ID lookup uses
the table; complete name and category searches scan accepted records in file
order.

Facility category report: Categories are grouped without regard to case while
preserving the spelling of the first accepted category. The report shows each
category's count and percentage of all accepted facilities to one decimal
place, followed by the total. The empty case reports zero without dividing by
zero.

Campus graph and BFS: CampusGraph stores building names in a vector and
neighbor indices in an adjacency list. Every undirected connection is stored
at both endpoints, while totals count each connection once. Neighbor order is
preserved. BFS uses a queue, marks buildings visited when enqueued, and records
distance from the start. Shortest path also uses BFS and predecessor tracking;
neighbor insertion order resolves equal-length route ties. The connectivity
report includes the highest-degree buildings, isolated buildings, and
connected-component count.

Department tree: DepartmentTree is a general tree whose nodes store a parent
pointer and an insertion-ordered vector of children. It supports hierarchy
display, preorder, postorder, and queue-based level-order traversal. Search
reports the parent, direct-child count, and depth; statistics report total
departments, leaves, and height. The destructor recursively releases nodes.

File loading: Main.cpp selects data/ by default or accepts an optional data
directory argument, then loads buildings, connections, facilities, and
departments in that order. Each owning module validates its records and prints
load warnings and summaries. FileLoader.h/.cpp provides shared path and text
helpers; the current main and owning loaders perform their own path handling
and parsing.

The results of individual module tests and integrated program
tests are documented in test_results.txt.

The test programs can be built from the project root with:

g++ -std=c++11 -Iinclude src/Facility.cpp src/FacilityHashTable.cpp tests/FacilityTests.cpp -o facilityTests
g++ -std=c++11 -Iinclude src/CampusGraph.cpp tests/CampusGraphTest.cpp -o campusGraphTest
g++ -std=c++11 -Iinclude src/DepartmentTree.cpp tests/department_test.cpp -o departmentTests
g++ -std=c++11 -Iinclude src/CampusGraph.cpp src/DepartmentTree.cpp src/Facility.cpp src/FacilityHashTable.cpp src/Menu.cpp tests/MenuTests.cpp -o menuTests

Run each executable from the project root so its relative test-data paths
resolve correctly.

Campus graph example

In the campus graph given above, we have seven buildings connected by six
undirected connections.

For BFS starting from the library, BFS algorithm recognizes six accessible
buildings. The observatory building is not accessible because there are no
connections from the observatory building to other buildings.

For example, the shortest path between the library and the engineering
building will be:

Library
Student union
Science building
Engineering building
Total connections: 3

The connectivity report provides additional information about the campus
graph, including:

Campus connectivity report:

Total buildings: 7
Total connections: 6

Highest degree buildings:

Student union (3)

Isolated buildings:

Observatory
Connected components: 2

These findings illustrate how the graph can be utilized in order
to comprehend campus links and find reachable places.

Testing and validation

Testing was one of the key steps in the project's development. Tests
were implemented for each module to verify that the data structures
and algorithms of each module provide the required output.

Facilities hash table tests were conducted on:

-collision resolution
-duplicate facilities IDs
-ID normalization
-invalid records

Campus graph tests were conducted on:

-loading the correct number of buildings and connections;
-BFS execution from connected and unconnected buildings;
-building search with varying capitalization and surrounding spaces;
-avoiding duplicate buildings and connections;
-dealing with unknown buildings and invalid connections;
-searching the shortest path between connected buildings;
-unification of unrelated buildings and same starting/ending buildings;
-measuring connectivity properties in graphs.

The test on the campus graph produced the anticipated results, including
7 buildings, 6 connections, and 2 connected components. Other test
information is described in the test documentation for the project.

Team contributions

Ruth Omoyi – facility management

Overseeing the development of facility records and hash table. Her
tasks include validation of facility ID, polynomial hash function,
separate chaining, handling of collisions, and testing of facility methods.

Janiya Maduagwu – campus navigation

Responsible for designing and implementing functionality related to
the graph of the campus and its navigation. This covers the adjacency
list representation of graphs, traversal algorithms BFS and DFS,
shortest paths finding, graph measures, connectedness check and testing.

Michaela Bosmans – department organization

Assigned the task of designing the tree structure for the departments
section in order to aid in the organization of department information
withinthe campus. Assigned the duty of designing the tree, writing the
insertionalgorithm for adding department information to the tree,
searching algorithm for locating specific department, and traversal of
the tree in order to display department information.

Conclusion

Smart campus navigation and facility analytics system demonstrates the
use of several data structures for different purposes within one project.
Hash table is employed for managing records of facilities, the graph for
navigation within the campus, while the tree is used for handling information
related to departments. This project helped us as a team gain experience
in division of programming tasks, testing each component independently,
and usage of GitHub for managing changes in the repository.
