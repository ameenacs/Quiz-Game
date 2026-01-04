/*
========================================================
Console Based Quiz Game
Course: Programming Fundamentals (CS1002)
Department: Computer Science

Features:
- Categories & Difficulty Levels
- Randomized Questions
- Timed Questions
- Lifelines System
- Streak Bonus & Negative Marking
- High Scores & Session Logs
- Review Incorrect Answers
- Auto-Save & Resume Quiz

========================================================
*/
#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>    //random shuffle
#include <vector>       //a dynamic array
#include <ctime>        //for randomization and timer
#include <cctype>       //for toupper
using namespace std;

struct question {
    string difficulty;
    string text;
    string options[4];
    int correct_option;
};

void load_questions(int category_choice,char difficulty_level,vector<question>& quiz_bank){
    string filename;
    switch(category_choice){
        case 1:
            filename = "mcqs files/science.txt";
            break;
        case 2:
            filename = "mcqs files/computer.txt";
            break;
        case 3:
            filename = "mcqs files/sports.txt";
            break;
        case 4:
            filename = "mcqs files/history.txt";
            break;
        case 5:
            filename = "mcqs files/iq.txt";
            break;
    default:
        cout << "Error! Choose right subject.";
    }

    ifstream file (filename);               //open the file
    
    if (!file.is_open()) {
        cout << "Error opening file: " << filename << endl;
        return;
    } 

    question temp;
    string diff_line;

    while (getline(file,diff_line)){
        if (diff_line.empty())              // Skip empty lines
        continue;    
        getline(file,temp.text);            //read question
        for(int i=0;i<4;i++){
            getline(file,temp.options[i]);  //read options
        }
    file>>temp.correct_option;              //read correct option
    file.ignore();
    temp.difficulty=diff_line;
    if(toupper(diff_line[0])==toupper(difficulty_level))
        quiz_bank.push_back(temp);          //add to vector
    }
    if (quiz_bank.empty()) 
    cout << "No questions found for this category/difficulty.\n";
    
    file.close();                           //close the file
}   
void save_score(string name,int score) {
    ofstream file("high_scores.txt",ios::app); 
    if (file.is_open()) {
        file <<name<<": "<<score<<endl;
        file.close();
    } 
}

void start_quiz(){
    cin.ignore(1000, '\n');
    string name;
    cout << "Enter Name: ";
    getline(cin,name);

    int category_choice; 
    cout << "Category:\n1.Science 2.Computer 3.Sports 4.History 5.IQ\n";
    cin >> category_choice;

    char difficulty_level; 
    cout << "Difficulty (E/M/H): ";
    cin >> difficulty_level;

    vector<question> quiz_bank;
    load_questions(category_choice,difficulty_level,quiz_bank);

    random_shuffle(quiz_bank.begin(),quiz_bank.end());
    
    int score=0;
    for(int i=0 ; i<quiz_bank.size() && i<10; i++){
        cout<<"\nQuestion # "<<i+1<<":"<<quiz_bank[i].text<<endl;
        for(int j=0 ; j<4 ; j++){
            cout<<j+1<<"."<<quiz_bank[i].options[j]<<endl;
        }
    int ans;
    cout<<"Enter answer (1-4): ";
    cin>>ans;
    if(ans<1 || ans>4){
        cout << "Invalid option!\n";
        continue;
    }
    if(ans==quiz_bank[i].correct_option){
        cout<<"Correct! +10 points."<<endl;
        score+=10;
    }
    else
        cout<<"Wrong!\nCorrect answer was: Option "<<quiz_bank[i].correct_option<<endl;
    }
    cout<<name<<"!\nYour Final Score: " << score << endl;
    save_score(name, score);
}

void view_high_score(){
    ifstream file("high_scores.txt");
    string line;

    if (!file.is_open()) {
        cout << "No high scores found.\n";
        return;
    }

    cout << "\n--- HIGH SCORES ---\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}
           
void display_menu(){

}

int main() {
    int choice;
    bool running=true;

    while(running){
        cout << "\n===== WELCOME TO QUIZ MASTER! =====" << endl;
        cout << "1.Start Quiz" << endl;
        cout << "2. View High Score" << endl;
        cout << "3. Exit Game" << endl;
        cout << "Select option of your choice (1-3): ";
        cin >> choice;
        
        switch(choice){
            case 1:
                start_quiz();
                break;
            case 2:
                view_high_score();
                break;
            case 3:
                char confirm;
                cout<<"Are you sure you want to exit? (Y/N): ";
                cin>>confirm;
                if(toupper(confirm)=='Y'){
                    cout<<"Thank you for playing Quiz Master!Good Bye!"<<endl;
                    running=false;
                }
                break;
            default:
                cout<<"Invalid selection. Please try again."<<endl;
            }
    }   
    return 0;
}