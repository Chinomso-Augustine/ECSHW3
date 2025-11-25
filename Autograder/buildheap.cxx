#include <iostream>
#include <fstream>
#include <string>
#include "json.hpp"
#include "priorityqueue.h"

using json = nlohmann::json;
using namespace std; // Prevents using std each time

int main(int argc, char **argv)
{

    if (argc != 2) // error handling when no file or more than one file provided
    {
        cerr << "Please upload only one file" << endl;
        return 1;
    }

    ifstream file(argv[1]); // reading json file

    if (!file.is_open()) // Checking if file is openable. if it's not report that it could not be open
    {
        cerr << "File could not open" << endl;
        exit(1);
    }

    json data;                                     // Declaring json variale to hold file data
    file >> data;                                  // store or push file info into data variable
    int maxSize = data["metadata"]["maxHeapSize"]; // maxsize of array

    PriorityQueue pq(maxSize); // priorityqueue constructor to access insert and removeMin
    for (auto vals = data.begin(); vals != data.end(); ++vals)
    {
        if (vals.key() == "metadata") // Skipping metadata
        {
            continue;
        }

        string operation = vals.value()["operation"]; // Extracting operations

        if (operation == "insert")
        {
            int key = vals.value()["key"]; // Get key for insertion
            pq.insert(key);                // pass key to insert into insert
        }
        else if (operation == "removeMin")
        { // call removeMin if operation is removeMin

            pq.removeMin();
        }
    }
    json result = pq.JSON();              // json variable to hold result
                                          // modifying result to match autograder



    result["metadata"]["maxHeapSize"] = maxSize;                             // Formating maxSize to maxHeapSize format
    result["metadata"]["numOperations"] = data["metadata"]["numOperations"]; // Same thing here
    //result["metadata"].erase("max_size"); // removes max_size format from printing.  I need this because output keeps printing in max_size not maxHeapSize

    cout << result.dump(2);

    return 0; // returns success
}
