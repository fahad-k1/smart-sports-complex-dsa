
#include <iostream>
using namespace std;

struct Team
{
    int id;
    char name[30];

    int played;
    int wins;
    int draws;
    int losses;

    int goalsScored;
    int goalsConceded;
    int goalDifference;
    int points;
};

struct Match
{
    int matchID;
    int team1;
    int team2;
    int score1;
    int score2;
};


// Function to register participating teams
void registerTeams(Team teams[], int &n)
{
    cout << "\n==============================================";
    cout << "\n       FOOTBALL TOURNAMENT REGISTRATION";
    cout << "\n==============================================";

    cout << "\nEnter the total number of participating teams: ";
    cin >> n;

    if(n < 1 || n > 50)
    {
        cout << "\nERROR: Invalid number of teams entered!";
        cout << "\nThe tournament supports a maximum of 50 teams.";
        n = 0;
        return;
    }

    cout << "\nStarting team registration process...";
    cout << "\nPlease enter the details of each participating team.\n";

    for(int i = 0; i < n; i++)
    {
        cout << "\n----------------------------------------------";
        cout << "\n             TEAM RECORD " << i + 1;
        cout << "\n----------------------------------------------";

        cout << "\nEnter Unique Team ID: ";
        cin >> teams[i].id;

        bool duplicate = true;

        while(duplicate == true)
        {
            duplicate = false;

            for(int j = 0; j < i; j++)
            {
                if(teams[i].id == teams[j].id)
                {
                    cout << "\nThis Team ID is already registered!";
                    cout << "\nPlease enter a different Team ID: ";
                    cin >> teams[i].id;

                    duplicate = true;
                    break;
                }
            }
        }

        cout << "Enter Team Name: ";
        cin >> teams[i].name;

        teams[i].played = 0;
        teams[i].wins = 0;
        teams[i].draws = 0;
        teams[i].losses = 0;

        teams[i].goalsScored = 0;
        teams[i].goalsConceded = 0;
        teams[i].goalDifference = 0;
        teams[i].points = 0;

        cout << "\nTeam information successfully recorded.";
    }

    cout << "\n\n==============================================";
    cout << "\n       TEAM REGISTRATION COMPLETED";
    cout << "\n==============================================";

    cout << "\nTotal Registered Teams: " << n;
    cout << "\nAll team records have been stored successfully.";
    cout << "\nThe tournament system is ready for match management.\n";
}


// Function to calculate team statistics
void calculateStats(Team teams[], int n, Match matches[], int m)
{
    for(int i = 0; i < n; i++)
    {
        teams[i].played = 0;
        teams[i].wins = 0;
        teams[i].draws = 0;
        teams[i].losses = 0;

        teams[i].goalsScored = 0;
        teams[i].goalsConceded = 0;
        teams[i].goalDifference = 0;
        teams[i].points = 0;
    }

    for(int i = 0; i < m; i++)
    {
        int a = matches[i].team1;
        int b = matches[i].team2;

        teams[a].played++;
        teams[b].played++;

        teams[a].goalsScored += matches[i].score1;
        teams[a].goalsConceded += matches[i].score2;

        teams[b].goalsScored += matches[i].score2;
        teams[b].goalsConceded += matches[i].score1;

        if(matches[i].score1 > matches[i].score2)
        {
            teams[a].wins++;
            teams[a].points += 3;

            teams[b].losses++;
        }
        else if(matches[i].score1 < matches[i].score2)
        {
            teams[b].wins++;
            teams[b].points += 3;

            teams[a].losses++;
        }
        else
        {
            teams[a].draws++;
            teams[b].draws++;

            teams[a].points++;
            teams[b].points++;
        }
    }

    for(int i = 0; i < n; i++)
    {
        teams[i].goalDifference =
        teams[i].goalsScored - teams[i].goalsConceded;
    }
}


// Function to add a new match result
void addMatch(Team teams[], int n, Match matches[], int &m)
{
    cout << "\n==============================================";
    cout << "\n          NEW MATCH RESULT ENTRY";
    cout << "\n==============================================";

    if(m >= 200)
    {
        cout << "\nERROR: Match record storage is full!";
        cout << "\nThe system can store a maximum of 200 matches.";
        return;
    }

    cout << "\nEnter Unique Match ID: ";
    cin >> matches[m].matchID;

    for(int i = 0; i < m; i++)
    {
        if(matches[i].matchID == matches[m].matchID)
        {
            cout << "\nERROR: This Match ID already exists!";
            cout << "\nPlease use a different Match ID.";
            return;
        }
    }

    int id1, id2;
    int index1 = -1, index2 = -1;

    cout << "\nEnter First Participating Team ID: ";
    cin >> id1;

    cout << "Enter Second Participating Team ID: ";
    cin >> id2;

    for(int i = 0; i < n; i++)
    {
        if(teams[i].id == id1)
            index1 = i;

        if(teams[i].id == id2)
            index2 = i;
    }

    if(index1 == -1 || index2 == -1 || index1 == index2)
    {
        cout << "\nERROR: Invalid team selection!";
        cout << "\nPlease enter two different registered Team IDs.";
        return;
    }

    cout << "\nEnter goals scored by " << teams[index1].name << ": ";
    cin >> matches[m].score1;

    cout << "Enter goals scored by " << teams[index2].name << ": ";
    cin >> matches[m].score2;

    if(matches[m].score1 < 0 || matches[m].score2 < 0)
    {
        cout << "\nERROR: Match scores cannot be negative!";
        cout << "\nThe match result has not been recorded.";
        return;
    }

    matches[m].team1 = index1;
    matches[m].team2 = index2;

    m++;

    calculateStats(teams, n, matches, m);

    cout << "\n==============================================";
    cout << "\n          MATCH RESULT RECORDED";
    cout << "\n==============================================";

    cout << "\nMatch ID: " << matches[m - 1].matchID;

    cout << "\n" << teams[index1].name << " "
         << matches[m - 1].score1 << " - "
         << matches[m - 1].score2 << " "
         << teams[index2].name;

    cout << "\nTeam statistics have been updated successfully.";
    cout << "\nTournament points and goal differences recalculated.";
    cout << "\n==============================================\n";
}


