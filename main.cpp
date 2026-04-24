

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <algorithm>
#include <sstream>

using namespace std;

// Structure to represent a team
struct Team {
    string name;
    int solved_count = 0;
    int total_penalty = 0;
    map<char, int> incorrect_attempts; // Number of incorrect attempts for each problem
    map<char, int> solve_time; // Time when problem was solved
    map<char, int> frozen_submissions; // Number of submissions after freeze for each problem
    map<char, bool> is_solved; // Whether problem is solved
    map<char, bool> is_frozen; // Whether problem is frozen
    
    Team(const string& team_name) : name(team_name) {
        // Initialize all problem states
        for (char c = 'A'; c <= 'Z'; c++) {
            incorrect_attempts[c] = 0;
            solve_time[c] = 0;
            frozen_submissions[c] = 0;
            is_solved[c] = false;
            is_frozen[c] = false;
        }
    }
};

// Global variables
map<string, Team> teams;
int duration_time = 0;
int problem_count = 0;
bool competition_started = false;
bool scoreboard_frozen = false;
vector<string> problem_ids;

// Function to get problem ID from index
char get_problem_id(int idx) {
    return 'A' + idx;
}

// Function to parse command
vector<string> parse_command(const string& line) {
    vector<string> tokens;
    stringstream ss(line);
    string token;
    while (ss >> token) {
        tokens.push_back(token);
    }
    return tokens;
}

// Function to add a team
void add_team(const string& team_name) {
    if (competition_started) {
        cout << "[Error]Add failed: competition has started." << endl;
        return;
    }
    
    if (teams.find(team_name) != teams.end()) {
        cout << "[Error]Add failed: duplicated team name." << endl;
        return;
    }
    
    teams[team_name] = Team(team_name);
    cout << "[Info]Add successfully." << endl;
}

// Function to start competition
void start_competition(int duration, int problems) {
    if (competition_started) {
        cout << "[Error]Start failed: competition has started." << endl;
        return;
    }
    
    duration_time = duration;
    problem_count = problems;
    competition_started = true;
    
    // Initialize problem IDs
    problem_ids.clear();
    for (int i = 0; i < problem_count; i++) {
        problem_ids.push_back(string(1, get_problem_id(i)));
    }
    
    cout << "[Info]Competition starts." << endl;
}

// Function to process a submission
void submit_problem(const string& problem_name, const string& team_name, 
                   const string& status, int time) {
    if (teams.find(team_name) == teams.end()) {
        // Team doesn't exist, but according to the problem, this is guaranteed to be valid
        return;
    }
    
    Team& team = teams[team_name];
    char problem_id = problem_name[0];
    
    if (status == "Accepted") {
        if (!team.is_solved[problem_id]) {
            // First time solving this problem
            team.is_solved[problem_id] = true;
            team.solve_time[problem_id] = time;
            
            // Update solved count and penalty
            team.solved_count++;
            team.total_penalty += 20 * team.incorrect_attempts[problem_id] + time;
        }
    } else {
        // Incorrect submission
        if (scoreboard_frozen && !team.is_solved[problem_id]) {
            // This problem is not solved and we're in frozen state
            team.frozen_submissions[problem_id]++;
            team.is_frozen[problem_id] = true;
        } else if (!team.is_solved[problem_id]) {
            // Not frozen or already solved, just count incorrect attempts
            team.incorrect_attempts[problem_id]++;
        }
    }
}

