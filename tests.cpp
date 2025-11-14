#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>

#include "code.h"

// UNCOMMENT TEST CASES AS YOU IMPLEMENT FUNCTIONS


/*
TEST_CASE("Test01: Grade enum class", "[5 points]") 
{
    {
    INFO("Check if Grade is an enum");
        STATIC_REQUIRE(std::is_enum<Grade>::value);
    }    
    {
    INFO("Check if Grade is an enum class and not a plain enum");
        STATIC_REQUIRE(!std::is_convertible<Grade, int>::value);
    }
    {
    INFO("Check if the elements in Grade is ordered according to the instruction.");
        CHECK(Grade::UNKNOWN < Grade::FIRST);
        CHECK(Grade::FIRST   < Grade::SECOND);
        CHECK(Grade::SECOND  < Grade::THIRD);
        CHECK(Grade::THIRD   < Grade::FOURTH);
        CHECK(Grade::FOURTH  < Grade::FIFTH);
        CHECK(Grade::FIFTH   < Grade::SIXTH);
    }
}


TEST_CASE("Test02: Student struct", "[3 points]") {
    {
    INFO("Check if Student is a class/struct type");
        STATIC_REQUIRE(std::is_class<Student>::value);
    }
    {
    INFO("Check if Student has correct element names and default initialization");
        Student student;
        CHECK(student.name == "missing");
        CHECK(student.grade == Grade::UNKNOWN);
    }
}


TEST_CASE("Test03: Team struct", "[7 points]") {
    {
    INFO("Check if Team is a class/struct type");
        STATIC_REQUIRE(std::is_class<Team>::value);
    }
    {
    INFO("Check if Team has correct element names and default initialization");
        Team team;
        CHECK(team.name == "missing");
        CHECK(team.grade == Grade::UNKNOWN);
        CHECK(team.students[0].name == "missing");
        CHECK(team.students[0].grade == Grade::UNKNOWN);
        CHECK(team.students[1].name == "missing");
        CHECK(team.students[1].grade == Grade::UNKNOWN);
        CHECK(team.students[2].name == "missing");
        CHECK(team.students[2].grade == Grade::UNKNOWN);
        CHECK(team.students[3].name == "missing");
        CHECK(team.students[3].grade == Grade::UNKNOWN);
        CHECK(team.score == 0);
        CHECK(team.num_of_students == 0);
        CHECK(team.capacity == 4);
    }
}


TEST_CASE("Test04: createTeams() function with invalid parameter", "[4 points]") 
{
    {
    INFO("createTeams() function with invalid parameter.");
        CHECK_THROWS_AS(createTeams(-100), std::runtime_error);
        CHECK_THROWS_AS(createTeams(-1), std::runtime_error);
    }
}


TEST_CASE("Test05: createTeams(): Valid capacity", "[6 points]")  {
    {
    INFO("createTeams() function with capacity=0.");
        Team* teams = createTeams(0);
        REQUIRE(teams != nullptr);
    }
    {
    INFO("createTeams() function with positive capacity.");
        Team* teams = createTeams(3);
        REQUIRE(teams != nullptr);
    }
}


TEST_CASE("Test06: deleteTeams(): memory leak check", "[5 points]")  {
    {
    INFO("deleteTeams() function.");
        Team* teams = new Team[5] {};
        deleteTeams(teams);
    }
    // Autograder will have memory leak check here as well
}


TEST_CASE("Test07: highestScore(): no team with given grade", "[3 points]")  {
    {
    INFO("highestScore() function with no team.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Team0", Grade::FIRST, {}, 0, 0, 4};
        teams[0].score = 100;
        teams[1] = {"Team1", Grade::SECOND, {}, 0, 0, 4};
        teams[1].score = 95;
        teams[2] = {"Team2", Grade::THIRD, {}, 0, 0, 4};
        teams[2].score = 90;
        teams[3] = {"Team3", Grade::FIFTH, {}, 0, 0, 4};
        teams[3].score = 80;
        int size = 4;

        REQUIRE(highestScore(teams, size, Grade::FOURTH) == 0);
        REQUIRE(highestScore(teams, size, Grade::SIXTH) == 0);
    }
}


TEST_CASE("Test08: highestScore(): one team with given grade", "[5 points]")  {
    {
    INFO("highestScore() function with one team.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Team0", Grade::FIRST, {}, 0, 0, 4};
        teams[0].score = 78;
        teams[1] = {"Team1", Grade::SECOND, {}, 0, 0, 4};
        teams[1].score = 35;
        teams[2] = {"Team2", Grade::THIRD, {}, 0, 0, 4};
        teams[2].score = 42;
        teams[3] = {"Team3", Grade::FIFTH, {}, 0, 0, 4};
        teams[3].score = 99;
        int size = 4;

        REQUIRE(highestScore(teams, size, Grade::FIRST) == 78);
        REQUIRE(highestScore(teams, size, Grade::SECOND) == 35);
        REQUIRE(highestScore(teams, size, Grade::THIRD) == 42);
        REQUIRE(highestScore(teams, size, Grade::FIFTH) == 99);
    }
}


TEST_CASE("Test09: highestScore(): multiple teams with given grade", "[7 points]")  {
    {
    INFO("highestScore() function with multiple teams.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Team0", Grade::FIRST, {}, 0, 0, 4};
        teams[0].score = 67;
        teams[1] = {"Team1", Grade::SECOND, {}, 0, 0, 4};
        teams[1].score = 95;
        teams[2] = {"Team2", Grade::SECOND, {}, 0, 0, 4};
        teams[2].score = 42;
        teams[3] = {"Team3", Grade::THIRD, {}, 0, 0, 4};
        teams[3].score = 56;
        teams[4] = {"Team4", Grade::FIRST, {}, 0, 0, 4};
        teams[4].score = 92;
        teams[5] = {"Team5", Grade::FIFTH, {}, 0, 0, 4};
        teams[5].score = 100;
        teams[6] = {"Team6", Grade::SECOND, {}, 0, 0, 4};
        teams[6].score = 83;
        teams[7] = {"Team7", Grade::THIRD, {}, 0, 0, 4};
        teams[7].score = 89;
        int size = 8;

        REQUIRE(highestScore(teams, size, Grade::FIRST) == 92);
        REQUIRE(highestScore(teams, size, Grade::SECOND) == 95);
        REQUIRE(highestScore(teams, size, Grade::THIRD) == 89);
        REQUIRE(highestScore(teams, size, Grade::FOURTH) == 0);
        REQUIRE(highestScore(teams, size, Grade::FIFTH) == 100);
        REQUIRE(highestScore(teams, size, Grade::SIXTH) == 0);
    }
}


TEST_CASE("Test10: filterTeams(): no team with given grade", "[3 points]")  {
    {
    INFO("filterTeams() function with no team.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Team0", Grade::FIRST, {}, 0, 0, 4};
        teams[0].score = 100;
        teams[1] = {"Team1", Grade::SECOND, {}, 0, 0, 4};
        teams[1].score = 95;
        teams[2] = {"Team2", Grade::THIRD, {}, 0, 0, 4};
        teams[2].score = 90;
        teams[3] = {"Team3", Grade::FIFTH, {}, 0, 0, 4};
        teams[3].score = 80;
        int size = 4;

        REQUIRE(filterTeams(teams, size, Grade::FOURTH).empty());
        REQUIRE(filterTeams(teams, size, Grade::SIXTH).empty());
    }
}


TEST_CASE("Test11: filterTeams(): one team with given grade", "[5 points]")  {
    {
    INFO("filterTeams() function with one team.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Saturn", Grade::FIRST, {}, 0, 0, 4};
        teams[0].score = 20;
        teams[1] = {"Pepper", Grade::SECOND, {}, 0, 0, 4};
        teams[1].score = 55;
        teams[2] = {"6-7", Grade::THIRD, {}, 0, 0, 4};
        teams[2].score = 38;
        teams[3] = {"Eagles", Grade::FIFTH, {}, 0, 0, 4};
        teams[3].score = 64;
        int size = 4;

        std::vector<Team> first = filterTeams(teams, size, Grade::FIRST);
        std::vector<Team> second = filterTeams(teams, size, Grade::SECOND);
        std::vector<Team> third = filterTeams(teams, size, Grade::THIRD);
        std::vector<Team> fifth = filterTeams(teams, size, Grade::FIFTH);
        REQUIRE(first.size() == 1);
        REQUIRE(first[0].name == "Saturn");
        REQUIRE(first[0].score == 20);
        REQUIRE(second.size() == 1);
        REQUIRE(second[0].name == "Pepper");
        REQUIRE(second[0].score == 55);
        REQUIRE(third.size() == 1);
        REQUIRE(third[0].name == "6-7");
        REQUIRE(third[0].score == 38);
        REQUIRE(fifth.size() == 1);
        REQUIRE(fifth[0].name == "Eagles");
        REQUIRE(fifth[0].score == 64);
    }
}


TEST_CASE("Test12: filterTeams(): multiple teams with given grade", "[7 points]")  {
    {
    INFO("filterTeams() function with multiple teams.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0] = {"Team0", Grade::SIXTH, {}, 0, 0, 4};
        teams[0].score = 67;
        teams[1] = {"Team1", Grade::FIFTH, {}, 0, 0, 4};
        teams[1].score = 95;
        teams[2] = {"Team2", Grade::FIFTH, {}, 0, 0, 4};
        teams[2].score = 42;
        teams[3] = {"Team3", Grade::SIXTH, {}, 0, 0, 4};
        teams[3].score = 56;
        teams[4] = {"Team4", Grade::FIFTH, {}, 0, 0, 4};
        teams[4].score = 92;
        teams[5] = {"Team5", Grade::FIFTH, {}, 0, 0, 4};
        teams[5].score = 100;
        teams[6] = {"Team6", Grade::SECOND, {}, 0, 0, 4};
        teams[6].score = 83;
        int size = 7;

        std::vector<Team> first = filterTeams(teams, size, Grade::FIRST);
        std::vector<Team> second = filterTeams(teams, size, Grade::SECOND);
        std::vector<Team> third = filterTeams(teams, size, Grade::THIRD);
        std::vector<Team> fourth = filterTeams(teams, size, Grade::FOURTH);
        std::vector<Team> fifth = filterTeams(teams, size, Grade::FIFTH);
        std::vector<Team> sixth = filterTeams(teams, size, Grade::SIXTH);
        REQUIRE(first.size() == 0);
        REQUIRE(second.size() == 1);
        REQUIRE(second[0].name == "Team6");
        REQUIRE(second[0].score == 83);
        REQUIRE(third.size() == 0);
        REQUIRE(fourth.size() == 0);
        REQUIRE(fifth.size() == 4);
        REQUIRE(fifth[0].name == "Team1");
        REQUIRE(fifth[0].score == 95);
        REQUIRE(fifth[1].name == "Team2");
        REQUIRE(fifth[1].score == 42);
        REQUIRE(fifth[2].name == "Team4");
        REQUIRE(fifth[2].score == 92);
        REQUIRE(fifth[3].name == "Team5");
        REQUIRE(fifth[3].score == 100);
        REQUIRE(sixth.size() == 2);
        REQUIRE(sixth[0].name == "Team0");
        REQUIRE(sixth[0].score == 67);
        REQUIRE(sixth[1].name == "Team3");
        REQUIRE(sixth[1].score == 56);
    }
}


TEST_CASE("Test13: addTeam(): invalid team size", "[2 points]")  {
    {
    INFO("addTeam() function with an invalid number of students.");
        int size = 0;
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Aaron", Grade::FIRST};
        Student student2{"Bob", Grade::SECOND};
        Student student3{"Charlie", Grade::THIRD};
        Student student4{"Donald", Grade::FOURTH};
        Student student5{"Ethan", Grade::FIFTH};
        Student student6{"Francis", Grade::SIXTH};
        std::vector<Student> students{student1, student2, student3, student4, student5, student6};
        REQUIRE_THROWS_AS(addTeam(teams, size, "Team1", students, 100), std::runtime_error);

        std::vector<Student> single_student{student6};
        REQUIRE_THROWS_AS(addTeam(teams, size, "Team2", single_student, 49), std::runtime_error);
    }
}


TEST_CASE("Test14: addTeam(): invalid student name/grade", "[3 points]")  {
    {
    INFO("addTeam() function with an invalid student name/grade.");
        int size = 0;
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Aaron", Grade::FIRST};
        Student student2{"Bob", Grade::SECOND};
        Student student3{"Charlie", Grade::UNKNOWN};
        std::vector<Student> students_grade{student1, student2, student3};
        REQUIRE_THROWS_AS(addTeam(teams, size, "Team1", students_grade, 100), std::runtime_error);

        Student student4{"missing", Grade::FIRST};
        std::vector<Student> students_name{student1, student2, student4};
        REQUIRE_THROWS_AS(addTeam(teams, size, "Team2", students_name, 100), std::runtime_error);
    }
}


TEST_CASE("Test15: addTeam(): update an existing team with the same students", "[5 points]")  {
    {
    INFO("addTeam() function to update an existing team with the same students.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        
        teams[0].name = "Cavaliers";

        Student student1{"Doug", Grade::FOURTH};
        Student student2{"Edward", Grade::THIRD};
        Student student3{"Frank", Grade::SECOND};
        Student student4{"George", Grade::FIFTH};
        Team team1 {"Hokie", Grade::FIFTH, {student1, student2, student3, student4}, 20, 4};
        teams[1] = team1;
        int size = 2;

        std::vector<Student> students{student1, student2, student3, student4};
        int index = addTeam(teams, size, "Hokie", students, 53);
    
        REQUIRE(size == 2);
        REQUIRE(index == 1);

        REQUIRE(teams[index].name == "Hokie");
        REQUIRE(teams[index].grade == Grade::FIFTH);
        REQUIRE(teams[index].score == 53);
        REQUIRE(teams[index].students[0].name == "Doug");
        REQUIRE(teams[index].students[0].grade == Grade::FOURTH);
        REQUIRE(teams[index].students[1].name == "Edward");
        REQUIRE(teams[index].students[1].grade == Grade::THIRD);
        REQUIRE(teams[index].students[2].name == "Frank");
        REQUIRE(teams[index].students[2].grade == Grade::SECOND);
        REQUIRE(teams[index].students[3].name == "George");
        REQUIRE(teams[index].students[3].grade == Grade::FIFTH);
    }
}


TEST_CASE("Test16: addTeam(): add a team with an under-sized team", "[5 points]")  {
    {
    INFO("addTeam() function with an under-sized team.");
        int size = 0;
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Aaron", Grade::FIRST};
        Student student2{"Bob", Grade::SECOND};
        Student student3{"Charlie", Grade::SIXTH};
        std::vector<Student> students{student1, student2, student3};
        int index = addTeam(teams, size, "Bears", students, 90);

        REQUIRE(size == 1);
        REQUIRE(index == 0);
        REQUIRE(teams[size-1].name == "Bears");
        REQUIRE(teams[size-1].grade == Grade::SIXTH);
        REQUIRE(teams[size-1].score == 90);
        REQUIRE(teams[size-1].students[0].name == "Aaron");
        REQUIRE(teams[size-1].students[0].grade == Grade::FIRST);
        REQUIRE(teams[size-1].students[1].name == "Bob");
        REQUIRE(teams[size-1].students[1].grade == Grade::SECOND);
        REQUIRE(teams[size-1].students[2].name == "Charlie");
        REQUIRE(teams[size-1].students[2].grade == Grade::SIXTH);
        REQUIRE(teams[size-1].students[3].name == "missing");
        REQUIRE(teams[size-1].students[3].grade == Grade::UNKNOWN);
    }
}


TEST_CASE("Test17: addTeam(): add a team with no existing team", "[5 points]")  {
    {
    INFO("addTeam() function with no existing team.");
        int size = 0;
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Julie", Grade::FIFTH};
        Student student2{"Henry", Grade::FOURTH};
        Student student3{"Eric", Grade::FIFTH};
        Student student4{"Oliver", Grade::THIRD};
        std::vector<Student> students{student1, student2, student3, student4};
        int index = addTeam(teams, size, "Kitty", students, 90);

        REQUIRE(size == 1);
        REQUIRE(index == 0);
        REQUIRE(teams[size-1].name == "Kitty");
        REQUIRE(teams[size-1].grade == Grade::FIFTH);
        REQUIRE(teams[size-1].score == 90);
        REQUIRE(teams[size-1].students[0].name == "Julie");
        REQUIRE(teams[size-1].students[1].name == "Henry");
        REQUIRE(teams[size-1].students[2].name == "Eric");
        REQUIRE(teams[size-1].students[3].name == "Oliver");
    }
}


TEST_CASE("Test18: addTeam(): add a team with existing teams", "[5 points]")  {
    {
    INFO("addTeam() function with existing teams.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0].name = "Team0";
        teams[1].name = "Team1";
        teams[2].name = "Team2";
        teams[3].name = "Team3";
        int size = 4;

        Student student1{"Zack", Grade::FOURTH};
        Student student2{"Jeremy", Grade::THIRD};
        Student student3{"Jasper", Grade::SECOND};
        std::vector<Student> students{student1, student2, student3};
        int index = addTeam(teams, size, "Flaming", students, 95);

        REQUIRE(size == 5);
        REQUIRE(index == 4);
        REQUIRE(teams[0].name == "Team0");
        REQUIRE(teams[1].name == "Team1");
        REQUIRE(teams[2].name == "Team2");
        REQUIRE(teams[3].name == "Team3");
        REQUIRE(teams[size-1].name == "Flaming");
        REQUIRE(teams[size-1].grade == Grade::FOURTH);
        REQUIRE(teams[size-1].score == 95);
        REQUIRE(teams[size-1].students[0].name == "Zack");
        REQUIRE(teams[size-1].students[1].name == "Jeremy");
        REQUIRE(teams[size-1].students[2].name == "Jasper");
        REQUIRE(teams[size-1].students[3].name == "missing");
    }
}


TEST_CASE("Test19: addTeam(): multiple additions", "[5 points]")  {
    {
    INFO("addTeam() function with multiple additions.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        teams[0].name = "Team0";
        teams[1].name = "Team1";
        int size = 2;

        Student student1_1{"Doug", Grade::FOURTH};
        Student student1_2{"Edward", Grade::THIRD};
        Student student2_1{"Frank", Grade::SECOND};
        Student student2_2{"George", Grade::FIFTH};
        std::vector<Student> students1{student1_1, student1_2};
        std::vector<Student> students2{student2_1, student2_2};
        int index1 = addTeam(teams, size, "Hokie", students1, 86);
        int index2 = addTeam(teams, size, "Genius", students2, 78);

        REQUIRE(size == 4);
        REQUIRE(index1 == 2);
        REQUIRE(index2 == 3);
        REQUIRE(teams[0].name == "Team0");
        REQUIRE(teams[1].name == "Team1");

        REQUIRE(teams[size-2].name == "Hokie");
        REQUIRE(teams[size-2].grade == Grade::FOURTH);
        REQUIRE(teams[size-2].score == 86);
        REQUIRE(teams[size-2].students[0].name == "Doug");
        REQUIRE(teams[size-2].students[1].name == "Edward");
        REQUIRE(teams[size-2].students[2].name == "missing");
        REQUIRE(teams[size-2].students[3].name == "missing");

        REQUIRE(teams[size-1].name == "Genius");
        REQUIRE(teams[size-1].grade == Grade::FIFTH);
        REQUIRE(teams[size-1].score == 78);
        REQUIRE(teams[size-1].students[0].name == "Frank");
        REQUIRE(teams[size-1].students[1].name == "George");
        REQUIRE(teams[size-1].students[2].name == "missing");
        REQUIRE(teams[size-1].students[3].name == "missing");
    }
}


TEST_CASE("Test20: addTeam(): update an existing team with less students", "[5 points]")  {
    {
    INFO("addTeam() function to update an existing team with less students.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Lebron", Grade::SIXTH};
        Student student2{"Luka", Grade::THIRD};
        Student student3{"Bronny", Grade::FIRST};
        Student student4{"Austin", Grade::THIRD};


        teams[0].name = "Warriors";
        Team team1 {"Lakers", Grade::SIXTH, 
            {student1, student2, student3, student4}, 100};
        teams[1] = team1;
        int size = 2;

        std::vector<Student> students{student2, student3, student4};
        int index = addTeam(teams, size, "Lakers", students, 67);
    
        REQUIRE(size == 2);
        REQUIRE(index == 1);

        REQUIRE(teams[index].name == "Lakers");
        REQUIRE(teams[index].grade == Grade::THIRD);
        REQUIRE(teams[index].score == 67);
        REQUIRE(teams[index].students[0].name == "Luka");
        REQUIRE(teams[index].students[0].grade == Grade::THIRD);
        REQUIRE(teams[index].students[1].name == "Bronny");
        REQUIRE(teams[index].students[1].grade == Grade::FIRST);
        REQUIRE(teams[index].students[2].name == "Austin");
        REQUIRE(teams[index].students[2].grade == Grade::THIRD);
        REQUIRE(teams[index].students[3].name == "missing");
        REQUIRE(teams[index].students[3].grade == Grade::UNKNOWN);
    }
}


TEST_CASE("Test21: addTeam(): update an existing team with more students", "[5 points]")  {
    {
    INFO("addTeam() function to update an existing team with more students.");
        int capacity = 10;
        Team* teams = new Team[capacity] {};
        Student student1{"Ohtani", Grade::SIXTH};
        Student student2{"Betts", Grade::FOURTH};
        Student student3{"Freeman", Grade::FOURTH};
        Student student4{"Kershaw", Grade::FIFTH};


        teams[0].name = "Yankees";
        Team team1 {"Dodgers", Grade::FIFTH, 
            {student2, student3, student4}, 80};
        teams[1] = team1;
        int size = 2;

        std::vector<Student> students{student1, student2, student3, student4};
        int index = addTeam(teams, size, "Dodgers", students, 99);
    
        REQUIRE(size == 2);
        REQUIRE(index == 1);

        REQUIRE(teams[index].name == "Dodgers");
        REQUIRE(teams[index].grade == Grade::SIXTH);
        REQUIRE(teams[index].score == 99);
        REQUIRE(teams[index].students[0].name == "Ohtani");
        REQUIRE(teams[index].students[0].grade == Grade::SIXTH);
        REQUIRE(teams[index].students[1].name == "Betts");
        REQUIRE(teams[index].students[1].grade == Grade::FOURTH);
        REQUIRE(teams[index].students[2].name == "Freeman");
        REQUIRE(teams[index].students[2].grade == Grade::FOURTH);
        REQUIRE(teams[index].students[3].name == "Kershaw");
        REQUIRE(teams[index].students[3].grade == Grade::FIFTH);
    }
}
*/