%%writefile gradeTrack.cpp

/*
    Project Title   : CTRL + GRADE
    Course          : CCA101 - Principles of Programming
    Purpose         : Student performance monitoring and analysis system

    Input File      : student.txt
    Output File     : prediction_report.txt and individual student reports
*/

// Include libraries required for:
#include <iostream>     // input / output,
#include <fstream>      // file handling,
#include <string>       // string manipulation,
#include <iomanip>      // formatting,
#include <cmath>        // mathematical calculations, and
#include <cctype>       // character handling.

using namespace std;


// Grade boundaries used to determine grade
const int GRADE_A = 80;
const int GRADE_A_MINUS = 70;
const int GRADE_B_PLUS = 64;
const int GRADE_B = 58;
const int GRADE_B_MINUS = 52;
const int GRADE_C_PLUS = 46;
const int GRADE_C = 40;

const int MAX_NUM_STUDENT = 50;     // Define the maximum number of student records that can be stored

int num_student;                    // Store the number of student records read from the input file

// Control program execution and final examination result availability
bool isFinalUpdated = 0;            // Indicate whether all students' final examination marks have been entered
bool exitFlag = 0;                  // Control termination of the program

int choice, choice2, choice3;       // Store users' menu selections at the main menu and submenu levels


// Function prototypes
void read_file (ifstream &, int[], string[], int[], int[], int[], int[], int[], int[]);
void welcome_page ();
void display_menu ();
void display_all_records (double[], int[], string[]);
void display_submenu2 ();
void display_sorting_menu (string);
void display_by_ranking (double[], bool, string, int[], string[]);
void search_by_id (int[], string[], int[], int[], int[], int[], int[], int[], double[], double[], double[]);
void search_by_name (int[], string[], int[], int[], int[], int[], int[], int[], double[], double[], double[]);
void display_submenu3();
string to_upper_case(string);
void display_record (int, int[], string[], int[], int[], int[], int[], int[], int[], double[], double[], double[]);
void display_submenu4 ();
void display_submenu5 ();
void analyse_component (double[], string, int[], string[]);
int analyse_ranking (double[], string, int[], string[]);
void risk_analysis (double[], int[], string[]);
void display_submenu7 ();
double percentage (int);
void grade_distribution (double [], string, int[], string[]);
void display_submenu8 ();
void update_all (double[], double[], double[], int[]);
void update_by_id (int[], double[], double[], double[], string[]);
double calc_CW_Mark (int, int[], int[], int[], int[], int[], int[]);
double predictor (double, int);
string get_grade (double);
void prediction_report(ofstream &, string, int[], string[], double[]);
void student_report (int, int[], string[], double[], int[], int[], int[], int[], int[], int[], double[], double[]);


