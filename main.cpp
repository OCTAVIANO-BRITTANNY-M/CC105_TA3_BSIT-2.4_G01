#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <queue>
#include <utility>
#include <algorithm>
#include <limits>
#include <iomanip>

using namespace std;

const int WIDTH = 90;
const int LOCATION_WIDTH = 18;

const string TITLE_STYLE = "\033[1;97m";
const string RESET_STYLE = "\033[0m";

void line(char symbol = '=') {
    cout << string(WIDTH, symbol) << "\n";
}

void centerText(const string& text) {
    int spaces = (WIDTH - static_cast<int>(text.length())) / 2;
    if (spaces < 0) spaces = 0;
    cout << string(spaces, ' ') << text << "\n";
}

void heading(const string& text) {
    cout << "\n";
    line('=');

    int spaces = (WIDTH - static_cast<int>(text.length())) / 2;
    if (spaces < 0) spaces = 0;

    cout << string(spaces, ' ')
         << TITLE_STYLE << text << RESET_STYLE << "\n";

    line('=');
}

void subheading(const string& text) {
    cout << "\n";
    line('-');

    int spaces = (WIDTH - static_cast<int>(text.length())) / 2;
    if (spaces < 0) spaces = 0;

    cout << string(spaces, ' ')
         << TITLE_STYLE << text << RESET_STYLE << "\n";

    line('-');
}

void printField(const string& label, const string& value) {
    cout << left << setw(22) << label << ": " << value << "\n";
}

void printField(const string& label, int value) {
    cout << left << setw(22) << label << ": " << value << "\n";
}

struct AssetData {
    int id;
    string name;
    string location;
    string status;
};

struct RequestData {
    string requestId;
    int assetId;
    int urgency;
    int arrivalOrder;
};

