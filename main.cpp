
#include <iostream>
#include "src/factorial.cpp"

using namespace std;

int main() {

    TreeMap map;
    cout << "Inserting Key Value Pairs" << endl;
    map.insert("username", "Damian");
    map.insert("language", "C++");
    map.insert("school", "Harper");
    map.insert("major", "Computer Science");

    cout << "Retrieving Key Value Pairs" << endl;
    cout << "username: " << map.get("username") << endl;
    cout << "language: " << map.get("language") << endl;
    cout << "school: " << map.get("school") << endl;
    cout << "major: " << map.get("major") << endl;

    cout << "Retrieving a non-existent key" << endl;
    if (map.get("age").empty()) {
        cout << "Key not found.\n";
    }

    cout << "Updating a key value pair" << endl;
    map.insert("username", "NewUser");

    cout << "username: " << map.get("username") << endl;


    if (map.deleteKey("school")) {
        cout << "School successfully deleted.\n";
    }
    else {
        cout << "School was not found.\n";
    }


    cout << "school: " << map.get("school") << endl;

    cout << "Deleting a non-existent key" << endl;
    if (!map.deleteKey("age")) {
        cout << "Key does not exist.\n";
    }

    return 0;
}