// Main program
int main(){
    int studentID[MAX_NUM_STUDENT];         // Store student ID
    string studentName[MAX_NUM_STUDENT];    // Store student name

    // Store the six coursework assessment component marks
    int CW1[MAX_NUM_STUDENT];
    int CW2[MAX_NUM_STUDENT];
    int CW3[MAX_NUM_STUDENT];
    int CW4[MAX_NUM_STUDENT];
    int CW5[MAX_NUM_STUDENT];
    int CW6[MAX_NUM_STUDENT];

    // Store calculated and updated student performance data
    double CWMark[MAX_NUM_STUDENT];             // Store coursework distribution
    double finalMark[MAX_NUM_STUDENT];          // Store final examination marks
    double totalMark[MAX_NUM_STUDENT];          // Store overall total marks
    double conversion[MAX_NUM_STUDENT];         // Temporary array used to pass different sets of marks into the same analysis and ranking functions so that the same function can be reused for different performance categories

    bool valid = 0;
    string header;

    ifstream inFile("student.txt");
    if (!inFile){
        cout << "File open error!" << endl;
        return 0;
    }

	// Read student records
    // Load all student information from the input file once
    read_file(inFile, studentID, studentName, CW1, CW2, CW3, CW4, CW5, CW6);

    // Close the input file after all student records have been loaded
    inFile.close();

    // Initialise student performance data
    for (int count = 0; count < num_student; count++){
        CWMark[count] = calc_CW_Mark(count, CW1, CW2, CW3, CW4, CW5, CW6);      // Calculate each student's weighted coursework contribution
        finalMark[count] = -1;                                                  // -1 indicates that the final examination mark in unavailable
    }

    // Display welcome page
    welcome_page();

    // Handle menu selection
    do{
        // Keep displaying the main menu until the user chooses to exit
		display_menu();
        if (cin >> choice){
            cin.clear();
            cin.ignore(1000,'\n');

            // Execute the selected function according to the user's menu choice
            switch(choice){

                // Menu options 1 - 8 are handled here
                case 1:
                    display_all_records (CWMark, studentID, studentName);
                    break;

                case 2:
                    do{
                        display_submenu2();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            switch (choice2){
                                case 1:
                                    do{
                                        display_sorting_menu("Coursework Contributions");
                                        if (cin >> choice3){
                                            cin.clear();
                                            cin.ignore(1000,'\n');
                                            cout << left;
                                            switch(choice3){
                                                case 1:
                                                    cout << "Coursework Contributions" << endl;
                                                    display_by_ranking(CWMark, 1, "Coursework Contribution", studentID, studentName);
                                                    break;
                                                case 2:
                                                    cout << "Coursework Contributions" << endl;
                                                    display_by_ranking(CWMark, 0, "Coursework Contribution", studentID, studentName);
                                                    break;
                                                case 0:
                                                    break;
                                                case -1:
                                                    exitFlag = 1;
                                                    break;
                                                default:
                                                    cout << endl << "Invalid choice!" << endl << endl;
                                            }
                                        }else{
                                            cout << endl << "Invalid choice!" << endl << endl;
                                            cin.clear();
                                            cin.ignore(1000,'\n');
                                            choice3 = 1;
                                        }
                                    } while (choice3!=0 && !exitFlag);
                                    break;

                                case 2:
                                    if (isFinalUpdated){
                                        do{
                                            display_sorting_menu("Final Examination Marks");
                                            if (cin >> choice3){
                                                cin.clear();
                                                cin.ignore(1000,'\n');
                                                switch(choice3){
                                                    case 1:
                                                        cout << "Final Examination Marks" << endl;
                                                        display_by_ranking(finalMark, 1, "Final Examination Marks", studentID, studentName);
                                                        break;
                                                    case 2:
                                                        cout << "Final Examination Marks" << endl;
                                                        display_by_ranking(finalMark, 0, "Final Examination Marks", studentID, studentName);
                                                        break;
                                                    case 0:
                                                        break;
                                                    case -1:
                                                        exitFlag = 1;
                                                        break;
                                                    default:
                                                        cout << endl << "Invalid choice!" << endl << endl;
                                                }
                                            }else{
                                                cout << endl << "Invalid choice!" << endl << endl;
                                                cin.clear();
                                                cin.ignore(1000,'\n');
                                                choice3 = 1;
                                            }
                                        } while (choice3!=0 && !exitFlag);
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;

                                case 3:
                                    if (isFinalUpdated){
                                        do{
                                            display_sorting_menu("Overall Total Marks");
                                            if (cin >> choice3){
                                                cin.clear();
                                                cin.ignore(1000,'\n');
                                                switch(choice3){
                                                    case 1:
                                                        cout << "Overall Total Marks" << endl;
                                                        display_by_ranking(totalMark, 1, "Overall Total Marks", studentID, studentName);
                                                        break;
                                                    case 2:
                                                        cout << "Overall Total Marks" << endl;
                                                        display_by_ranking(totalMark, 0, "Overall Total Marks", studentID, studentName);
                                                        break;
                                                    case 0:
                                                        break;
                                                    case -1:
                                                        exitFlag = 1;
                                                        break;
                                                    default:
                                                        cout << endl << "Invalid choice!" << endl << endl;
                                                }
                                            }else{
                                                cout << endl << "Invalid choice!" << endl << endl;
                                                cin.clear();
                                                cin.ignore(1000,'\n');
                                                choice3 = 1;
                                            }
                                        } while (choice3!=0 && !exitFlag);
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;

                                case 0:
                                    break;

                                case -1:
                                    exitFlag = 1;
                                    break;

                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    } while (choice2!=0 && !exitFlag);
                    break;

                case 3:
                    do{
                        display_submenu3();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            switch(choice2){
                                case 1:
                                    search_by_id(studentID, studentName, CW1, CW2, CW3, CW4, CW5, CW6, CWMark, finalMark, totalMark);
                                    break;
                                case 2:
                                    search_by_name(studentID, studentName, CW1, CW2, CW3, CW4, CW5, CW6, CWMark, finalMark, totalMark);
                                    break;
                                case 0:
                                    break;
                                case -1:
                                    exitFlag = 1;
                                    break;
                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    } while(choice2!=0 && !exitFlag);
                    break;

                case 4:
                    do{
                        display_submenu4();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            valid = 0;
                            switch (choice2){
                                case 1:
                                    valid = 1;
                                    header = "Coursework Contribution";
                                    // Copy the selected performance data into a common array for processing by the shared analysis functions
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CWMark[count];
                                    }
                                    break;

                                case 2:
                                    if (isFinalUpdated){
                                        valid = 1;
                                        header = "Final Examination Marks";
                                        for (int count = 0; count < num_student; count++){
                                            conversion[count] = finalMark[count];
                                        }
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;

                                case 3:
                                    if (isFinalUpdated){
                                        valid = 1;
                                        header = "Overall Total Marks";
                                        for (int count = 0; count < num_student; count++){
                                            conversion[count] = totalMark[count];
                                        }
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;

                                case 0:
                                    break;

                                case -1:
                                    exitFlag = 1;
                                    break;

                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }

                            if (valid){
                                while(!exitFlag && analyse_ranking(conversion, header, studentID, studentName)!=0);
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    }while (choice2!=0 && !exitFlag);
                    break;

                case 5:
                    do{
                        display_submenu5();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            valid = 0;
                            switch (choice2){
                                case 1:
                                    valid = 1;
                                    header = "Test 1";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW1[count];
                                    }
                                    break;

                                case 2:
                                    valid = 1;
                                    header = "Timed-based Programming 1";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW2[count];
                                    }
                                    break;

                                case 3:
                                    valid = 1;
                                    header = "Test 2";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW3[count];
                                    }
                                    break;

                                case 4:
                                    valid = 1;
                                    header = "Timed-based Programming 2";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW4[count];
                                    }
                                    break;

                                case 5:
                                    valid = 1;
                                    header = "Report-based Programming";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW5[count];
                                    }
                                    break;

                                case 6:
                                    valid = 1;
                                    header = "Compulsory Weekly Programming";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW6[count];
                                    }
                                    break;

                                case 7:
                                    if (isFinalUpdated){
                                        valid = 1;
                                        header = "Final Examination Marks";
                                        for (int count = 0; count < num_student; count++){
                                            conversion[count] = finalMark[count];
                                        }
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;

                                case 0:
                                    break;

                                case -1:
                                    exitFlag = 1;
                                    break;

                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }
                            if (valid){
                                while(!exitFlag && analyse_ranking(conversion, header, studentID, studentName)!=0);
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    }while (choice2!=0 && !exitFlag);
                    break;

                case 6:
                    risk_analysis (CWMark, studentID, studentName);
                    break;

                case 7:
                    do{
                        display_submenu7();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            valid = 0;
                            switch(choice2){
                                case 1:
                                    valid = 1;
                                    header = "Test 1 (10%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW1[count];
                                    }
                                    break;
                                case 2:
                                    valid = 1;
                                    header = "Timed-based Programming 1 (8%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW2[count];
                                    }
                                    break;
                                case 3:
                                    valid = 1;
                                    header = "Test 2 (10%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW3[count];
                                    }
                                    break;
                                case 4:
                                    valid = 1;
                                    header = "Timed-based Programming 2 (8%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW4[count];
                                    }
                                    break;
                                case 5:
                                    valid = 1;
                                    header = "Report-based Programming (8%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW5[count];
                                    }
                                    break;
                                case 6:
                                    valid = 1;
                                    header = "Compulsory Weekly Programming (6%)";
                                    for (int count = 0; count < num_student; count++){
                                        conversion[count] = CW6[count];
                                    }
                                    break;
                                case 7:
                                    if (isFinalUpdated){
                                        valid = 1;
                                        header = "Final Examination (50%)";
                                        for (int count = 0; count < num_student; count++){
                                            conversion[count] = finalMark[count];
                                        }
                                    }else{
                                        cout << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;
                                case 8:
                                    if (isFinalUpdated){
                                        valid = 1;
                                        header = "Overall Total Marks (100%)";
                                        for (int count = 0; count < num_student; count++){
                                            conversion[count] = totalMark[count];
                                        }
                                    }else{
                                        cout << endl << "[!] Final examination marks have not been updated." << endl << endl;
                                        cout << "Action required: 0 -> 8 (Update final examination results)" << endl;
                                    }
                                    break;
                                case 0:
                                    break;
                                case -1:
                                    exitFlag = 1;
                                    break;
                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }
                            if (valid){
                                grade_distribution(conversion, header, studentID, studentName);
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    } while(choice2!=0 && !exitFlag);
                    break;

                case 8:
                    do{
                        display_submenu8();
                        if (cin >> choice2){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            switch(choice2){
                                case 1:
                                    update_all(finalMark, totalMark, CWMark, studentID);
                                    break;
                                case 2:
                                    update_by_id(studentID, finalMark, totalMark, CWMark, studentName);
                                    break;
                                case 0:
                                    break;
                                case -1:
                                    exitFlag = 1;
                                    break;
                                default:
                                    cout << endl << "Invalid choice!" << endl << endl;
                            }
                        }else{
                            cout << endl << "Invalid choice!" << endl << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                            choice2 = 1;
                        }
                    } while (choice2!=0 && !exitFlag);
                    break;

                case 0:
                case -1:
                    exitFlag = 1;
                    break;

                default:
                    cout << endl << "Invalid Choice!" << endl << endl;
            }
        }else{
            cout << endl << "Invalid Choice!" << endl << endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }
    }while(!exitFlag);

    // Generate reports after the user exits the system

    // 1. Generate one individual performance report for each student
    for (int count = 0; count < num_student; count++){
        student_report(count, studentID, studentName, CWMark, CW1, CW2, CW3, CW4, CW5, CW6, finalMark, totalMark);
    }

    // 2. Generate overall final examination prediction report
    ofstream outFile;
    prediction_report(outFile, "prediction_report.txt", studentID, studentName, CWMark);
    outFile.close();

    //Terminate program
    cout << left;
    cout << endl << "============================================================" << endl << endl;
    cout << endl << endl << "Overall Prediction Report and Individual Student Summary" << endl;
    cout << "Files are created." << endl << endl;

    cout << "============================================================" << endl;
    cout << setw(23) << "" << "Program Ended." << endl;
    cout << "============================================================" << endl;

    return 0;
}

