#include<iostream>
#include<fstream>
#include<vector>
#include<string>
#include<cstdlib>

using namespace std;


char score2grade(int score){
    if(score >= 80) return 'A';
    if(score >= 70) return 'B';
    if(score >= 60) return 'C';
    if(score >= 50) return 'D';
    else return 'F';
}

string toUpperStr(string x){
    string y = x;
    for(size_t i = 0; i < x.size(); i++) y[i] = toupper(x[i]);
    return y;
}

void importDataFromFile(string filename, vector<string> &names, vector<int> &scores, vector<char> &grades){
    ifstream source(filename.c_str());
    string textline;
    while(getline(source, textline)){
        size_t pos = textline.find(':'); 
        if(pos != string::npos){
            string name = textline.substr(0, pos);
            names.push_back(name);
            
            const char *s = textline.c_str() + pos + 1;
            char *endptr;
            int s1 = strtol(s, &endptr, 10);
            int s2 = strtol(endptr, &endptr, 10);
            int s3 = strtol(endptr, NULL, 10);
            
            int total = s1 + s2 + s3;
            scores.push_back(total);
            grades.push_back(score2grade(total));
        }
    }
}

void getCommand(string &command, string &key){
    cout << "Please input your command:\n"; 
    string line;
    getline(cin, line);
    size_t space = line.find_first_of(" \t"); 
    if(space == string::npos){
        command = line;
        key = "";
    }else{
        command = line.substr(0, space);
        size_t keyStart = line.find_first_not_of(" \t", space);
        if(keyStart == string::npos){
            key = "";
        }else{
            key = line.substr(keyStart);
        }
    }
}

void searchName(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    cout << "---------------------------------\n";
    bool found = false;
    for(size_t i = 0; i < names.size(); i++){
        if(toUpperStr(names[i]) == key){
            cout << names[i] << "'s score = " << scores[i] << "\n";
            cout << names[i] << "'s grade = " << grades[i] << "\n";
            found = true;
            break;
        }
    }
    if(!found){
        cout << "Cannot found.\n";
    }
    cout << "---------------------------------\n";
}

void searchGrade(vector<string> &names, vector<int> &scores, vector<char> &grades, string key){
    cout << "---------------------------------\n";
    bool found = false;
    if(key.length() > 0){
        char k = key[0];
        for(size_t i = 0; i < names.size(); i++){
            if(grades[i] == k){
                cout << names[i] << " (" << scores[i] << ")\n";
                found = true;
            }
        }
    }
    if(!found){
        cout << "Cannot found.\n";
    }
    cout << "---------------------------------\n";
}


int main(){
    string filename = "name_score.txt";
    vector<string> names;
    vector<int> scores;
    vector<char> grades; 
    importDataFromFile(filename, names, scores, grades);
    
    do{
        string command, key;
        getCommand(command,key);
        command = toUpperStr(command);
        key = toUpperStr(key);
        if(command == "EXIT") break;
        else if(command == "GRADE") searchGrade(names, scores, grades, key);
        else if(command == "NAME") searchName(names, scores, grades, key);
        else{
            cout << "---------------------------------\n";
            cout << "Invalid command.\n";
            cout << "---------------------------------\n";
        }
    }while(true);
    
    return 0;
}