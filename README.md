# My_Gradebook_Project

My Gradebook Program & Element Descriptions

Description of My Gradebook Program 
   
    My Gradebook program collects information for 16 assignments and calculates a student’s final 
    semester grade. For each assignment, the program asks for the assignment type, the total possible 
    points, and the points the student earned. It then displays the percentage and letter grade for 
    every assignment. Finally, it uses weighted assignment categories to calculate the student’s 
    semester percentage and final letter grade. 

Header Files 
    
    At the beginning of my program, I include four C++ header files: 
        #include <iostream> 
        #include <iomanip> 
        #include <string> 
        #include <limits> 
    
    I use <iostream> for console input and output. It provides std::cin, which collects information 
    from the user, and std::cout, which displays information. 
    
    I use <iomanip> to format the output. In particular, std::setw controls column widths, while 
    std::fixed and std::setprecision(2) display percentages with exactly two digits after the 
    decimal point. 
    
    I use <string> because the assignment-name function returns names such as "Homework" and 
    "Midterm Exam". 
    
    I use <limits> when validating input. It allows me to remove invalid input from the input 
    stream so that the program can ask the user to try again. 

The Assignment Constant 

    I declare the number of assignments as a constant: 
      const int NUMBER_OF_ASSIGNMENTS = 16; 
    
    A constant is a value that cannot be changed while the program runs. Using a named constant 
    makes the code more understandable than placing the number 16 throughout the program. 
 
The Enumeration 
    
    I use an enumeration to represent the available assignment categories: 
      enum class AssignmentType 
      { 
          Homework, 
          Quiz, 
          Test, 
          MidtermExam, 
          FinalExam, 
          Count 
      };
      
    An enumeration creates a new data type containing a limited set of named values. Instead of 
    using unexplained numbers to represent assignment types, I can use meaningful names such as: 
      AssignmentType::Homework 
      AssignmentType::Quiz 
      AssignmentType::FinalExam 

    Using enum class also prevents the enumeration names from becoming confused with unrelated 
    names elsewhere in the program. 

    Count is not an actual assignment type. I use it to determine how many categories exist: 
      const int CATEGORY_COUNT = 
          static_cast<int>(AssignmentType::Count); 
    
    static_cast<int> converts the enumeration value into an integer that I can use as an array size 
    or index. 

The Letter-Grade Function 

    The getLetterGrade function determines the letter grade for an assignment: 
        char getLetterGrade(double possiblePoints, double earnedPoints) 

    The function receives two arguments: 
        • The total number of points possible 
        • The number of points earned 

    Both parameters use the double data type so they can store numbers with decimal portions. 
    The function first calculates the percentage: 
        double percentage = earnedPoints / possiblePoints * 100.0; 

    It then uses an if/else if structure to determine the letter grade. A percentage of 90 or above 
    receives an A, 80 or above receives a B, 70 or above receives a C, 60 or above receives a D, and 
    anything below 60 receives an F. 
    The function returns a char, which is a single character such as 'A' or 'F'. Character values use 
    single quotation marks in C++. 
    I placed the conditions from highest to lowest. Once C++ finds a true condition, it skips the 
    remaining conditions. For example, a score of 93 satisfies the A condition and is not tested 
    against the lower grade ranges. 

The Assignment-Name Function 

    The getAssignmentName function converts an enumeration value into text that can be displayed: 
        std::string getAssignmentName(AssignmentType type) 

    The function uses a switch statement. Each case corresponds to one assignment type and 
    returns its displayed name. For example: 
        case AssignmentType::MidtermExam: 
            return "Midterm Exam"; 
    
    The enumeration value is useful inside the program, but the returned string is more appropriate 
    for the report shown to the user. 
    The default case returns "Unknown" if the function receives an unexpected value. 

The Assignment-Weight Function 

    The getAssignmentWeight function returns the contribution that an assignment category makes 
    to the semester grade: 
        double getAssignmentWeight(AssignmentType type) 

    The category weights are: 
      • Homework: 10% 
      • Quizzes: 15% 
      • Tests: 20% 
      • Midterm Exam: 25% 
      • Final Exam: 30% 

    I represent the percentages as decimal values: 
        0.10 
        0.15 
        0.20 
        0.25 
        0.30 

    These values total 1.00, which represents 100% of the semester grade. 
    For example, if the student has an 85% homework average, homework contributes: 
      85 × 0.10 = 8.5 points 
      to the final semester percentage. 

The main Function 

    The program begins executing inside the main function: 
      int main() 

    The opening and closing braces mark the beginning and end of the function’s code block. Most 
    C++ statements end with semicolons. 
    At the end of main, I use: 
      return 0; 

    This tells the operating system that the program finished successfully. 

The Assignment Arrays 
      
    I use three parallel arrays to store information about the 16 assignments: 
        AssignmentType assignmentTypes[NUMBER_OF_ASSIGNMENTS]; 
        double possiblePoints[NUMBER_OF_ASSIGNMENTS]; 
        double earnedPoints[NUMBER_OF_ASSIGNMENTS]; 

    An array stores several values of the same type under one name. Array positions begin at zero, so 
    an array containing 16 elements uses indexes 0 through 15. 
    The same index in all three arrays describes the same assignment. For example: 
        assignmentTypes[0] → Homework 
        possiblePoints[0]  → 20 
        earnedPoints[0]    → 18 

    Together, these values indicate that the first assignment is homework and that the student earned 
    18 out of 20 points. 
    These are called parallel arrays because the elements at matching positions are related. 

