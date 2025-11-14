#ifndef CODE_H
#define CODE_H

#include <string>
#include <vector>

enum class Grade {
    UNKNOWN,
    FIRST,
    SECOND,
    THIRD,
    FOURTH,
    FIFTH,
    SIXTH
};

struct Student {
    std::string name = "missing";
    Grade grade = Grade::UNKNOWN;
};

struct Team {
    std::string name = "missing";
    Grade grade = Grade::UNKNOWN;
    Student students[4];      
    int score = 0;
    int num_of_students = 0;
    int capacity = 4;        
};

Team* createTeams(int capacity);
void deleteTeams(Team* teams);
int highestScore(Team* teams, int size, Grade grade);
std::vector<Team> filterTeams(Team* teams, int size, Grade grade);
int addTeam(Team* teams, int& size, const std::string& name,
            const std::vector<Student>& students, int score);

#endif


