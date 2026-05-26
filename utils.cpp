#include "utils.h"

#include <iostream>
#include <sstream>

using namespace std;

void printPath(vector<int> &path) {

    for (int x : path) {

        cout << x << " ";
    }

    cout << "\n";
}

vector<string> tokenize(string line) {

    vector<string> tokens;

    stringstream ss(line);

    string word;

    while (ss >> word) {

        tokens.push_back(word);
    }

    return tokens;
}