Collecting 16 Assignments 

    I use a for loop to collect information for all 16 assignments: 
        for (int index = 0; index < NUMBER_OF_ASSIGNMENTS; index++) 
    
    The loop contains three parts: 
      • int index = 0 creates the counter and starts it at zero. 
      • index < NUMBER_OF_ASSIGNMENTS keeps the loop running while the index is below 16. 
      • index++ increases the index by one after every repetition. 

    Although the array begins at zero, I display index + 1 to the user so that the assignments are 
    numbered 1 through 16. 

Selecting the Assignment Type 

    For each assignment, I display a numbered menu: 
      1. Homework 
      2. Quiz 
      3. Test 
      4. Midterm Exam 
      5. Final Exam 

    The program stores the user’s selection in typeChoice. It then validates that the choice is 
    between 1 and 5. 
   
    The enumeration begins internally at zero, while the menu begins at one. Therefore, I subtract 
    one before converting the menu choice into an AssignmentType: 
        assignmentTypes[index] = 
            static_cast<AssignmentType>(typeChoice - 1); 

    For example, menu choice 1 becomes enumeration position 0, which represents Homework. 

Input Validation 

    I use while loops to prevent invalid input from being stored. 
    For the assignment type, the program requires a number from 1 through 5. For possible points, it 
    requires a number greater than zero. For earned points, it requires a number between zero and the 
    possible points. 
  
    If the user enters text where a number is expected, std::cin enters a failed state. I repair it with: 
        std::cin.clear(); 

    I then discard the invalid input with: 
        std::cin.ignore( 
            std::numeric_limits<std::streamsize>::max(), '\n'); 

    The validation loop continues asking until the user provides an acceptable value. 
    Checking possible points also prevents division by zero. Checking earned points prevents the 
    student’s score from being negative or greater than the assignment’s maximum score. 

Category-Total Arrays 

    I use two additional arrays to collect the total earned and possible points in each category: 
        double categoryPossiblePoints[CATEGORY_COUNT] = {}; 
        double categoryEarnedPoints[CATEGORY_COUNT] = {}; 

    The empty braces initialize every element to zero. 
    I convert each assignment type into an integer index: 
        int categoryIndex = 
            static_cast<int>(assignmentTypes[index]); 

    I then add the assignment’s points to the correct category: 
        categoryPossiblePoints[categoryIndex] += 
            possiblePoints[index]; 
        categoryEarnedPoints[categoryIndex] += 
            earnedPoints[index]; 

    For example, all homework points are combined in the Homework position, while all quiz points 
    are combined in the Quiz position. 

Calculating Each Assignment’s Results 

    I use another for loop to process and display the assignments. 
    The percentage for an individual assignment is calculated with: 
        double percentage = 
            earnedPoints[index] / possiblePoints[index] * 100.0; 
 
    The program calls my letter-grade function to determine the grade: 
        char letterGrade = 
            getLetterGrade(possiblePoints[index], 
                           earnedPoints[index]); 

    If a student earns 45 points out of 50, the function calculates 90% and returns 'A'. 

Displaying the Results in Columns 

    I display three report columns: 
      • Assignment type 
      • Percentage 
      • Letter grade 

    I use std::setw to reserve space for each column. I use std::left to align the assignment 
    names to the left and std::right to align the numeric results to the right. 
    I format the percentages with: 
        std::fixed << std::setprecision(2) 

    This causes a percentage such as 85.5 to appear as: 
        85.50 

    The percent sign is displayed separately as text. 

Calculating Category Percentages 

    After collecting the category totals, I calculate each category percentage: 
        double categoryPercentage = 
            categoryEarnedPoints[index] / 
            categoryPossiblePoints[index] * 100.0; 

    This produces a points-weighted category average. For example, suppose the student has these 
    two homework grades: 
        18 out of 20 
        42 out of 50 

    The homework average is calculated as: 
        (18 + 42) ÷ (20 + 50) × 100 
        60 ÷ 70 × 100 
        85.71% 

    This means the 50-point homework assignment has more influence than the 20-point assignment. 
    Before dividing, I check that the category has possible points: 
        if (categoryPossiblePoints[index] > 0.0) 

    This prevents division by zero. 

Calculating the Semester Grade 
    
    I begin the semester percentage at zero: 
        double semesterPercentage = 0.0; 

    For each category, I multiply the category percentage by its assigned weight: 
        semesterPercentage += categoryPercentage * weight; 

    The complete calculation follows this pattern: 
        Homework average × 10% 
        + Quiz average × 15% 
        + Test average × 20% 
        + Midterm Exam average × 25% 
        + Final Exam average × 30% 

    Because the category weights total 100%, their weighted contributions produce the final 
    semester percentage. 
    The entered assignments should include at least one assignment from every category. In the 
    current program, a category with no assignments contributes zero to the semester grade. 

Determining the Semester Letter Grade 

    Once I have the semester percentage, I reuse the existing letter-grade function: 
        char semesterLetterGrade = 
            getLetterGrade(100.0, semesterPercentage); 

    I use 100.0 as the possible points because semesterPercentage is already expressed on a 100
    point percentage scale. 

    This demonstrates one advantage of functions: I do not need to rewrite the letter-grade 
    conditions. The same function can grade both individual assignments and the entire semester. 

Final Output 

    At the end of the program, I display the semester percentage with two decimal places and the 
    corresponding letter grade: 
        Final semester percentage: 86.48% 
        Final semester letter grade: B 

    Overall, my program uses constants, an enumeration, functions, arrays, loops, conditional 
    statements, input validation, formatted output, and weighted calculations. I separated major 
    responsibilities into functions so that the program is easier to understand, reuse, and maintain.