// Reads student records from the input file and stores each student's information in the corresponding arrays
void read_file (ifstream &inFile, int studentID[], string studentName[], int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[]){
    string line;
    int count = 0;

<<<<<<< HEAD
    // Reads and store each student's information
    while(inFile >> studentID[count]){
=======
void read_file (string fileName){
    ifstream inFile("student.txt");

    if (!inFile){
        cout << "Error opening file: " << fileName << endl;
        return;
    }else{
        cout << "File opened successfully: " << fileName << endl;
    }

    for (count = 0; count < NUM_STUDENT; count++){
        inFile >> studentID[count];
>>>>>>> b093c67f7a48ea6cd0e050921dfae1d323c6ce10
        inFile.ignore();
        getline(inFile, studentName[count], '\t');
        inFile >> CW1[count] >> CW2[count] >> CW3[count] >> CW4[count] >> CW5[count] >> CW6[count];
        count++;            // Count the number of student records in the file
    }
    num_student = count;    // Store the total number of students
}


// Displays the system introduction and explains the general input commands
void welcome_page (){
    cout << left;

    cout << "============================================================" << endl;
    cout << setw(24) << "" << "CTRL + GRADE" << endl;
    cout << setw(11) << "" << "STUDENT PERFORMANCE MONITORING SYSTEM" << endl;
    cout << "============================================================" << endl << endl;

    cout << setw(18) << "WELCOME TO CTRL + GRADE!" << endl;
    cout << "Your tool for monitoring student performance and" << endl;
    cout << "predicting academic outcomes." << endl << endl;

    cout << "------------------------------------------------------------" << endl;
    cout << setw(22) << "" << "IMPORTANT NOTES" << endl;
    cout << "------------------------------------------------------------" << endl << endl;

    cout << "[ -1 ] Exit the program" << endl;
    cout << "[  0 ] Return to the previous menu" << endl << endl;

    cout << setw(11) << "EXCEPTION: " << "When entering final examination marks," << endl;
    cout << setw(11) << "" << "use [ -11 ] instead of [ 0 ] to return." << endl;
}


// Displays the main menu and prompts the user to select a system function
void display_menu (){
    cout << endl << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(22) << "" << "SYSTEM MAIN MENU" << endl;
    cout << "------------------------------------------------------------" << endl << endl;

    cout << "1. Display All Student Records" << endl;
    cout << "2. Display Students by Ranking" << endl;
    cout << "3. Search Student Records" << endl;
    cout << "4. Analyse Overall Class Performance" << endl;
    cout << "5. Analyse Assessment Component Performance" << endl;
    cout << "6. Analyse Student Risk Categories" << endl;
    cout << "7. Analyse Grade Distribution" << endl;
    cout << "8. Update Final Examination Marks" << endl << endl;

    cout << "-1. Exit Program" << endl << endl;

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Displays all students' coursework contributions and the minimum final examination marks required for each target grade
void display_all_records (double CWMark[], int studentID[], string studentName[]){
    cout << fixed << setprecision(2) << left << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(20) << "" << "ALL STUDENT RECORDS" << endl;
    cout << "============================================================" << endl << endl;

    cout << setw(17) << left << "ID" << setw(16) << "Name" << setw(18) << "CW Mark" << setw(17) << "A" << setw(17) << "A-" <<  setw(17) << "B+" << setw(17) << "B" << setw(17) << "B-" << setw(17) << "C+" << setw(17) << "C" << endl;

    cout << "-----------------------------------------------------------------------------------------------------------------------------------------------------------------" << endl;

    cout << left << setprecision(2) << fixed;

    // Write the coursework contribution and predicted final examination marks for every student into the report
    for (int count = 0; count < num_student; count++){
        cout << studentID[count] << "\t";
        cout << setw(25) << left << studentName[count];
        cout << setw(6) << right << CWMark[count] << setw(4) << "" ;
        if (CWMark[count]>=(GRADE_A-50)){
            cout << setw(11) << predictor(CWMark[count], GRADE_A) << setw(6) << "" ;
        }else{
            cout << setw(13) << "Impossible" << setw(4) << "";
        }

        if (CWMark[count]>=(GRADE_A_MINUS-50)){
            cout << setw(11) << predictor(CWMark[count], GRADE_A_MINUS) << setw(6) << "" ;
        }else{
            cout << setw(13) << "Impossible" << setw(4) << "";
        }

        if (CWMark[count]>=(GRADE_B_PLUS-50)){
            cout << setw(11) << predictor(CWMark[count], GRADE_B_PLUS) << setw(6) << "" ;
        }else{
            cout << setw(13) << "Impossible" << setw(4) << "";
        }

        if (CWMark[count]>=(GRADE_B-50)){
            cout << setw(11) << predictor(CWMark[count], GRADE_B) << setw(6) << "" ;
        }else{
            cout << setw(13) << "Impossible" << setw(4) << "";
        }

        if (CWMark[count]>=(GRADE_B_MINUS-50)){
            cout << setw(11) << predictor(CWMark[count], GRADE_B_MINUS) << setw(6) << "" ;
        }else{
            cout << setw(13) << "Impossible" << setw(4) << "";
        }

        if (CWMark[count]>=GRADE_C_PLUS){
            cout << setw(12) << "Achieved" << setw(5) << "" ;
        }else{
            cout << setw(11) << predictor(CWMark[count], GRADE_C_PLUS) << setw(6) << "" ;
        }

        if (CWMark[count]>=GRADE_C){
            cout << setw(12) << "Achieved" << setw(5) << "" << endl;
        }else{
            cout << setw(11) << predictor(CWMark[count], GRADE_C) << setw(6) << "" << endl;
        }
    }

    cout << "==================================================================================================================================================================" << endl;
}


//Displays the available student ranking categories and indicates options that required final examination marks
void display_submenu2 (){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(20) << "" << "STUDENT RANKING MENU" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Rank by Coursework Contribution" << endl;
    cout << "2. Rank by Final Examination Marks " << (isFinalUpdated ? "" : "*") << endl;
    cout << "3. Rank by Overall Total Marks " << (isFinalUpdated ? "" : "*") << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    if (!isFinalUpdated){
        cout << "* Unavailable: Final examination marks not updated." << endl << endl;
    }

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Prompts the users to select ascending or descending order for the selected ranking category
void display_sorting_menu (string header){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw((60-11-header.length())/2) << "" << "RANKING BY " << to_upper_case(header) << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Ascending (Lowest to Highest)" << endl;
    cout << "2. Descending (Highest to Lowest)" << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Sorts student indices according to their marks and displays the corresponding ranking without rearranging the original student records
void display_by_ranking (double marks[], bool asc, string header, int studentID[], string studentName[]){

    // Initialise the ranking array with the original student indices
    // This allows students to be ranked without changing their stored records
    int rank [num_student];
    for (int i = 0; i < num_student; i++){
        rank[i] = i;
    }

    // Apply bubble sort to arrange student indices according to their marks
    // The original marks, IDs, and names remains in their respective arrays
    int temp;
    for (int i = 0; i < num_student-1; i++){
        for (int j = 0; j < num_student-i-1; j++){
            // Swap adjacent indices when they are in the wrong order
            // The comparison condition depends on the selected sorting order
            if ( (asc && marks[rank[j]] > marks[rank[j+1]] ) || ( !asc && marks[rank[j]] < marks[rank[j+1]]) ){
                temp = rank[j];
                rank[j] = rank[j+1];
                rank[j+1] = temp;
            }
        }
    }

    cout << left << setprecision(2) << fixed;
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(22) << "" << "STUDENT RANKING" << endl;
    cout << "============================================================" << endl << endl;

    cout << setw(9) << "Rank" << setw(15) << "Student ID" << setw(30) << "Student Name" << header << endl;
    cout << "--------------------------------------------------------------------------------" << endl;
    for(int i = 0; i < num_student; i++){
        // Use the sorted indices to retrieve each student's original ID, name and marks
        cout << setw(9) << i+1;
        cout << setw(15) << studentID[rank[i]];
        cout << setw(30) << studentName[rank[i]];
        cout << marks[rank[i]] << endl;
    }
    cout << "--------------------------------------------------------------------------------" << endl;
    cout << "Total Number of Students: " << num_student << endl;
}


// Displays the available student record search methods
void display_submenu3(){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(19) << "" << "SEARCH STUDENT RECORDS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Search by Student ID" << endl;
    cout << "2. Search by Student Name" << endl;
    cout << "0. Return to Previous Menu" << endl << endl;

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Converts all alphabetic characters in a string to uppercase to allow case-insensitive name comparisons
string to_upper_case(string text){
    for(int i = 0; i < text.length(); i++){
        text[i] = toupper(text[i]);
    }
    return text;
}


// Searches for a student using their student ID and displays the matching student record
void search_by_id(int studentID[], string studentName[], int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[], double CWMark[], double finalMark[], double totalMark[]){
    int searchID;
    bool found;
    do{
        found = 0;              // Reset the search status before checking the student records
        cout << endl << endl;
        cout << "============================================================" << endl;
        cout << setw(20) << "" << "SEARCH BY STUDENT ID" << endl;
        cout << "============================================================" << endl << endl;
        cout << "Enter Student ID (0 to return): ";
        if (cin >> searchID){
            cin.clear();
            cin.ignore(1000,'\n');

            if (searchID == -1){
                exitFlag = 1;
                return;
            }
            if (searchID == 0){
                return;
            }

            cout << endl << "Searching for student record..." << endl << endl;

            for(int count = 0; count < num_student; count++){
                // Compare the search input against each student's stored information
                if(studentID[count] == searchID){
                    found = 1;
                    cout << "Student record found!" << endl << endl;
                    display_record (count, studentID, studentName, CW1, CW2, CW3, CW4, CW5, CW6, CWMark, finalMark, totalMark);
                    break;
                }
            }

            // Display an error message if no matching student record is found
            if(!found){
                cout << "============================================================" << endl;
                cout << setw(23) << "" << "SEARCH RESULT" << endl;
                cout << "============================================================" << endl << endl;

                cout << setw(14) << "" << "NO MATCHING STUDENT RECORD FOUND" << endl << endl;
                cout << setw(5) << "" << "Please check the student ID or name and try again." << endl << endl;
                cout << "------------------------------------------------------------" << endl;
            }
        }else{
            cout << endl << "Invalid Student ID!" << endl << endl;
            cout << "------------------------------------------------------------" << endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }

        do {
            cout << endl;
            cout << "1. Search Again" << endl;
            cout << "0. Return to Previous Menu" << endl << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Enter your choice: ";
            if (cin >> choice3){
                cin.clear();
                cin.ignore(1000,'\n');
                switch (choice3){
                    case -1:
                        exitFlag = 1;
                        return;
                    case 0:
                        return;
                    case 1:
                        break;
                    default:
                        cout << endl << "Invalid choice!" << endl << endl;
                }
            }else{
                cout << endl << "Invalid choice!" << endl << endl;
                cin.clear();
                cin.ignore(1000,'\n');
            }
        } while(choice3 != 1);
    } while (true);
}


// Searches for a student using their full name, ignoring differences in letter case
void search_by_name (int studentID[], string studentName[], int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[], double CWMark[], double finalMark[], double totalMark[]){
    string searchName;
    bool found;
    do{
        found = 0;
        cout << endl << endl;
        cout << "============================================================" << endl;
        cout << setw(19) << "" << "SEARCH BY STUDENT NAME" << endl;
        cout << "============================================================" << endl << endl;
        cout << "Enter Student Name (0 to return): ";
        getline(cin, searchName);
        if (searchName == "-1"){
            exitFlag = 1;
            return;
        }
        if (searchName == "0"){
            return;
        }

        cout << endl << "Searching for student record..." << endl << endl;

        for(int count = 0; count < num_student; count++){
            // Convert both names to uppercase before comparison to ignore letter-case differences
            if(to_upper_case(studentName[count]) == to_upper_case(searchName)){
                found = 1;
                cout << "Student record found!" << endl << endl;
                display_record (count, studentID, studentName, CW1, CW2, CW3, CW4, CW5, CW6, CWMark, finalMark, totalMark);
                break;
            }
        }

        if(!found){
            cout << "============================================================" << endl;
            cout << setw(23) << "" << "SEARCH RESULT" << endl;
            cout << "============================================================" << endl << endl;

            cout << setw(14) << "" << "NO MATCHING STUDENT RECORD FOUND" << endl << endl;
            cout << setw(5) << "" << "Please check the student ID or name and try again." << endl << endl;
            cout << "------------------------------------------------------------" << endl;
        }

        do {
            cout << endl;
            cout << "1. Search Again" << endl;
            cout << "0. Return to Previous Menu" << endl << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Enter your choice: ";
            if (cin >> choice3){
                cin.clear();
                cin.ignore(1000,'\n');
                switch (choice3){
                    case -1:
                        exitFlag = 1;
                        return;
                    case 0:
                        return;
                    case 1:
                        break;
                    default:
                        cout << endl << "Invalid choice!" << endl << endl;
                }
            }else{
                cout << endl << "Invalid choice!" << endl << endl;
                cin.clear();
                cin.ignore(1000,'\n');
            }
        } while(choice3 != 1);
    } while (true);
}


// Displays a student's coursework performance, final examination predictions, performance status and available final examination details
void display_record (int count, int studentID[], string studentName[], int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[], double CWMark[], double finalMark[], double totalMark[]){
    cout << fixed << setprecision(2) << left << endl << endl;

    cout << "============================================================" << endl;
    cout << setw(23) << "" << "STUDENT RECORD" << endl;
    cout << "============================================================" << endl << endl;
    cout << setw(18) << "Student ID" << ": " << studentID[count] << endl;
    cout << setw(18) << "Student Name" << ": " << studentName[count] << endl << endl;

    cout << "------------------ COURSEWORK PERFORMANCE ------------------" << endl << endl;

    cout << setw(40) << "Assessment Component" << "Marks" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(40) << "Test 1" << ": " << CW1[count] << endl;
    cout << setw(40) << "Timed-based Programming 1" << ": " << CW2[count] << endl;
    cout << setw(40) << "Test 2" << ": " << CW3[count] << endl;
    cout << setw(40) << "Timed-based Programming 2" << ": " << CW4[count] << endl;
    cout << setw(40) << "Report-based Programming" << ": " << CW5[count] << endl;
    cout << setw(40) << "Weekly Compulsory Programming" << ": " << CW6[count] << endl << endl;
    cout << "------------------------------------------------------------" << endl;

    cout << setw(40) << "Coursework Contribution" << ": " << CWMark[count] << endl << endl;

    cout << "--------------- FINAL EXAMINATION PREDICTION ---------------" << endl << endl;

    cout << setw(16) << "Target Grade" << "Minimum Final Examination Mark Required" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(16) << "A " << ": ";
    if (CWMark[count]>=(GRADE_A-50)){
        cout << predictor(CWMark[count], GRADE_A) << endl;
    }else{
        cout << "Impossible" << endl;
    }

    cout << setw(16) << "A-" << ": ";
    if (CWMark[count]>=(GRADE_A_MINUS-50)){
        cout << predictor(CWMark[count], GRADE_A_MINUS) << endl;
    }else{
        cout << "Impossible" << endl;
    }

    cout << setw(16) << "B+" << ": ";
    if (CWMark[count]>=(GRADE_B_PLUS-50)){
        cout << predictor(CWMark[count], GRADE_B_PLUS) << endl;
    }else{
        cout << "Impossible" << endl;
    }

    cout << setw(16) << "B" << ": ";
    if (CWMark[count]>=(GRADE_B-50)){
        cout << predictor(CWMark[count], GRADE_B) << endl;
    }else{
        cout << "Impossible" << endl;
    }

    cout << setw(16) << "B-" << ": ";
    if (CWMark[count]>=(GRADE_B_MINUS-50)){
        cout << predictor(CWMark[count], GRADE_B_MINUS) << endl;
    }else{
        cout << "Impossible" << endl;
    }

    cout << setw(16) << "C+" << ": ";
    if (CWMark[count]>=GRADE_C_PLUS){
        cout << "Already Achieved" << endl;
    }else{
        cout << predictor(CWMark[count], GRADE_C_PLUS) << endl;
    }

    cout << setw(16) << "C" << ": ";
    if (CWMark[count]>=GRADE_C){
        cout << "Already Achieved" << endl;
    }else{
        cout << predictor(CWMark[count], GRADE_C) << endl;
    }

    cout << "\n-------------------- PERFORMANCE STATUS --------------------" << endl << endl;

    // Determine the student's current standing and risk category based on their accumulated coursework contribution
    cout << left << setw(18) << "Current Standing" << " : ";
    if (CWMark[count]>=45){
        cout << "Excellent";
    }else if (CWMark[count]>=40){
        cout << "Very Good";
    }else if (CWMark[count]>=35){
        cout << "Good";
    }else if (CWMark[count]>=25){
        cout << "Pass";
    }else{
        cout << "Needs Improvement";
    }
    cout << endl;

    cout << setw(18) << "Risk Category" << " : ";
    if (CWMark[count]>=40){
        cout << "Low Risk";
    }else if (CWMark[count]>=30){
        cout << "Moderate Risk";
    }else if (CWMark[count]>=20){
        cout << "High Risk";
    }else{
        cout << "Very High Risk";
    }
    cout << endl << endl;


    // Provide feedback and recommendations according to the student's current coursework performance
    cout << setw(20) << "Remarks" << ": ";
    if (CWMark[count]>=46){
        cout << "Excellent work! You are performing exceptionally well in the coursework component." << endl;
        cout << setw(22) << "" << "Securing a pass or a grade C+ is already guaranteed based on your current coursework performance." << endl;
        cout << setw(22) << "" << "Keep up the excellent work and aim for an even higher final grade!" << endl;
    }else if (CWMark[count]>=40){
        cout << "You are performing well in the coursework component. Securing a pass" << endl;
        cout << setw(22) << "" << "or a grade C is already guaranteed based on your current coursework" << endl;
        cout << setw(22) << "" << "performance." << endl;
    }else if (CWMark[count]>=30){
        cout << "Your coursework performance is satisfactory, but there is still room for improvement." << endl;
        cout << setw(22) << "" << "You should strengthen your understanding of the course content and dedicate more time" << endl;
        cout << setw(22) << "" << "to revision to increase your chances of achieving a passing grade" << endl;
    }else if (CWMark[count]>=20){
        cout << "Your current coursework performance is below the desired level. You may face difficulties" << endl;
        cout << setw(22) << "" << "achieving a passing grade if your performance does not improve. Seek guidance from your" << endl;
        cout << setw(22) << "" << "lecturer, identify your weak areas, and work on improving them before the final examination." << endl;
    }else{
        cout << "Your current coursework performance indicates a significant risk of failing the course." << endl;
        cout << setw(22) << "" << "Immediate improvement is strongly recommended. Seek academic support from your lecturer," << endl;
        cout << setw(22) << "" << "revisit the fundamental concepts, and dedicate more time to preparation for the final" << endl;
        cout << setw(22) << "" << "examination." << endl;
    }
    cout << endl;

    cout << "---------------- FINAL EXAMINATION DETAILS ----------------" << endl << endl;

    // Display the final examination outcome only if the student's mark is available
    if(finalMark[count] < 0){
        cout << "Final examination results are not yet available." << endl;
    }else{
        cout << setw(25) << "Final Examination Mark" << ": " << finalMark[count] << endl;
        cout << setw(25) << "Overall Total Mark" << ": " << totalMark[count] << endl;
        cout << setw(25) << "Overall Grade" << ": " << get_grade(totalMark[count]) << endl;
    }
    cout << endl << "============================================================" << endl;
}



// Displays the available categories for analysing overall class performance
void display_submenu4 (){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(13) << "" << "OVERALL CLASS PERFORMANCE ANALYSIS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Analyse Coursework Contributions" << endl;
    cout << "2. Analyse Final Examination Marks " << (isFinalUpdated ? "" : "*") << endl;
    cout << "3. Analyse Overall Total Marks " << (isFinalUpdated ? "" : "*") << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    if (!isFinalUpdated){
        cout << "* Unavailable: Final examination marks not updated." << endl << endl;
    }

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Displays the assessment components available for performance analysis
void display_submenu5 (){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(9) << "" << "ASSESSMENT COMPONENT PERFORMANCE ANALYSIS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Test 1 (10%)" << endl;
    cout << "2. Timed-based Programming 1 (8%)" << endl;
    cout << "3. Test 2 (10%)" << endl;
    cout << "4. Timed-based Programming 2 (8%)" << endl;
    cout << "5. Report-based Programming (8%)" << endl;
    cout << "6. Compulsory Weekly Programming (6%)" << endl;
    cout << "7. Final Examination (50%) "  << (isFinalUpdated ? "" : "*") << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    if (!isFinalUpdated){
        cout << "* Unavailable: Final examination marks not updated." << endl << endl;
    }

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Calculates class statistics and identifies all students who achieve the highest and lowest scores
void analyse_component (double marks[], string header, int studentID[], string studentName[]){
    double total = 0, avg, median, standardDeviation = 0;
    int lowest = 0, lowest_counter = 0, highest = 0, highest_counter = 0;

    // Calculate the total marks and identifies the indices of the students with the highest and lowest scores
    for (int i = 0; i < num_student; i++){
        total+=marks[i];
        if (marks[i] < marks[lowest]){
            lowest = i;
        }
        if (marks[i] > marks[highest]){
            highest = i;
        }
    }

    //Calculate the class average
    avg = total/num_student;

    // Sort the student indices in ascending order of marks to obtain the middle value(s) required for median calculation
    int rank [num_student];
    for (int i = 0; i < num_student; i++){
        rank[i] = i;
    }
    int temp;
    for (int i = 0; i < num_student-1; i++){
        for (int j = 0; j < num_student-i-1; j++){
            if (marks[rank[j]] > marks[rank[j+1]]){
                temp = rank[j];
                rank[j] = rank[j+1];
                rank[j+1] = temp;
            }
        }
    }

    if (num_student%2==1){
        // Determine the median using the middle score for an odd number of students
        median = marks[rank[(num_student)/2]];
    }else{
        // or the average of the two middle scores for an even number of students
        median = ( marks[rank[(num_student)/2 - 1]] + marks[rank[(num_student)/2]] )/2.0;
    }

    // Calculate the sum of squared differences between each score and the class average
    for (int count = 0; count < num_student; count++){
        standardDeviation += pow((marks[count] - avg), 2);
    }

    // Calculate the standard deviation
    standardDeviation /= (num_student - 1);
    standardDeviation = sqrt(standardDeviation);


    cout << left << setprecision(2) << fixed;
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw((60-header.length()-9)/2) << "" << to_upper_case(header) << " ANALYSIS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "--------------------- CLASS STATISTICS ---------------------" << endl << endl;

    cout << setw(30) << "Total Number of Students" << ": " << num_student << endl;
    cout << setw(30) << "Average Score" << ": " << avg << endl;
    cout << setw(30) << "Median Score" << ": " << median << endl;
    cout << setw(30) << "Standard Deviation" << ": " << standardDeviation << endl << endl;

    cout << setw(30) << "Highest Score" << ": " << marks[highest] << endl;
    cout << setw(30) << "Lowest Score" << ": " << marks[lowest] << endl << endl;

    cout << "---------------------- HIGHEST SCORE -----------------------" << endl << endl;
    cout << "Highest Score: " << marks[highest] << endl << endl;

    // Display every student whose score matches the highest score
    // This ensures that all students sharing the same highest score are included
    cout << setw(15) << "Student ID" << "Student Name" << endl;
    cout << "------------------------------------------" << endl;
    for (int i = 0; i < num_student; i++){
        if (marks[i] == marks[highest]){
            cout << setw(15) << studentID[i] << studentName[i] << endl;
            highest_counter++;
        }
    }
    cout << endl << "Total: " << highest_counter << " student(s)" << endl << endl;

    cout << "----------------------- LOWEST SCORE -----------------------" << endl << endl;
    cout << "Lowest Score: " << marks[lowest] << endl << endl;

    // Display every student whose score matches the lowest score
    // This ensures that all students sharing the same lowest score are included
    cout << setw(15) << "Student ID" << "Student Name" << endl;
    cout << "------------------------------------------" << endl;
    for (int i = 0; i < num_student; i++){
        if (marks[i] == marks[lowest]){
            cout << setw(15) << studentID[i] << studentName[i] << endl;
            lowest_counter++;
        }
    }
    cout << endl << "Total: " << lowest_counter << " student(s)" << endl << endl;

    cout << "============================================================" << endl;
}


// Handles the sorting selection and coordinates the statistical analysis and student ranking display
int analyse_ranking (double marks[], string header, int studentID[], string studentName[]){
    display_sorting_menu(header);
    if (cin >> choice3){
        cin.clear();
        cin.ignore(1000,'\n');

        // Display the statistical summary and student ranking according to the sorting order selected by the user
        switch(choice3){
            case 1:
                cout << header << endl;
                analyse_component(marks, header, studentID, studentName);
                display_by_ranking(marks, 1, header, studentID, studentName);
                break;
            case 2:
                cout << header << endl;
                analyse_component(marks, header, studentID, studentName);
                display_by_ranking(marks, 0, header, studentID, studentName);
                break;
            case -1:
                exitFlag = 1;
                break;
            case 0:
                break;
            default:
                cout << endl << "Invalid choice!" << endl << endl;
        }
    }else{
        cout << endl << "Invalid choice!" << endl << endl;
        cin.clear();
        cin.ignore(1000,'\n');
        choice3 = 1;
    }
    // Return the selected option to control whether the sorting menu is displayed again
    return choice3;
}


// Classifies students into risk categories based on their coursework contributions and display the corresponding distribution
void risk_analysis (double CWMark[], int studentID[], string studentName[]){
    int lowRisk = 0, moderateRisk = 0, highRisk = 0, veryHighRisk = 0;
    cout << fixed << setprecision(2);

    // Count the students belonging to each risk category based on their coursework contribution
    for(int count = 0; count < num_student; count++){
        if(CWMark[count] >= 40){
            lowRisk++;
        }else if(CWMark[count] >= 30){
            moderateRisk++;
        }else if(CWMark[count] >= 20){
            highRisk++;
        }else{
            veryHighRisk++;
        }
    }

    cout << setprecision(2) << fixed << left;
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(19) << "" << "STUDENT RISK ANALYSIS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "-------------------- RISK DISTRIBUTION ---------------------" << endl << endl;
    cout << setw(20) << "Risk Category" << setw(20) << "Number of Students" << "Percentage" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(20) << "Very High Risk" << setw(20) << veryHighRisk << percentage(veryHighRisk) << "%" << endl;
    cout << setw(20) << "High Risk" << setw(20) << highRisk << percentage(highRisk) << "%" << endl;
    cout << setw(20) << "Moderate Risk" << setw(20) << moderateRisk << percentage(moderateRisk) << "%" << endl;
    cout << setw(20) << "Low Risk" << setw(20) << lowRisk << percentage(lowRisk) << "%" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << setw(20) << "Total" << setw(20) << num_student << percentage(num_student) << endl << endl;


    // List the students in each category so that their individual performance can be indentified by the lecturer
    cout << "--------------------- STUDENTS AT RISK ---------------------" << endl;

    cout << endl << "VERY HIGH RISK" << endl << endl;

    cout << setw(15) << "Student ID" << setw(30) << "Student Name" << "Coursework Contribution" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    if (veryHighRisk == 0){
        cout << "No students found in this category." << endl;
    }else{
        for(int count = 0; count < num_student; count++){
            if(CWMark[count] < 20){
            cout << setw(15) << studentID[count] << setw(30) << studentName[count] << CWMark[count] << endl;
            }
        }
    }
    cout << "----------------------------------------------------------------------" << endl << endl;

    cout << endl << "HIGH RISK" << endl << endl;

    cout << setw(15) << "Student ID" << setw(30) << "Student Name" << "Coursework Contribution" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    if (highRisk == 0){
        cout << "No students found in this category." << endl;
    }else{
        for(int count = 0; count < num_student; count++){
            if(CWMark[count] >= 20 && CWMark[count] < 30){
                cout << setw(15) << studentID[count] << setw(30) << studentName[count] << CWMark[count] << endl;
            }
        }
    }
    cout << "----------------------------------------------------------------------" << endl << endl;

    cout << endl << "MODERATE RISK" << endl << endl;

    cout << setw(15) << "Student ID" << setw(30) << "Student Name" << "Coursework Contribution" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    if (moderateRisk == 0){
        cout << "No students found in this category." << endl;
    }else{
        for(int count = 0; count < num_student; count++){
            if(CWMark[count] >= 30 && CWMark[count] < 40){
                cout << setw(15) << studentID[count] << setw(30) << studentName[count] << CWMark[count] << endl;
            }
        }
    }
    cout << "----------------------------------------------------------------------" << endl << endl;

    cout << endl << "LOW RISK" << endl << endl;

    cout << setw(15) << "Student ID" << setw(30) << "Student Name" << "Coursework Contribution" << endl;
    cout << "----------------------------------------------------------------------" << endl;
    if (lowRisk == 0){
        cout << "No students found in this category." << endl;
    }else{
        for(int count = 0; count < num_student; count++){
            if(CWMark[count] >= 40){
                cout << setw(15) << studentID[count] << setw(30) << studentName[count] << CWMark[count] << endl;
            }
        }
    }
    cout << "----------------------------------------------------------------------" << endl << endl;

    cout << "============================================================" << endl;
}


// Display the assessment components available for grade distribution analysis
void display_submenu7 (){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(16) << "" << "GRADE DISTRIBUTION ANALYSIS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Test 1 (10%)" << endl;
    cout << "2. Timed-based Programming 1 (8%)" << endl;
    cout << "3. Test 2 (10%)" << endl;
    cout << "4. Timed-based Programming 2 (8%)" << endl;
    cout << "5. Report-based Programming (8%)" << endl;
    cout << "6. Compulsory Weekly Programming (6%)" << endl;
    cout << "7. Final Examination (50%)" << (isFinalUpdated ? "" : "*") << endl;
    cout << "8. Overall Total Marks (100%)" << (isFinalUpdated ? "" : "*") << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    if (!isFinalUpdated){
        cout << "* Unavailable: Final examination marks not updated." << endl << endl;
    }

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Calculates the percentage of students represented by a given student count
double percentage (int num){
    return (static_cast<double>(num)/num_student)*100.0;
}


// Calculates the grade distribution, identifies the most common grade and displays students who fail the selected component
void grade_distribution (double marks[], string header, int studentID[], string studentName[]){
    int grade_counters[8], common_grade = 0;

    // Initialises the grade counters before processing student records
    for (int count = 0; count < 8; count++){
        grade_counters[count] = 0;
    }

    // Classify each student's mark and increment the corresponding grade counter
    for (int count = 0; count < num_student; count++){
        if (get_grade(marks[count]) == "A"){
            grade_counters[0]++;
        }else if (get_grade(marks[count]) == "A-"){
            grade_counters[1]++;
        }else if (get_grade(marks[count]) == "B+"){
            grade_counters[2]++;
        }else if (get_grade(marks[count]) == "B"){
            grade_counters[3]++;
        }else if (get_grade(marks[count]) == "B-"){
            grade_counters[4]++;
        }else if (get_grade(marks[count]) == "C+"){
            grade_counters[5]++;
        }else if (get_grade(marks[count]) == "C"){
            grade_counters[6]++;
        }else if (get_grade(marks[count]) == "Failed"){
            grade_counters[7]++;
        }
    }

    cout << setprecision(2) << fixed << left;
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw((60 - header.length() - 19)/2) << "" << to_upper_case(header) << " GRADE DISTRIBUTION" << endl;
    cout << "============================================================" << endl << endl;

    cout << setw(10) << "Grade" << setw(24) << "Number of Students" << "Percentage" << endl;
    cout << "------------------------------------------------------" << endl;
    cout << left << setw(10) << "A" << setw(24) << grade_counters[0] << setw(5) << right << percentage(grade_counters[0]) << "%" << endl;
    cout << left << setw(10) << "A-" << setw(24) << grade_counters[1] << setw(5) << right << percentage(grade_counters[1]) << "%" << endl;
    cout << left << setw(10) << "B+" << setw(24) << grade_counters[2] << setw(5) << right << percentage(grade_counters[2]) << "%" << endl;
    cout << left << setw(10) << "B" << setw(24) << grade_counters[3] << setw(5) << right << percentage(grade_counters[3]) << "%" << endl;
    cout << left << setw(10) << "B-" << setw(24) << grade_counters[4] << setw(5) << right << percentage(grade_counters[4]) << "%" << endl;
    cout << left << setw(10) << "C+" << setw(24) << grade_counters[5] << setw(5) << right << percentage(grade_counters[5]) << "%" << endl;
    cout << left << setw(10) << "C" << setw(24) << grade_counters[6] << setw(5) << right << percentage(grade_counters[6]) << "%" << endl;
    cout << left << setw(10) << "Failed" << setw(24) << grade_counters[7] << setw(5) << right << percentage(grade_counters[7]) << "%" << endl;
    cout << "------------------------------------------------------------" << endl;
    cout << left << setw(10) << "Total" << setw(24) << num_student << "100.00%" << endl << endl;

    // Identify the grade with the highest number of students
    cout << "Most common grade: ";
    for (int count = 0; count < 8; count++){
        if (grade_counters[count] > grade_counters[common_grade]){
            common_grade = count;
        }
    }
    switch (common_grade){
        case 0:
            cout << "A";
            break;
        case 1:
            cout << "A-";
            break;
        case 2:
            cout << "B+";
            break;
        case 3:
            cout << "B";
            break;
        case 4:
            cout << "B-";
            break;
        case 5:
            cout << "C+";
            break;
        case 6:
            cout << "C";
            break;
        case 7:
            cout << "Failed";
            break;
    }
    cout << left << endl << endl;

    cout << "--------------------- PASSING ANALYSIS ---------------------" << endl << endl;

    cout << "Number of Students Passed: " << setw(4) << num_student - grade_counters[7] << " (" << percentage(num_student - grade_counters[7]) << "%)" << endl;
    cout << "Number of Students Failed: " << setw(4) << grade_counters[7] << " (" << percentage(grade_counters[7]) << "%)" << endl << endl;

    // Retrieve and display the records of students whose marks fail below the passing grade threshold
    cout << "--------------------- FAILED STUDENTS ----------------------" << endl << endl;

    cout << setw(15) << "Student ID" << setw(30) << "Student Name" << "Score" << endl;
    cout << "------------------------------------------------------------" << endl;
    for (int output = 0, count = 0; output < grade_counters[7] && count < num_student; count++){
        if (get_grade(marks[count])=="Failed"){
            cout << setw(15) << studentID[count] << setw(30) << studentName[count] << marks[count] << endl;
            output++;
        }
    }
    cout << "------------------------------------------------------------" << endl;
    cout << "============================================================" << endl;
}


// Displays the available methods for updating final examination marks
void display_submenu8 (){
    cout << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(14) << "" << "UPDATE FINAL EXAMINATION RESULTS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "1. Update All Students' Results" << endl;
    cout << "2. Update Results by Student ID" << endl << endl;

    cout << "0. Return to Previous Menu" << endl << endl;

    cout << "------------------------------------------------------------" << endl;
    cout << "Enter your choice: ";
}


// Prompts the user to enter final examination marks for students in the order of their student IDs
void update_all (double finalMark[], double totalMark[], double CWMark[], int studentID[]){
    cout << left << endl << endl;
    cout << "============================================================" << endl;
    cout << setw(8) << "" << "UPDATE ALL STUDENTS' FINAL EXAMINATION MARKS" << endl;
    cout << "============================================================" << endl << endl;

    cout << "Enter the final examination marks for each student below." << endl << endl;
    cout << "[ -11] Return to the previous menu." << endl;
    cout << "[-111] Skip the current student." << endl << endl;
    cout << "------------------------------------------------------------" << endl;

    // Prompts the user to enter each student's final examination mark
    // Special negative values are reserved for navigation commands
    int temp;
    bool isValid;
    for (int count = 0; count < num_student; count++){

        // Repeat the prompt until a valid mark or navigation command is entered
        do{
            isValid = 0;
            cout << studentID[count] << ": ";
            if (cin >> temp){
                cin.clear();
                cin.ignore(1000,'\n');
                if (temp == -1){
                    exitFlag = 1;
                    return;
                }
                if (temp == -11){
                    break;
                }
                if (temp == -111){
                    break;
                }
                if (temp < 0 || temp > 100){
                    cout << endl << "[!] Invalid Mark. Please reenter a valid mark between 0 and 100." << endl << endl;
                }else{
                    isValid = 1;
                    finalMark[count] = temp;

                    //Recalculates the student's overall mark after a valid entry
                    totalMark[count] = finalMark[count]/2 + CWMark[count];
                }
            }else{
                cout << endl << "[!] Invalid Mark. Please reenter a valid mark between 0 and 100." << endl << endl;
                cin.clear();
                cin.ignore(1000,'\n');
            }
        } while (!isValid);
        if (temp == -11){
            break;
        }
    }
    cout << "------------------------------------------------------------" << endl << endl;

    cout << "============================================================" << endl;
    cout << setw(14) << "" << "FINAL EXAMINATION MARKS UPDATED" << endl;
    cout << "============================================================" << endl << endl;

    cout << "The final examination marks entered have been successfully" << endl;
    cout << "updated." << endl << endl;

    // Check whether every student has a valid final examination mark before enabling final examination analysis and ranking
    isFinalUpdated = 1;
    for (int count = 0; count < num_student; count++){
        if (finalMark[count] < 0){
            isFinalUpdated = 0;
            break;
        }
    }
    if (isFinalUpdated){
        cout << "All " << num_student << " students' final examination marks have been" << endl;
        cout << "successfully updated." << endl << endl;
    }
}


// Searches for a student by ID and updates their final examination mark
void update_by_id (int studentID[], double finalMark[], double totalMark[], double CWMark[], string studentName[]){
    int searchID;
    int temp;
    bool found;

    do{
        cout << left << endl << endl;
        cout << "============================================================" << endl;
        cout << setw(8) << "" << "UPDATE FINAL EXAMINATION MARK BY STUDENT ID" << endl;
        cout << "============================================================" << endl << endl;
        cout << "Enter the Student ID of the student whose mark you wish" << endl;
        cout << "to update." << endl << endl;
        cout << "[-11] Return to the previous menu." << endl << endl;
        cout << "------------------------------------------------------------" << endl;

        found = 0;
        cout << endl;
        cout << "Enter Student ID: ";
        if (cin >> searchID){
            cin.clear();
            cin.ignore(1000,'\n');
            if (searchID == -1){
                exitFlag = 1;
                return;
            }
            if (searchID == -11){
                return;
            }

            // Search for the specified student ID among the stored student records
            for (int count = 0; count < num_student; count++){
                if (studentID[count] == searchID){
                    found = 1;

                    do {
                        cout << endl;
                        cout << setw(25) << "Student Name" << ": " << studentName[count] << endl;
                        cout << setw(25) << "Final Examination Mark" << ": ";
                        if (cin >> temp){
                            cin.clear();
                            cin.ignore(1000,'\n');
                            if (temp == -1){
                                exitFlag = 1;
                                return;
                            }
                            if (temp == -11){
                                return;
                            }
                            if (temp < 0 || temp > 100){
                                cout << endl << "[!] Invalid Mark. Please reenter a valid mark between 0 and 100." << endl;
                            }else{
                                finalMark[count] = temp;
                                // Update the student's overall mark using the newly entered examination mark
                                totalMark[count] = finalMark[count]/2 + CWMark[count];
                                cout << endl << "Final examination mark updated successfully!" << endl << endl;
                                cout << "------------------------------------------------------------" << endl;

                                // Recheck the availability of final examination marks for the entire class
                                isFinalUpdated = 1;
                                for (int count = 0; count < num_student; count++){
                                    if (finalMark[count]==-1){
                                        isFinalUpdated = 0;
                                        break;
                                    }
                                }
                                break;
                            }
                        }else{
                            cout << endl << "[!] Invalid Mark. Please reenter a valid mark between 0 and 100." << endl;
                            cin.clear();
                            cin.ignore(1000,'\n');
                        }
                    } while(true);
                    break;
                }
            }
            if (!found){
                cout << endl;
                cout << "------------------------------------------------------------" << endl;
                cout << "Student ID not found." << endl;
                cout << "------------------------------------------------------------" << endl << endl;
            }
        }else{
            cout << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << endl << "Invalid Student ID!" << endl << endl;
            cout << "------------------------------------------------------------" << endl << endl;
            cin.clear();
            cin.ignore(1000,'\n');
        }

        do {
            cout << endl;
            cout << "1. Update Another Student" << endl;
            cout << "0. Return to Previous Menu" << endl << endl;
            cout << "------------------------------------------------------------" << endl;
            cout << "Enter your choice: ";
            if (cin >> choice3){
                cin.clear();
                cin.ignore(1000,'\n');
                switch (choice3){
                    case -1:
                        exitFlag = 1;
                        return;
                    case 0:
                        return;
                    case 1:
                        break;
                    default:
                        cout << endl << "Invalid choice!" << endl << endl;
                }
            }else{
                cout << endl << "Invalid choice!" << endl << endl;
                cin.clear();
                cin.ignore(1000,'\n');
            }
        } while(choice3 != 1);
    } while (true);
}


// Calculates a student's weighted coursework contribution using the prescribed assessment weightings
double calc_CW_Mark (int count, int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[]){
    // Multiply each assessment mark by its corresponding coursework weighting
    return CW1[count]*0.1 + CW2[count]*0.08 + CW3[count]*0.1 + CW4[count]*0.08 + CW5[count]*0.08 + CW6[count]*0.06;
}


// Calculates the minimum final examination marks required to achieve a specified target overall mark
double predictor (double CWMark, int targetMark){
    // Convert the remaining marks needed to reach the target overall mark into the equivalent final examination mark out of 100
    return (targetMark - CWMark)/50*100;
}


// Determines the grade corresponding to a given mark based on the established grade boundaries
string get_grade (double marks){
    string grade;
    // Check the grade boundaries from highest to lowest to determine the student's corresponding grade
    if (marks > 100){
        return "Invalid";
    }else if (marks >= GRADE_A){
        return "A";
    }else if (marks >= GRADE_A_MINUS){
        return "A-";
    }else if (marks >= GRADE_B_PLUS){
        return "B+";
    }else if (marks >= GRADE_B){
        return "B";
    }else if (marks >= GRADE_B_MINUS){
        return "B-";
    }else if (marks >= GRADE_C_PLUS){
        return "C+";
    }else if (marks >= GRADE_C){
        return "C";
    }else if (marks >= 0){
        return "Failed";
    }else {
        return "Invalid";
    }
}


// Generates the overall prediction report containing all students' coursework contributions and final examination requirements
void prediction_report (ofstream &outFile, string fileName, int studentID[], string studentName[], double CWMark[]){

    // Create Overall Prediction Report
    // Open the output file to generate the overall prediction report
    outFile.open(fileName.c_str());

    outFile << "=========================================================" << endl;
    outFile << "CCA101 FINAL EXAMINATION PREDICTION REPORT" << endl;
    outFile << "=========================================================" << endl << endl;

    outFile << setw(17) << left << "ID" << setw(16) << "Name" << setw(13) << "CW Mark" << setw(12) << "A" << setw(12) << "A-" <<  setw(12) << "B+" << setw(12) << "B" << setw(12) << "B-" << setw(12) << "C+" << "C" << endl;

    outFile << "-----------------------------------------------------------------------------------------------------------------------------" << endl;

    outFile << left << setprecision(2) << fixed;

    // Write the coursework contribution and predicted final examination marks for every student into the report
    for (int count = 0; count < num_student; count++){
        outFile << setw(8) << left << studentID[count];
        outFile << setw(25) << studentName[count];
        outFile << setw(6) << right << CWMark[count] << setw(2) << "" ;
        if (CWMark[count]>=(GRADE_A-50)){
            outFile << setw(8) << predictor(CWMark[count], GRADE_A) << setw(4) << "" ;
        }else{
            outFile << " Impossible ";
        }

        if (CWMark[count]>=(GRADE_A_MINUS-50)){
            outFile << setw(8) << predictor(CWMark[count], GRADE_A_MINUS) << setw(4) << "" ;
        }else{
            outFile << " Impossible ";
        }

        if (CWMark[count]>=(GRADE_B_PLUS-50)){
            outFile << setw(8) << predictor(CWMark[count], GRADE_B_PLUS) << setw(4) << "" ;
        }else{
            outFile << " Impossible ";
        }

        if (CWMark[count]>=(GRADE_B-50)){
            outFile << setw(8) << predictor(CWMark[count], GRADE_B) << setw(4) << "" ;
        }else{
            outFile << " Impossible ";
        }

        if (CWMark[count]>=(GRADE_B_MINUS-50)){
            outFile << setw(8) << predictor(CWMark[count], GRADE_B_MINUS) << setw(4) << "" ;
        }else{
            outFile << " Impossible ";
        }

        if (CWMark[count]>=GRADE_C_PLUS){
            outFile << "  Achieved  ";
        }else{
            outFile << setw(8) << predictor(CWMark[count], GRADE_C_PLUS) << setw(4) << "" ;
        }

        if (CWMark[count]>=GRADE_C){
            outFile << "  Achieved  " << endl;
        }else{
            outFile << setw(8) << predictor(CWMark[count], GRADE_C) << setw(4) << "" << endl;
        }
    }
    outFile << "=============================================================================================================================" << endl;
}


// Generates an individual student performance report containing coursework results, grade predictions and performance analysis
void student_report (int count, int studentID[], string studentName[], double CWMark[], int CW1[], int CW2[], int CW3[], int CW4[], int CW5[], int CW6[], double finalMark[], double totalMark[]){
    // Use the student's matric number to create a uniquely named report file
    string fileName = to_string(studentID[count]) + ".txt";

    // Creates a separate report file for the current student
    ofstream reportFile(fileName);

    reportFile << left << setprecision(2) << fixed;
    reportFile << "===================================================================================" << endl;
    reportFile << "CCA101 STUDENT PERFORMANCE REPORT" << endl;
    reportFile << "===================================================================================" << endl << endl;

    reportFile << "Student ID   : " << studentID[count] << endl;
    reportFile << "Student Name : " << studentName[count] << endl << endl;

    reportFile << "-----------------------------------------------------------------------------------" << endl;
    reportFile << "COURSEWORK PERFORMANCE" << endl;
    reportFile << "-----------------------------------------------------------------------------------" << endl;
    reportFile << setw(32) << "CW1 - Test 1" << " : " << CW1[count] << endl;
    reportFile << setw(32) << "CW2 - Timed Programming 1" << " : " << CW2[count] << endl;
    reportFile << setw(32) << "CW3 - Test 2" << " : " << CW3[count] << endl;
    reportFile << setw(32) << "CW4 - Timed Programming 2" << " : " << CW4[count] << endl;
    reportFile << setw(32) << "CW5 - Report-Based Programming" << " : " << CW5[count] << endl;
    reportFile << setw(32) << "CW6 - Weekly Programming" << " : " << CW6[count] << endl << endl;

    reportFile << setw(32) << "Coursework Contribution (50%)" << " : " << CWMark[count] << endl << endl;

    reportFile << "-----------------------------------------------------------------------------------" << endl;
    reportFile << "FINAL EXAMINATION PREDICTION" << endl;
    reportFile << "-----------------------------------------------------------------------------------" << endl << endl;

    reportFile << setw(16) << "Target Grade" << setw(23) << "Target Overall Mark" << "Required Final Exam Mark" << endl;
    reportFile << "-------------------------------------------------------------------" << endl;
    reportFile << setw(16) << left << "A" << setw(23) << GRADE_A;
    if (CWMark[count]>=(GRADE_A-50)){
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_A) << endl;
    }else{
        reportFile << "IMPOSSIBLE" << endl;
    }

    reportFile << setw(16) << left << "A-" << setw(23) << GRADE_A_MINUS;
    if (CWMark[count]>=(GRADE_A_MINUS-50)){
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_A_MINUS) << endl;
    }else{
        reportFile << "IMPOSSIBLE" << endl;
    }

    reportFile << setw(16) << left << "B+" << setw(23) << GRADE_B_PLUS;
    if (CWMark[count]>=(GRADE_B_PLUS-50)){
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_B_PLUS) << endl;
    }else{
        reportFile << "IMPOSSIBLE" << endl;
    }

    reportFile << setw(16) << left << "B" << setw(23) << GRADE_B;
    if (CWMark[count]>=(GRADE_B-50)){
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_B) << endl;
    }else{
        reportFile << "IMPOSSIBLE" << endl;
    }

    reportFile << setw(16) << left << "B-" << setw(23) << GRADE_B_MINUS;
    if (CWMark[count]>=(GRADE_B_MINUS-50)){
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_B_MINUS) << endl;
    }else{
        reportFile << "IMPOSSIBLE" << endl;
    }

    reportFile << setw(16) << left << "C+" << setw(23) << GRADE_C_PLUS;
    if (CWMark[count]>=GRADE_C_PLUS){
        reportFile << "ALREADY ACHIEVED" << endl;
    }else{
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_C_PLUS) << endl;
    }

    reportFile << setw(16) << left << "C" << setw(23) << GRADE_C;
    if (CWMark[count]>=GRADE_C){
        reportFile << "ALREADY ACHIEVED" << endl;
    }else{
        reportFile << setw(5) << right << predictor (CWMark[count], GRADE_C) << endl;
    }

    reportFile << endl;

    reportFile << "-----------------------------------------------------------------------------------" << endl;
    reportFile << "PERFORMANCE STATUS" << endl;
    reportFile << "-----------------------------------------------------------------------------------" << endl;

    reportFile << left << setw(18) << "Current Standing" << " : ";
    if (CWMark[count]>=45){
        reportFile << "Excellent";
    }else if (CWMark[count]>=40){
        reportFile << "Very Good";
    }else if (CWMark[count]>=35){
        reportFile << "Good";
    }else if (CWMark[count]>=25){
        reportFile << "Pass";
    }else{
        reportFile << "Needs Improvement";
    }
    reportFile << endl;

    reportFile << setw(18) << "Risk Category" << " : ";
    if (CWMark[count]>=40){
        reportFile << "Low Risk";
    }else if (CWMark[count]>=30){
        reportFile << "Moderate Risk";
    }else if (CWMark[count]>=20){
        reportFile << "High Risk";
    }else{
        reportFile << "Very High Risk";
    }
    reportFile << endl << endl;

    reportFile << "Remarks:" << endl;
    if (CWMark[count]>=46){
        reportFile << "Excellent work! You are performing exceptionally well in the coursework component." << endl;
        reportFile << "Securing a pass or a grade C+ is already guaranteed based on your current coursework performance." << endl;
        reportFile << "Keep up the excellent work and aim for an even higher final grade!" << endl;
    }else if (CWMark[count]>=40){
        reportFile << "You are performing well in the coursework component. Securing a pass" << endl;
        reportFile << "or a grade C is already guaranteed based on your current coursework" << endl;
        reportFile << "performance." << endl;
    }else if (CWMark[count]>=30){
        reportFile << "Your coursework performance is satisfactory, but there is still room for improvement." << endl;
        reportFile << "You should strengthen your understanding of the course content and dedicate more time" << endl;
        reportFile << "to revision to increase your chances of achieving a passing grade" << endl;
    }else if (CWMark[count]>=20){
        reportFile << "Your current coursework performance is below the desired level. You may face difficulties" << endl;
        reportFile << "achieving a passing grade if your performance does not improve. Seek guidance from your" << endl;
        reportFile << "lecturer, identify your weak areas, and work on improving them before the final examination." << endl;
    }else{
        reportFile << "Your current coursework performance indicates a significant risk of failing the course." << endl;
        reportFile << "Immediate improvement is strongly recommended. Seek academic support from your lecturer," << endl;
        reportFile << "revisit the fundamental concepts, and dedicate more time to preparation for the final" << endl;
        reportFile << "examination." << endl;
    }

    reportFile << endl;

    reportFile << "===================================================================================" << endl << endl << endl;

    // Append the actual final examination results if they have been updated
    if (finalMark[count]>=0){
        reportFile << setw(30) << "Final Examination Marks" << ": " << finalMark[count] << endl;
        reportFile << setw(30) << "Overall Total Marks" << ": " << totalMark[count] << endl;
        reportFile << setw(30) << "Grade" << ": " << get_grade(totalMark[count]) << endl << endl;

        reportFile << "===================================================================================" << endl;
    }

    reportFile.close();
}