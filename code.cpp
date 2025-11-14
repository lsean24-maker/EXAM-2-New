#include "code.h"
#include <stdexcept>

Team* createTeams(int capacity) {
    if (capacity < 0) {
        throw std::runtime_error("Array size cannot be negative");
    }
    return new Team[capacity];
}

void deleteTeams(Team* teams) {
    delete[] teams;
}

int highestScore(Team* teams, int size, Grade grade) {
    int best = 0;
    for (int i = 0; i < size; i++) {
        if (teams[i].grade == grade && teams[i].score > best) {
            best = teams[i].score;
        }
    }
    return best;
}

std::vector<Team> filterTeams(Team* teams, int size, Grade grade) {
    std::vector<Team> result;
    for (int i = 0; i < size; i++) {
        if (teams[i].grade == grade) {
            result.push_back(teams[i]);
        }
    }
    return result;
}

int addTeam(Team* teams, int& size, const std::string& name,
            const std::vector<Student>& students, int score) {

    if (students.size() < 2 || students.size() > 4) {
        throw std::runtime_error("Invalid team formation");
    }

    Grade highest = Grade::UNKNOWN;

    for (const Student& s : students) {
        if (s.name == "missing" || s.grade == Grade::UNKNOWN) {
            throw std::runtime_error("Invalid team formation");
        }
        if (static_cast<int>(s.grade) > static_cast<int>(highest)) {
            highest = s.grade;
        }
    }

    int index = -1;
    for (int i = 0; i < size; i++) {
        if (teams[i].name == name) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        index = size;
        size++;
    }

    teams[index].name = name;
    teams[index].grade = highest;
    teams[index].score = score;
    teams[index].num_of_students = students.size();

    for (int i = 0; i < students.size(); i++) {
        teams[index].students[i] = students[i];
    }

    for (int i = students.size(); i < 4; i++) {
        teams[index].students[i] = Student();
    }

    return index;
}