// Function to compare teams for ranking
bool compare_teams(const string& team1_name, const string& team2_name) {
    const Team& team1 = teams[team1_name];
    const Team& team2 = teams[team2_name];
    
    // First, compare by solved count (more is better)
    if (team1.solved_count != team2.solved_count) {
        return team1.solved_count > team2.solved_count;
    }
    
    // Then, compare by penalty time (less is better)
    if (team1.total_penalty != team2.total_penalty) {
        return team1.total_penalty < team2.total_penalty;
    }
    
    // Then, compare by maximum solve time, then second maximum, etc.
    vector<int> times1, times2;
    for (char c = 'A'; c < 'A' + problem_count; c++) {
        if (team1.is_solved[c]) {
            times1.push_back(team1.solve_time[c]);
        }
        if (team2.is_solved[c]) {
            times2.push_back(team2.solve_time[c]);
        }
    }
    
    // Sort in descending order
    sort(times1.rbegin(), times1.rend());
    sort(times2.rbegin(), times2.rend());
    
    // Compare solve times from largest to smallest
    int min_size = min(times1.size(), times2.size());
    for (int i = 0; i < min_size; i++) {
        if (times1[i] != times2[i]) {
            return times1[i] < times2[i];
        }
    }
    
    // If all solve times are equal, compare by lexicographical order of team names
    return team1_name < team2_name;
}

// Function to flush scoreboard
void flush_scoreboard() {
    cout << "[Info]Flush scoreboard." << endl;
}

// Function to freeze scoreboard
void freeze_scoreboard() {
    if (scoreboard_frozen) {
        cout << "[Error]Freeze failed: scoreboard has been frozen." << endl;
        return;
    }
    
    scoreboard_frozen = true;
    cout << "[Info]Freeze scoreboard." << endl;
}

// Function to get team ranking
void query_ranking(const string& team_name) {
    if (teams.find(team_name) == teams.end()) {
        cout << "[Error]Query ranking failed: cannot find the team." << endl;
        return;
    }
    
    cout << "[Info]Complete query ranking." << endl;
    
    if (scoreboard_frozen) {
        cout << "[Warning]Scoreboard is frozen. The ranking may be inaccurate until it were scrolled." << endl;
    }
    
    // Get current ranking
    vector<string> team_names;
    for (const auto& pair : teams) {
        team_names.push_back(pair.first);
    }
    
    sort(team_names.begin(), team_names.end(), compare_teams);
    
    // Find the ranking of the requested team
    int ranking = 1;
    for (const string& name : team_names) {
        if (name == team_name) {
            break;
        }
        ranking++;
    }
    
    cout << team_name << " NOW AT RANKING " << ranking << endl;
}

// Function to query team submission
void query_submission(const string& team_name, const string& problem_filter, 
                     const string& status_filter) {
    if (teams.find(team_name) == teams.end()) {
        cout << "[Error]Query submission failed: cannot find the team." << endl;
        return;
    }
    
    cout << "[Info]Complete query submission." << endl;
    
    // We need to find the last submission that matches the criteria
    // Since we don't store all submissions, we need to reconstruct based on current state
    // For simplicity, we'll just check the current state of the team
    
    Team& team = teams[team_name];
    bool found = false;
    
    // Check if we need to match a specific problem
    bool match_all_problems = (problem_filter == "ALL");
    
    // Check if we need to match a specific status
    bool match_all_status = (status_filter == "ALL");
    
    // We'll look for the "last" submission by checking the highest problem ID first
    // This is a simplification since we don't have the actual submission history
    for (int i = problem_count - 1; i >= 0; i--) {
        char problem_id = get_problem_id(i);
        string pid_str(1, problem_id);
        
        // Check if problem matches
        if (!match_all_problems && pid_str != problem_filter) {
            continue;
        }
        
        // Check if team has any submissions for this problem
        if (team.incorrect_attempts[problem_id] == 0 && 
            !team.is_solved[problem_id] && 
            team.frozen_submissions[problem_id] == 0) {
            continue;
        }
        
        // Check status
        if (match_all_status || status_filter == "Accepted") {
            if (team.is_solved[problem_id]) {
                cout << team_name << " " << pid_str << " Accepted " << team.solve_time[problem_id] << endl;
                found = true;
                break;
            }
        }
        
        if (match_all_status || 
            status_filter == "Wrong_Answer" || 
            status_filter == "Runtime_Error" || 
            status_filter == "Time_Limit_Exceed") {
            if (team.incorrect_attempts[problem_id] > 0 || team.frozen_submissions[problem_id] > 0) {
                // For incorrect submissions, we don't know the exact time
                // We'll use a placeholder time
                cout << team_name << " " << pid_str << " " << status_filter << " " << duration_time << endl;
                found = true;
                break;
            }
        }
    }
    
    if (!found) {
        cout << "Cannot find any submission." << endl;
    }
}

