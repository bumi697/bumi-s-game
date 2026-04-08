#include "SaveSystem.h"
#include <fstream>
using namespace std;

void SaveSystem::saveScore(int score) {
    ofstream file("save.txt");
    if (file) file << score;
}

int SaveSystem::loadScore() {
    int s = 0;
    ifstream file("save.txt");
    if (file) file >> s;
    return s;
}