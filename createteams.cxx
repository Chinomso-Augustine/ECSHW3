#include <iostream>
#include <fstream>
#include <string>
#include <vector>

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

    json data;    // Declaring json variale to hold file data
    file >> data; // store or push file info into data variable

    int numPlayer = data["metadata"]["numPlayers"]; // number of players
    
    // Finding number of 2 person teams using combination C(n, k) = N * (N-1) /K
    int totalTeam = (numPlayer * (numPlayer - 1)) / 2;

    json result;                                     // jason to store result
    vector<bool> isPlayerAssigned(numPlayer, false); // to keep track of assigned teams

    PriorityQueue pq(totalTeam);
    // looping throw teamstats
    for (auto &teamInfo : data["teamStats"])
    {
        // 1. Getting team info
        int playerOne = teamInfo["playerOne"];         // playerOne
        int playerTwo = teamInfo["playerTwo"];         // playerTwo
        double winPercent = teamInfo["winPercentage"]; // win percentage

        // 2. Getting distance and paring as keyvalue pair
        double key = abs(winPercent - 50.0);               // Distance from 50%
        pair<int, int> teamValue = {playerOne, playerTwo}; // creating 2 person team
        KeyValuePair kv = {key, teamValue};                // making them keyvaluepair

        // 3. calling to insert
        pq.insert(kv); // Now inserting to pq
    }

    result["teams"] = json::array(); // jason array to display result

    // 4. Checkinf if queue is not empty then perform greedy alg
    while (!pq.isEmpty()) // While our pq is not empty
    {
        KeyValuePair kv = pq.removeMin(); // remove the smallest pair

        // 3.1: Getting new players
        int updatedPlayerOne = kv.second.first;  // getting playerOne
        int updatedPlayerTwo = kv.second.second; // getting playerTwo

        // 3.2: if the players are not assign, we assign them
        if (isPlayerAssigned[updatedPlayerOne] == false && isPlayerAssigned[updatedPlayerTwo] == false)
        {
            json teamArray = json::array();    //json varaible for team
            isPlayerAssigned[updatedPlayerOne] = true; // assign player 1
            isPlayerAssigned[updatedPlayerTwo] = true; // assign player 2

            teamArray.push_back(updatedPlayerOne); // push the new assigned playerOne to the array
            teamArray.push_back(updatedPlayerTwo); // push new assigned playerTwo to array
            
            result["teams"].push_back(teamArray); //pushing teamArray to result
        }

    }
    cout << result.dump(2) << endl; //printing result

    return 0;
}