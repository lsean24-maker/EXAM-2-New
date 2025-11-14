#include <iostream>
#include <vector>
#include "code.h"

int main() {

    int capacity = 10;
    Team* teams = createTeams(capacity);
    int size = 0;

    Student s1;
    s1.name = "Alice";
    s1.grade = Grade::FOURTH;

    Student s2;
    s2.name = "Bob";
    s2.grade = Grade::FIFTH;

    Student s3;
    s3.name = "Charlie";
    s3.grade = Grade::THIRD;

    std::vector<Student> team1_students = {s1, s2};
    int index1 = addTeam(teams, size, "TeamAlpha", team1_students, 850);

    std::cout << "Added TeamAlpha at index: " << index1 << "\n";
    std::cout << "Teams stored: " << size << "\n";

    std::vector<Student> team2_students = {s3, s2};
    int index2 = addTeam(teams, size, "TeamBeta", team2_students, 920);

    std::cout << "Added TeamBeta at index: " << index2 << "\n";
    std::cout << "Teams stored: " << size << "\n";

    int bestScore = highestScore(teams, size, Grade::FIFTH);
    std::cout << "Highest score in FIFTH grade: " << bestScore << "\n";

    std::vector<Team> f = filterTeams(teams, size, Grade::FIFTH);
    std::cout << "Teams competing in FIFTH grade: " << f.size() << "\n";

    std::vector<Student> newStudents = {s1, s3, s2};
    int updatedIndex = addTeam(teams, size, "TeamAlpha", newStudents, 999);
    std::cout << "Updated TeamAlpha at index: " << updatedIndex << "\n";

    bestScore = highestScore(teams, size, Grade::FIFTH);
    std::cout << "Highest score after update: " << bestScore << "\n";

    deleteTeams(teams);

    std::cout << "Memory cleaned. Program finished.\n";

    return 0;
}