int readInt() {
    int value;

    while (!(cin >> value)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    return value;
}

int findAssetIndex(const vector<AssetData>& assets, int assetID) {
    for (int i = 0; i < (int)assets.size(); i++) {
        if (assets[i].id == assetID)
            return i;
    }

    return -1;
}

string getLocationName(char location);

struct BSTNode {
    int id;
    BSTNode* left;
    BSTNode* right;

    BSTNode(int value) {
        id = value;
        left = nullptr;
        right = nullptr;
    }
};

class BinarySearchTree {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, int id) {
        if (node == nullptr)
            return new BSTNode(id);

        if (id < node->id)
            node->left = insertNode(node->left, id);
        else if (id > node->id)
            node->right = insertNode(node->right, id);

        return node;
    }

    BSTNode* searchNode(BSTNode* node, int id) const {
        if (node == nullptr || node->id == id)
            return node;

        if (id < node->id)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    void inorder(BSTNode* node) const {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << node->id << " ";
        inorder(node->right);
    }

    void deleteTree(BSTNode* node) {
        if (node == nullptr)
            return;

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    BinarySearchTree() {
        root = nullptr;
    }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    ~BinarySearchTree() {
        deleteTree(root);
    }

    void insert(int id) {
        root = insertNode(root, id);
    }

    bool search(int id) const {
        return searchNode(root, id) != nullptr;
    }

    void displayInOrder() const {
        inorder(root);
        cout << endl;
    }
};

class HashTable {
private:
    static const int TABLE_SIZE = 10;
    vector<vector<int>> table;

    int hashFunction(int id) const {
        return id % TABLE_SIZE;
    }

public:
    HashTable() {
        table.resize(TABLE_SIZE);
    }

    void insert(int id) {
        int index = hashFunction(id);

        for (int value : table[index]) {
            if (value == id)
                return;
        }

        table[index].push_back(id);
    }

    bool search(int id) const {
        int index = hashFunction(id);

        for (int value : table[index]) {
            if (value == id)
                return true;
        }

        return false;
    }

    void display() const {
        heading("HASH TABLE");

        cout << left
             << setw(14) << "INDEX"
             << setw(28) << "ASSET IDS"
             << "COLLISION STATUS\n";

        line('-');

        for (int i = 0; i < TABLE_SIZE; i++) {
            cout << left << setw(14) << i;

            if (table[i].empty()) {
                cout << left << setw(28) << "Empty";
            }
            else {
                string values;

                for (size_t j = 0; j < table[i].size(); j++) {
                    values += to_string(table[i][j]);

                    if (j + 1 < table[i].size())
                        values += " -> ";
                }

                cout << left << setw(28) << values;
            }

            if (table[i].size() > 1)
                cout << "COLLISION DETECTED";
            else
                cout << "No collision";

            cout << "\n";
        }

        line('-');

        cout << "\nCollision demonstration:\n";
        cout << "Asset ID 105: Hash Index = 5\n";
        cout << "Asset ID 205: Hash Index = 5\n";
        cout << "Both IDs are stored in the same bucket using separate chaining.\n";
    }
};

void displayAssets(const vector<AssetData>& assets) {
    heading("STREETLIGHT ASSETS");

    cout << left
         << setw(10) << "ASSET ID"
         << setw(34) << "ASSET NAME"
         << setw(16) << "LOCATION"
         << "STATUS\n";

    line('-');

    for (const auto& asset : assets) {
        cout << left
             << setw(10) << asset.id
             << setw(34) << asset.name
             << setw(16) << asset.location
             << asset.status << "\n";
    }

    line('-');
    cout << "Total assets: " << assets.size() << "\n";
}

void displayAsset(const AssetData& asset) {
    subheading("ASSET DETAILS");

    printField("Asset ID", asset.id);
    printField("Name", asset.name);
    printField("Location", asset.location);
    printField("Status", asset.status);
}

void updateAssetStatus(vector<AssetData>& assets) {
    heading("UPDATE ASSET STATUS");

    cout << "Enter Asset ID: ";
    int assetID = readInt();

    int index = findAssetIndex(assets, assetID);

    if (index == -1) {
        subheading("UPDATE FAILED");
        cout << "The entered Asset ID does not exist.\n";
        return;
    }

    string previousStatus = assets[index].status;

    subheading("CURRENT ASSET INFORMATION");

    printField("Asset ID", assets[index].id);
    printField("Asset Name", assets[index].name);

    printField(
        "Location",
        assets[index].location + " - " +
        getLocationName(assets[index].location[0])
    );

    printField("Current Status", previousStatus);

    subheading("SELECT NEW STATUS");

    cout << "1. Operational\n";
    cout << "2. Needs Repair\n";
    cout << "3. Service Dispatched\n";

    cout << "\nEnter your choice: ";

    int choice = readInt();

    switch (choice) {
        case 1:
            assets[index].status = "Operational";
            break;

        case 2:
            assets[index].status = "Needs Repair";
            break;

        case 3:
            assets[index].status = "Service Dispatched";
            break;

        default:
            cout << "\nInvalid status choice. No changes were made.\n";
            return;
    }

    subheading("STATUS UPDATE SUCCESSFUL");

    printField("Asset ID", assets[index].id);
    printField("Asset Name", assets[index].name);
    printField("Previous Status", previousStatus);
    printField("Updated Status", assets[index].status);

    cout << "\nThe asset record has been updated successfully.\n";
}

void addAsset(
    vector<AssetData>& assets,
    BinarySearchTree& bst,
    HashTable& hashTable
) {
    heading("ADD NEW ASSET");

    AssetData newAsset;

    cout << "Enter Asset ID: ";
    newAsset.id = readInt();

    if (newAsset.id <= 0) {
        cout << "\nAsset ID must be positive.\n";
        return;
    }

    if (findAssetIndex(assets, newAsset.id) != -1) {
        cout << "\nDuplicate Asset ID. Insertion rejected.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter Asset Name: ";
    getline(cin, newAsset.name);

    if (newAsset.name.empty()) {
        cout << "\nAsset name cannot be empty.\n";
        return;
    }

    cout << "Enter Location (A-G): ";
    getline(cin, newAsset.location);

    if (newAsset.location.length() != 1 ||
        newAsset.location[0] < 'A' ||
        newAsset.location[0] > 'G') {
        cout << "\nInvalid location. Use A, B, C, D, E, F, or G.\n";
        return;
    }

    cout << "Enter Status: ";
    getline(cin, newAsset.status);

    if (newAsset.status.empty()) {
        cout << "\nAsset status cannot be empty.\n";
        return;
    }

    assets.push_back(newAsset);
    bst.insert(newAsset.id);
    hashTable.insert(newAsset.id);

    cout << "\nAsset successfully added to the records and indexes.\n";

    displayAsset(newAsset);
}

void searchBST(
    const vector<AssetData>& assets,
    const BinarySearchTree& bst
) {
    heading("BINARY SEARCH TREE");

    cout << "Enter Asset ID to search: ";
    int id = readInt();

    if (bst.search(id)) {
        int index = findAssetIndex(assets, id);

        if (index != -1) {
            subheading("SEARCH RESULT");
            cout << "Asset found in the BST.\n";
            displayAsset(assets[index]);
        }
    }
    else {
        cout << "\nAsset ID not found in the BST.\n";
    }
}

void searchHash(
    const vector<AssetData>& assets,
    const HashTable& hashTable
) {
    heading("HASH TABLE SEARCH");

    cout << "Enter Asset ID to search: ";
    int id = readInt();

    if (hashTable.search(id)) {
        int index = findAssetIndex(assets, id);

        if (index != -1) {
            subheading("SEARCH RESULT");
            cout << "Asset found in the Hash Table.\n";
            displayAsset(assets[index]);
        }
    }
    else {
        cout << "\nAsset ID not found in the Hash Table.\n";
    }
}

void compareLookup(
    const vector<AssetData>& assets,
    const BinarySearchTree& bst,
    const HashTable& hashTable
) {
    heading("BST AND HASH TABLE LOOKUP COMPARISON");

    cout << "Enter Asset ID to search in both structures: ";

    int id = readInt();

    bool bstFound = bst.search(id);
    bool hashFound = hashTable.search(id);

    subheading("SEARCH RESULTS");

    printField(
        "BST Search",
        bstFound ? "FOUND" : "NOT FOUND"
    );

    printField(
        "Hash Table Search",
        hashFound ? "FOUND" : "NOT FOUND"
    );

    if (bstFound && hashFound) {
        int index = findAssetIndex(assets, id);

        if (index != -1) {
            subheading("MATCHING ASSET RECORD");
            displayAsset(assets[index]);
        }
    }

    subheading("LOOKUP VERIFICATION");

    if (bstFound == hashFound) {
        cout << "Both indexes returned matching search results.\n";
        cout << "The asset indexes are synchronized.\n";
    }
    else {
        cout << "WARNING: The search results do not match.\n";
        cout << "Check the asset records and indexes.\n";
    }
}

bool assetNameOrder(const AssetData& a, const AssetData& b) {
    if (a.name != b.name)
        return a.name < b.name;

    return a.id < b.id;
}

void bubbleSort(vector<AssetData>& arr, int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < (int)arr.size() - 1; i++) {
        for (int j = 0; j < (int)arr.size() - i - 1; j++) {
            comparisons++;

            if (assetNameOrder(arr[j + 1], arr[j]))
                swap(arr[j], arr[j + 1]);
        }
    }
}

void selectionSort(vector<AssetData>& arr, int& comparisons) {
    comparisons = 0;

    for (int i = 0; i < (int)arr.size() - 1; i++) {
        int minIndex = i;

        for (int j = i + 1; j < (int)arr.size(); j++) {
            comparisons++;

            if (assetNameOrder(arr[j], arr[minIndex]))
                minIndex = j;
        }

        if (minIndex != i)
            swap(arr[i], arr[minIndex]);
    }
}

void displaySortedAssets(const vector<AssetData>& assets) {
    cout << left
         << setw(12) << "ASSET ID"
         << setw(36) << "ASSET NAME"
         << setw(16) << "LOCATION"
         << "STATUS\n";

    line('-');

    for (const auto& asset : assets) {
        cout << left
             << setw(12) << asset.id
             << setw(36) << asset.name
             << setw(16) << asset.location
             << asset.status << "\n";
    }

    line('-');
}

void compareSorting(const vector<AssetData>& assets) {
    heading("SORTING ALGORITHM COMPARISON");

    vector<AssetData> bubbleData = assets;
    vector<AssetData> selectionData = assets;

    int bubbleComparisons = 0;
    int selectionComparisons = 0;

    bubbleSort(bubbleData, bubbleComparisons);
    selectionSort(selectionData, selectionComparisons);

    subheading("BUBBLE SORT RESULTS");

    displaySortedAssets(bubbleData);

    cout << "\nComparisons: " << bubbleComparisons << "\n";
    cout << "Sorting order: Asset Name, then Asset ID.\n";

    subheading("SELECTION SORT RESULTS");

    displaySortedAssets(selectionData);

    cout << "\nComparisons: " << selectionComparisons << "\n";
    cout << "Sorting order: Asset Name, then Asset ID.\n";

    subheading("COMPARISON SUMMARY");

    printField("Bubble Sort comparisons", bubbleComparisons);
    printField("Selection Sort comparisons", selectionComparisons);

    if (bubbleComparisons < selectionComparisons)
        cout << "Bubble Sort used fewer comparisons.\n";
    else if (selectionComparisons < bubbleComparisons)
        cout << "Selection Sort used fewer comparisons.\n";
    else
        cout << "Both algorithms used the same number of comparisons.\n";

    cout << "\nBoth sorting algorithms use the same sorting criteria.\n";
}

bool higherPriority(const RequestData& a, const RequestData& b) {
    if (a.urgency != b.urgency)
        return a.urgency > b.urgency;

    return a.arrivalOrder < b.arrivalOrder;
}

void enqueueRequest(
    vector<RequestData>& heap,
    const RequestData& request
) {
    heap.push_back(request);

    int child = (int)heap.size() - 1;

    while (child > 0) {
        int parent = (child - 1) / 2;

        if (higherPriority(heap[child], heap[parent])) {
            swap(heap[child], heap[parent]);
            child = parent;
        }
        else {
            break;
        }
    }
}

RequestData dequeueRequest(vector<RequestData>& heap) {
    RequestData highest = heap[0];

    if (heap.size() == 1) {
        heap.pop_back();
        return highest;
    }

    heap[0] = heap.back();
    heap.pop_back();

    int parent = 0;
    int size = (int)heap.size();

    while (true) {
        int leftChild = 2 * parent + 1;
        int rightChild = 2 * parent + 2;
        int highestChild = parent;

        if (leftChild < size &&
            higherPriority(heap[leftChild], heap[highestChild])) {
            highestChild = leftChild;
        }

        if (rightChild < size &&
            higherPriority(heap[rightChild], heap[highestChild])) {
            highestChild = rightChild;
        }

        if (highestChild != parent) {
            swap(heap[parent], heap[highestChild]);
            parent = highestChild;
        }
        else {
            break;
        }
    }

    return highest;
}

void peekRequest(const vector<RequestData>& heap) {
    if (heap.empty()) {
        cout << "\nNo pending service requests.\n";
        return;
    }

    heading("NEXT PRIORITY REQUEST");

    printField("Request ID", heap[0].requestId);
    printField("Asset ID", heap[0].assetId);
    printField("Urgency", heap[0].urgency);
    printField("Arrival Order", heap[0].arrivalOrder);
}

void displayPriorityQueue(vector<RequestData> heap) {
    if (heap.empty()) {
        cout << "\nNo pending service requests.\n";
        return;
    }

    heading("SERVICE REQUEST PRIORITY QUEUE");

    cout << left
         << setw(18) << "REQUEST ID"
         << setw(14) << "ASSET ID"
         << setw(14) << "URGENCY"
         << "ARRIVAL ORDER\n";

    line('-');

    while (!heap.empty()) {
        RequestData request = dequeueRequest(heap);

        cout << left
             << setw(18) << request.requestId
             << setw(14) << request.assetId
             << setw(14) << request.urgency
             << request.arrivalOrder << "\n";
    }

    line('-');
}

int findLocationIndex(
    const vector<char>& locations,
    char location
) {
    for (int i = 0; i < (int)locations.size(); i++) {
        if (locations[i] == location)
            return i;
    }

    return -1;
}

bool findRoute(
    const vector<char>& locations,
    const vector<pair<char, char>>& links,
    char start,
    char destination,
    vector<char>& path
) {
    int startIndex = findLocationIndex(locations, start);
    int destinationIndex = findLocationIndex(locations, destination);

    if (startIndex == -1 || destinationIndex == -1)
        return false;

    int size = (int)locations.size();

    vector<vector<int>> graph(size);

    for (const auto& link : links) {
        int first = findLocationIndex(locations, link.first);
        int second = findLocationIndex(locations, link.second);

        if (first != -1 && second != -1) {
            graph[first].push_back(second);
            graph[second].push_back(first);
        }
    }

    vector<bool> visited(size, false);
    vector<int> parent(size, -1);

    queue<int> q;

    visited[startIndex] = true;
    q.push(startIndex);

    while (!q.empty()) {
        int current = q.front();
        q.pop();

        if (current == destinationIndex)
            break;

        for (int neighbor : graph[current]) {
            if (!visited[neighbor]) {
                visited[neighbor] = true;
                parent[neighbor] = current;
                q.push(neighbor);
            }
        }
    }

    if (!visited[destinationIndex])
        return false;

    path.clear();

    int current = destinationIndex;

    while (current != -1) {
        path.push_back(locations[current]);
        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return true;
}

string getLocationName(char location) {
    switch (location) {
        case 'A': return "Lighting Depot";
        case 'B': return "Mabini Avenue";
        case 'C': return "Public Plaza";
        case 'D': return "School Crossing";
        case 'E': return "Market Road";
        case 'F': return "Riverside Walk";
        case 'G': return "Closed Footbridge";
        default: return "Unknown Location";
    }
}

string fitText(const string& text, int width) {
    if ((int)text.length() > width)
        return text.substr(0, width);

    int leftSpaces = (width - (int)text.length()) / 2;
    int rightSpaces = width - (int)text.length() - leftSpaces;

    return string(leftSpaces, ' ') + text +
           string(rightSpaces, ' ');
}

void displayRouteMap(const vector<char>& path) {
    if (path.empty())
        return;

    int count = (int)path.size();

    vector<string> firstLines;
    vector<string> secondLines;

    for (char location : path) {
        string name = getLocationName(location);

        size_t split = name.find(' ');

        string first;
        string second;

        if (split == string::npos) {
            first = name;
            second = "";
        }
        else {
            first = name.substr(0, split);
            second = name.substr(split + 1);
        }

        firstLines.push_back(first);
        secondLines.push_back(second);
    }

    string boxLine;

    for (int i = 0; i < count; i++) {
        boxLine += fitText(
            "[ " + string(1, path[i]) + " ]",
            LOCATION_WIDTH
        );
    }

    cout << "\n";

    centerText(boxLine);

    string nameLine1;
    string nameLine2;

    for (int i = 0; i < count; i++) {
        nameLine1 += fitText(firstLines[i], LOCATION_WIDTH);
        nameLine2 += fitText(secondLines[i], LOCATION_WIDTH);
    }

    centerText(nameLine1);
    centerText(nameLine2);

    cout << "\n";
}

void addServiceRequest(
    vector<RequestData>& heap,
    const vector<AssetData>& assets,
    vector<string>& requestIDs,
    int& arrivalCounter
) {
    heading("ADD SERVICE REQUEST");

    RequestData request;

    subheading("REQUEST INFORMATION");

    cout << "Enter Request ID: ";
    cin >> request.requestId;

    if (request.requestId.empty()) {
        cout << "\nRequest ID cannot be empty.\n";
        return;
    }

    for (const string& existingID : requestIDs) {
        if (existingID == request.requestId) {
            cout << "\nRequest ID already exists. Insertion rejected.\n";
            return;
        }
    }

    cout << "Enter Asset ID: ";
    request.assetId = readInt();

    int assetIndex = findAssetIndex(assets, request.assetId);

    if (assetIndex == -1) {
        cout << "\nAsset ID does not exist in the records.\n";
        return;
    }

    if (assets[assetIndex].status == "Service Dispatched") {
        cout << "\nThis asset already has a dispatched service status.\n";
        return;
    }

    if (assets[assetIndex].location.length() != 1 ||
        assets[assetIndex].location[0] < 'A' ||
        assets[assetIndex].location[0] > 'G') {
        cout << "\nAsset location is invalid.\n";
        return;
    }

    subheading("SELECTED ASSET");

    printField("Asset ID", assets[assetIndex].id);
    printField("Asset Name", assets[assetIndex].name);

    printField(
        "Location",
        assets[assetIndex].location + " - " +
        getLocationName(assets[assetIndex].location[0])
    );

    printField("Current Status", assets[assetIndex].status);

    subheading("REQUEST PRIORITY");

    cout << "Enter Urgency Level (1-5): ";
    request.urgency = readInt();

    if (request.urgency < 1 || request.urgency > 5) {
        cout << "\nUrgency level must be between 1 and 5.\n";
        return;
    }

    request.arrivalOrder = arrivalCounter + 1;

    enqueueRequest(heap, request);

    arrivalCounter++;
    requestIDs.push_back(request.requestId);

    subheading("REQUEST ADDED SUCCESSFULLY");

    printField("Request ID", request.requestId);
    printField("Asset ID", request.assetId);
    printField("Asset Name", assets[assetIndex].name);

    printField(
        "Service Location",
        assets[assetIndex].location + " - " +
        getLocationName(assets[assetIndex].location[0])
    );

    printField("Current Status", assets[assetIndex].status);
    printField("Urgency Level", request.urgency);
    printField("Arrival Order", request.arrivalOrder);

    cout << "\nThe service request has been added to the priority queue.\n";
}

bool showRoute(
    const vector<AssetData>& assets,
    const vector<RequestData>& heap,
    const vector<char>& locations,
    const vector<pair<char, char>>& links
) {
    heading("BFS SHORTEST ROUTE PREVIEW");

    if (heap.empty()) {
        cout << "\nNo pending service requests.\n";
        return false;
    }

    RequestData nextRequest = heap[0];

    int assetIndex = findAssetIndex(assets, nextRequest.assetId);

    if (assetIndex == -1) {
        cout << "\nAsset not found.\n";
        return false;
    }

    if (assets[assetIndex].location.length() != 1) {
        cout << "\nInvalid asset location.\n";
        return false;
    }

    char destination = assets[assetIndex].location[0];

    if (findLocationIndex(locations, destination) == -1) {
        cout << "\nInvalid destination location.\n";
        return false;
    }

    vector<char> path;

    bool reachable = findRoute(
        locations,
        links,
        'A',
        destination,
        path
    );

    subheading("SERVICE REQUEST DETAILS");

    printField("Request ID", nextRequest.requestId);

    string priorityText = to_string(nextRequest.urgency) + " - ";

    if (nextRequest.urgency == 5)
        priorityText += "HIGH";
    else if (nextRequest.urgency == 4)
        priorityText += "URGENT";
    else if (nextRequest.urgency == 3)
        priorityText += "MEDIUM";
    else if (nextRequest.urgency == 2)
        priorityText += "LOW";
    else
        priorityText += "NORMAL";

    printField("Priority Level", priorityText);
    printField("Arrival Order", nextRequest.arrivalOrder);

    subheading("ASSET INFORMATION");

    printField("Asset ID", assets[assetIndex].id);
    printField("Asset Name", assets[assetIndex].name);
    printField("Asset Status", assets[assetIndex].status);

    subheading("SERVICE DESTINATION");

    printField("Dispatch From", "A - Lighting Depot");

    printField(
        "Service Location",
        string(1, destination) + " - " +
        getLocationName(destination)
    );

    subheading("OPTIMAL ROUTE");

    if (!reachable) {
        cout << "\nThe destination is unreachable from the depot.\n";

        subheading("ROUTE SUMMARY");

        printField("Total Locations", 0);
        printField("Total Road Connections", 0);
        printField("Route Distance", "Unavailable");
        printField("Route Status", "UNREACHABLE");

        cout << "\nThe request will remain pending.\n";
        return false;
    }

    displayRouteMap(path);

    subheading("ROUTE SUMMARY");

    int roadLinks = (int)path.size() - 1;

    printField("Total Locations", (int)path.size());
    printField("Total Road Connections", roadLinks);

    printField(
        "Route Distance",
        to_string(roadLinks) + " road links"
    );

    printField("Route Status", "REACHABLE");

    return true;
}

void dispatchRequest(
    vector<RequestData>& heap,
    vector<AssetData>& assets,
    const vector<char>& locations,
    const vector<pair<char, char>>& links
) {
    if (heap.empty()) {
        heading("DISPATCH SERVICE REQUEST");
        cout << "\nNo pending requests to dispatch.\n";
        return;
    }

    heading("DISPATCH SERVICE REQUEST");

    subheading("HIGHEST-PRIORITY REQUEST");

    printField("Request ID", heap[0].requestId);
    printField("Asset ID", heap[0].assetId);
    printField("Urgency Level", heap[0].urgency);
    printField("Arrival Order", heap[0].arrivalOrder);

    cout << "\nChecking the highest-priority request...\n";

    if (!showRoute(assets, heap, locations, links)) {
        subheading("DISPATCH CANCELLED");
        cout << "The request remains in the priority queue.\n";
        return;
    }

    RequestData dispatched = dequeueRequest(heap);

    int assetIndex = findAssetIndex(assets, dispatched.assetId);

    if (assetIndex == -1) {
        enqueueRequest(heap, dispatched);
        cout << "\nAsset not found. Request restored to the queue.\n";
        return;
    }

    string previousStatus = assets[assetIndex].status;

    assets[assetIndex].status = "Service Dispatched";

    subheading("DISPATCH SUCCESSFUL");

    printField("Request ID", dispatched.requestId);
    printField("Asset ID", dispatched.assetId);
    printField("Asset Name", assets[assetIndex].name);
    printField("Previous Status", previousStatus);
    printField("Updated Status", assets[assetIndex].status);

    subheading("UPDATED ASSET RECORD");

    displayAsset(assets[assetIndex]);

    cout << "\nThe service request has been dispatched successfully.\n";
    cout << "The updated asset status is reflected in the asset records.\n";
}

bool loadLocations(const string& filename, vector<char>& locations, vector<pair<char, char>>& links) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    string lineStr, mode;
    while (getline(file, lineStr)) {
        if (lineStr.empty()) continue;
        if (lineStr == "LOCATIONS" || lineStr == "LINKS") {
            mode = lineStr;
            continue;
        }
        stringstream ss(lineStr);
        string part1, part2;
        if (getline(ss, part1, ',') && getline(ss, part2)) {
            if (mode == "LOCATIONS" && !part1.empty()) {
                locations.push_back(part1[0]);
            } else if (mode == "LINKS" && !part1.empty() && !part2.empty()) {
                links.push_back({part1[0], part2[0]});
            }
        }
    }
    return !locations.empty();
}

bool loadAssets(const string& filename, vector<AssetData>& assets) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    string lineStr;
    while (getline(file, lineStr)) {
        if (lineStr.empty()) continue;
        stringstream ss(lineStr);
        string idStr, name, loc, status;
        if (getline(ss, idStr, ',') && getline(ss, name, ',') &&
            getline(ss, loc, ',') && getline(ss, status)) {
            assets.push_back({stoi(idStr), name, loc, status});
        }
    }
    return !assets.empty();
}

bool loadRequests(const string& filename, vector<RequestData>& requests) {
    ifstream file(filename);
    if (!file.is_open()) return false;

    string lineStr;
    while (getline(file, lineStr)) {
        if (lineStr.empty()) continue;
        stringstream ss(lineStr);
        string reqId, assetIdStr, urgStr, arrStr;
        if (getline(ss, reqId, ',') && getline(ss, assetIdStr, ',') &&
            getline(ss, urgStr, ',') && getline(ss, arrStr)) {
            requests.push_back({reqId, stoi(assetIdStr), stoi(urgStr), stoi(arrStr)});
        }
    }
    return !requests.empty();
}

int main() {
    vector<char> locations;
    vector<pair<char, char>> links;
    vector<AssetData> assets;
    vector<RequestData> initialRequests;

    if (!loadLocations("data/locations.txt", locations, links) ||
        !loadAssets("data/assets.txt", assets) ||
        !loadRequests("data/requests.txt", initialRequests)) {
        cout << "Warning: Could not load data/ files. Using built-in fallback dataset.\n";
        locations = {'A', 'B', 'C', 'D', 'E', 'F', 'G'};
        links = {{'A', 'B'}, {'B', 'C'}, {'C', 'D'}, {'D', 'E'}, {'E', 'F'}, {'A', 'E'}};
        assets = {
            {101, "LED Lamp Post", "B", "Operational"},
            {105, "Pedestrian Crossing Lamp", "D", "Needs Repair"},
            {205, "Market LED Driver", "E", "Needs Repair"},
            {108, "Main Lighting Cabinet", "A", "Operational"},
            {112, "Riverside Lamp Post", "F", "Needs Repair"},
            {119, "Plaza Floodlight", "C", "Operational"},
            {124, "Pedestrian Crossing Lamp", "D", "Needs Repair"},
            {130, "Mabini LED Driver", "B", "Operational"},
            {142, "Footbridge Solar Lamp", "G", "Needs Repair"},
            {150, "Riverside Lighting Cabinet", "F", "Operational"}
        };
        initialRequests = {
            {"REQ01", 101, 2, 1},
            {"REQ02", 112, 5, 2},
            {"REQ03", 205, 3, 3},
            {"REQ04", 124, 2, 4},
            {"REQ05", 105, 2, 5},
            {"REQ06", 142, 1, 6}
        };
    }

    BinarySearchTree bst;
    HashTable hashTable;

    for (const auto& asset : assets) {
        bst.insert(asset.id);
        hashTable.insert(asset.id);
    }

    vector<RequestData> requestHeap;
    vector<string> requestIDs;

    for (const auto& request : initialRequests) {
        enqueueRequest(requestHeap, request);
        requestIDs.push_back(request.requestId);
    }

    int arrivalCounter = (int)initialRequests.size();
    int choice;

    do {
        heading("STREETLIGHT REPAIR SYSTEM");

        centerText(
            "ASSET MANAGEMENT  |  SERVICE DISPATCHING  |  ROAD NETWORK"
        );

        subheading("MAIN MENU");

        cout << left;

        cout << setw(4) << "1."
             << setw(43) << "Display Streetlight Assets"
             << setw(5) << "9."
             << "Search Asset using BST\n";

        cout << setw(4) << "2."
             << setw(43) << "Update Asset Status"
             << setw(5) << "10."
             << "Search Asset using Hash Table\n";

        cout << setw(4) << "3."
             << setw(43) << "Compare Bubble Sort and Selection Sort"
             << setw(5) << "11."
             << "Display BST In-order Traversal\n";

        cout << setw(4) << "4."
             << setw(43) << "Add Service Request"
             << setw(5) << "12."
             << "Display Hash Table\n";

        cout << setw(4) << "5."
             << setw(43) << "Display Service Request Priority Queue"
             << setw(5) << "13."
             << "Add New Asset\n";

        cout << setw(4) << "6."
             << setw(43) << "View Next Priority Request"
             << setw(5) << "14."
             << "Compare BST and Hash Lookup\n";

        cout << setw(4) << "7."
             << setw(43) << "Preview Shortest Route using BFS"
             << setw(5) << "15."
             << "Exit\n";

        cout << setw(4) << "8."
             << "Dispatch Highest-Priority Request\n";

        line('=');

        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice) {
            case 1:
                displayAssets(assets);
                break;

            case 2:
                updateAssetStatus(assets);
                break;

            case 3:
                compareSorting(assets);
                break;

            case 4:
                addServiceRequest(
                    requestHeap,
                    assets,
                    requestIDs,
                    arrivalCounter
                );
                break;

            case 5:
                displayPriorityQueue(requestHeap);
                break;

            case 6:
                peekRequest(requestHeap);
                break;

            case 7:
                showRoute(assets, requestHeap, locations, links);
                break;

            case 8:
                dispatchRequest(
                    requestHeap,
                    assets,
                    locations,
                    links
                );
                break;

            case 9:
                searchBST(assets, bst);
                break;

            case 10:
                searchHash(assets, hashTable);
                break;

            case 11:
                heading("BST IN-ORDER TRAVERSAL");
                cout << "Asset IDs in ascending order:\n\n";
                bst.displayInOrder();
                break;

            case 12:
                hashTable.display();
                break;

            case 13:
                addAsset(assets, bst, hashTable);
                break;

            case 14:
                compareLookup(assets, bst, hashTable);
                break;

            case 15:
                heading("PROGRAM EXIT");
                centerText("Thank you for using the Streetlight Repair System.");
                line('=');
                break;

            default:
                cout << "\nInvalid choice. Please try again.\n";
        }

        if (choice != 15) {
            cout << "\nPress Enter to return to the main menu...";

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }

    } while (choice != 15);

    return 0;
}
