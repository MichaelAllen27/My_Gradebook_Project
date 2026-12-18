#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

const int NUMBER_OF_ASSIGNMENTS = 16;

enum class AssignmentType
{
    Homework,
    Quiz,
    Test,
    MidtermExam,
    FinalExam,
    Count
};

char getLetterGrade(double possiblePoints, double earnedPoints)
{
    double percentage = earnedPoints / possiblePoints * 100.0;

    if (percentage >= 90.0)
    {
        return 'A';
    }
    else if (percentage >= 80.0)
    {
        return 'B';
    }
    else if (percentage >= 70.0)
    {
        return 'C';
    }
    else if (percentage >= 60.0)
    {
        return 'D';
    }
    else
    {
        return 'F';
    }
}

std::string getAssignmentName(AssignmentType type)
{
    switch (type)
    {
        case AssignmentType::Homework:
            return "Homework";

        case AssignmentType::Quiz:
            return "Quiz";

        case AssignmentType::Test:
            return "Test";

        case AssignmentType::MidtermExam:
            return "Midterm Exam";

        case AssignmentType::FinalExam:
            return "Final Exam";

        default:
            return "Unknown";
    }
}

double getAssignmentWeight(AssignmentType type)
{
    switch (type)
    {
        case AssignmentType::Homework:
            return 0.10;

        case AssignmentType::Quiz:
            return 0.15;

        case AssignmentType::Test:
            return 0.20;

        case AssignmentType::MidtermExam:
            return 0.25;

        case AssignmentType::FinalExam:
            return 0.30;

        default:
            return 0.0;
    }
}

int main()
{
    const int CATEGORY_COUNT =
        static_cast<int>(AssignmentType::Count);

    AssignmentType assignmentTypes[NUMBER_OF_ASSIGNMENTS];
    double possiblePoints[NUMBER_OF_ASSIGNMENTS];
    double earnedPoints[NUMBER_OF_ASSIGNMENTS];

    // Collect information for all 16 assignments.
    for (int index = 0; index < NUMBER_OF_ASSIGNMENTS; index++)
    {
        int typeChoice;

        std::cout << "\nAssignment " << index + 1
                  << " of " << NUMBER_OF_ASSIGNMENTS << '\n';

        std::cout << "1. Homework\n";
        std::cout << "2. Quiz\n";
        std::cout << "3. Test\n";
        std::cout << "4. Midterm Exam\n";
        std::cout << "5. Final Exam\n";
        std::cout << "Select the assignment type: ";

        while (!(std::cin >> typeChoice) ||
               typeChoice < 1 ||
               typeChoice > 5)
        {
            std::cout << "Enter a choice from 1 through 5: ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
        }

        assignmentTypes[index] =
            static_cast<AssignmentType>(typeChoice - 1);

        std::cout << "Enter the possible points: ";

        while (!(std::cin >> possiblePoints[index]) ||
               possiblePoints[index] <= 0.0)
        {
            std::cout << "Possible points must be greater than zero: ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::cout << "Enter the points earned: ";

        while (!(std::cin >> earnedPoints[index]) ||
               earnedPoints[index] < 0.0 ||
               earnedPoints[index] > possiblePoints[index])
        {
            std::cout << "Enter a score from 0 through "
                      << possiblePoints[index] << ": ";

            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n');
        }
    }

    double categoryPossiblePoints[CATEGORY_COUNT] = {};
    double categoryEarnedPoints[CATEGORY_COUNT] = {};

    std::cout << "\nSemester Assignment Results\n";
    std::cout << "------------------------------------------------\n";

    std::cout << std::left
              << std::setw(22) << "Assignment Type"
              << std::right
              << std::setw(15) << "Percentage"
              << std::setw(10) << "Grade"
              << '\n';

    std::cout << "------------------------------------------------\n";

    for (int index = 0; index < NUMBER_OF_ASSIGNMENTS; index++)
    {
        double percentage =
            earnedPoints[index] / possiblePoints[index] * 100.0;

        char letterGrade =
            getLetterGrade(possiblePoints[index],
                           earnedPoints[index]);

        std::cout << std::left
                  << std::setw(22)
                  << getAssignmentName(assignmentTypes[index])
                  << std::right
                  << std::fixed
                  << std::setprecision(2)
                  << std::setw(14)
                  << percentage
                  << "%"
                  << std::setw(9)
                  << letterGrade
                  << '\n';

        int categoryIndex =
            static_cast<int>(assignmentTypes[index]);

        categoryPossiblePoints[categoryIndex] +=
            possiblePoints[index];

        categoryEarnedPoints[categoryIndex] +=
            earnedPoints[index];
    }

    double semesterPercentage = 0.0;

    for (int index = 0; index < CATEGORY_COUNT; index++)
    {
        AssignmentType type =
            static_cast<AssignmentType>(index);

        double weight = getAssignmentWeight(type);

        if (categoryPossiblePoints[index] > 0.0)
        {
            double categoryPercentage =
                categoryEarnedPoints[index] /
                categoryPossiblePoints[index] * 100.0;

            semesterPercentage += categoryPercentage * weight;
        }
    }

    char semesterLetterGrade =
        getLetterGrade(100.0, semesterPercentage);

    std::cout << "------------------------------------------------\n";

    std::cout << "Final semester percentage: "
              << std::fixed
              << std::setprecision(2)
              << semesterPercentage
              << "%\n";

    std::cout << "Final semester letter grade: "
              << semesterLetterGrade
              << '\n';

    return 0;
}