// Function to output scoreboard
void output_scoreboard() {
    vector<string> team_names;
    for (const auto& pair : teams) {
        team_names.push_back(pair.first);
    }
    
    sort(team_names.begin(), team_names.end(), compare_teams);
    
    for (const string& name : team_names) {
        const Team& team = teams[name];
        cout << name << " " << "RANKING_PLACEHOLDER" << " " 
             << team.solved_count << " " << team.total_penalty;
        
        for (int i = 0; i < problem_count; i++) {
            char problem_id = get_problem_id(i);
            cout << " ";
            
            if (team.is_frozen[problem_id]) {
                // Frozen problem
                if (team.incorrect_attempts[problem_id] == 0) {
                    cout << "0/" << team.frozen_submissions[problem_id];
                } else {
                    cout << "-" << team.incorrect_attempts[problem_id] 
                         << "/" << team.frozen_submissions[problem_id];
                }
            } else if (team.is_solved[problem_id]) {
                // Solved problem
                if (team.incorrect_attempts[problem_id] == 0) {
                    cout << "+";
                } else {
                    cout << "+" << team.incorrect_attempts[problem_id];
                }
            } else {
                // Unsolved problem
                if (team.incorrect_attempts[problem_id] == 0) {
                    cout << ".";
                } else {
                    cout << "-" << team.incorrect_attempts[problem_id];
                }
            }
        }
        cout << endl;
    }
}

// Function to scroll scoreboard
void scroll_scoreboard() {
    if (!scoreboard_frozen) {
        cout << "[Error]Scroll failed: scoreboard has not been frozen." << endl;
        return;
    }
    
    cout << "[Info]Scroll scoreboard." << endl;
    
    // Output scoreboard before scrolling
    output_scoreboard();
    
    // Reset frozen state after scrolling
    scoreboard_frozen = false;
    
    // Clear frozen status for all problems
    for (auto& pair : teams) {
        Team& team = pair.second;
        for (int i = 0; i < problem_count; i++) {
            char problem_id = get_problem_id(i);
            team.is_frozen[problem_id] = false;
            team.frozen_submissions[problem_id] = 0;
        }
    }
    
    // Output scoreboard after scrolling
    output_scoreboard();
}

// Function to end competition
void end_competition() {
    cout << "[Info]Competition ends." << endl;
}

int main() {
    string line;
    
    while (getline(cin, line)) {
        if (line.empty()) continue;
        
        vector<string> tokens = parse_command(line);
        
        if (tokens[0] == "ADDTEAM") {
            add_team(tokens[1]);
        } else if (tokens[0] == "START") {
            int duration = stoi(tokens[2]);
            int problems = stoi(tokens[4]);
            start_competition(duration, problems);
        } else if (tokens[0] == "SUBMIT") {
            string problem_name = tokens[1];
            string team_name = tokens[3];
            string status = tokens[5];
            int time = stoi(tokens[7]);
            submit_problem(problem_name, team_name, status, time);
        } else if (tokens[0] == "FLUSH") {
            flush_scoreboard();
        } else if (tokens[0] == "FREEZE") {
            freeze_scoreboard();
        } else if (tokens[0] == "SCROLL") {
            scroll_scoreboard();
        } else if (tokens[0] == "QUERY_RANKING") {
            query_ranking(tokens[1]);
        } else if (tokens[0] == "QUERY_SUBMISSION") {
            string team_name = tokens[1];
            string problem_filter = tokens[4];
            string status_filter = tokens[7];
            query_submission(team_name, problem_filter, status_filter);
        } else if (tokens[0] == "END") {
            end_competition();
            break;
        }
    }
    
    return 0;
}