// Function to correct an existing match result
void correctMatch(Team teams[], int n, Match matches[], int m)
{
    cout << "\n==============================================";
    cout << "\n          MATCH RESULT CORRECTION";
    cout << "\n==============================================";

    int id;
    int found = -1;

    cout << "\nEnter the Match ID whose result needs correction: ";
    cin >> id;

    for(int i = 0; i < m; i++)
    {
        if(matches[i].matchID == id)
        {
            found = i;
            break;
        }
    }

    if(found == -1)
    {
        cout << "\nERROR: No match found with the entered ID.";
        cout << "\nPlease verify the Match ID and try again.";
        return;
    }

    int s1, s2;

    cout << "\nMatch Found Successfully!";

    cout << "\nEnter corrected goals for ";
    cout << teams[matches[found].team1].name << ": ";
    cin >> s1;

    cout << "Enter corrected goals for ";
    cout << teams[matches[found].team2].name << ": ";
    cin >> s2;

    if(s1 < 0 || s2 < 0)
    {
        cout << "\nERROR: Match scores cannot be negative.";
        cout << "\nThe previous match result remains unchanged.";
        return;
    }

    matches[found].score1 = s1;
    matches[found].score2 = s2;

    calculateStats(teams, n, matches, m);

    cout << "\n==============================================";
    cout << "\n        MATCH RESULT UPDATED SUCCESSFULLY";
    cout << "\n==============================================";

    cout << "\nThe corrected match result has been saved.";
    cout << "\nAll team statistics have been recalculated.";
    cout << "\nTournament points and rankings will reflect";
    cout << "\nthe updated match result.\n";
}


// Function to compare two teams using ranking criteria
int compareTeams(Team a, Team b)
{
    if(a.points > b.points)
        return 1;

    if(a.points < b.points)
        return -1;

    if(a.goalDifference > b.goalDifference)
        return 1;

    if(a.goalDifference < b.goalDifference)
        return -1;

    if(a.goalsScored > b.goalsScored)
        return 1;

    if(a.goalsScored < b.goalsScored)
        return -1;

    return 0;
}


// Function to merge two sorted sections
void merge(Team arr[], int low, int mid, int high)
{
    Team temp[50];

    int i = low;
    int j = mid + 1;
    int k = low;

    while(i <= mid && j <= high)
    {
        if(compareTeams(arr[i], arr[j]) >= 0)
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;
        }

        k++;
    }

    while(i <= mid)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while(j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for(int i = low; i <= high; i++)
    {
        arr[i] = temp[i];
    }
}


// Recursive Merge Sort function
void mergeSort(Team arr[], int low, int high)
{
    if(low < high)
    {
        int mid = (low + high) / 2;

        mergeSort(arr, low, mid);

        mergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}


// Function to display the complete tournament leaderboard
void displayLeaderboard(Team teams[], int n)
{
    cout << "\n==============================================";
    cout << "\n          TOURNAMENT LEADERBOARD";
    cout << "\n==============================================";

    if(n == 0)
    {
        cout << "\nNo registered teams are available.";
        cout << "\nPlease register teams before viewing rankings.";
        return;
    }

    Team sorted[50];

    for(int i = 0; i < n; i++)
    {
        sorted[i] = teams[i];
    }

    mergeSort(sorted, 0, n - 1);

    cout << "\nTeams are ranked according to the following criteria:";
    cout << "\n1. Higher total points.";
    cout << "\n2. Higher goal difference.";
    cout << "\n3. Higher goals scored.";

    cout << "\n\n---------------------------------------------------------------";
    cout << "\nRank\tTeam\tPlayed\tWins\tDraws\tLoss\tGF\tGA\tGD\tPts";
    cout << "\n---------------------------------------------------------------";

    for(int i = 0; i < n; i++)
    {
        cout << "\n" << i + 1 << "\t";
        cout << sorted[i].name << "\t";
        cout << sorted[i].played << "\t";
        cout << sorted[i].wins << "\t";
        cout << sorted[i].draws << "\t";
        cout << sorted[i].losses << "\t";
        cout << sorted[i].goalsScored << "\t";
        cout << sorted[i].goalsConceded << "\t";
        cout << sorted[i].goalDifference << "\t";
        cout << sorted[i].points;
    }

    cout << "\n---------------------------------------------------------------";

    cout << "\n\nLeaderboard generated successfully!";
    cout << "\nThe teams are displayed in descending order of ranking.";
    cout << "\nThe original team records remain unchanged.";

    cout << "\n==============================================\n";
}
