
#include <iostream>
using namespace std;

struct Player
{
    int id;
    char name[30];
    int position;
    int available;
    int eligible;
    int score;
};

// Function to enter and store player information
void inputPlayers(Player players[], int &n)
{
    cout << "\n==============================================";
    cout << "\n       FOOTBALL PLAYER REGISTRATION";
    cout << "\n==============================================";

    cout << "\nEnter the total number of registered players: ";
    cin >> n;

    if(n < 11 || n > 100)
    {
        cout << "\nERROR: Invalid number of players entered!";
        cout << "\nThe system requires at least 11 players.";
        cout << "\nMaximum registration capacity is 100 players.";
        n = 0;
        return;
    }

    cout << "\nPlayer registration process started...";
    cout << "\nPlease enter the following details for each player.\n";

    for(int i = 0; i < n; i++)
    {
        cout << "\n----------------------------------------------";
        cout << "\n          PLAYER RECORD " << i + 1;
        cout << "\n----------------------------------------------";

        cout << "\nEnter unique Player ID: ";
        cin >> players[i].id;

        cout << "Enter Player Name: ";
        cin >> players[i].name;

        cout << "\nSelect Playing Position:";
        cout << "\n1. Goalkeeper";
        cout << "\n2. Defender";
        cout << "\n3. Midfielder";
        cout << "\n4. Forward";

        cout << "\nEnter the corresponding position number: ";
        cin >> players[i].position;

        while(players[i].position < 1 || players[i].position > 4)
        {
            cout << "\nInvalid position selected!";
            cout << "\nPlease enter a position between 1 and 4: ";
            cin >> players[i].position;
        }

        cout << "\nIs the player available for the upcoming match?";
        cout << "\nEnter 1 for Yes or 0 for No: ";
        cin >> players[i].available;

        while(players[i].available != 0 && players[i].available != 1)
        {
            cout << "\nInvalid availability status!";
            cout << "\nPlease enter 1 for Available or 0 for Unavailable: ";
            cin >> players[i].available;
        }

        cout << "\nIs the player eligible for team selection?";
        cout << "\nEnter 1 for Eligible or 0 for Not Eligible: ";
        cin >> players[i].eligible;

        while(players[i].eligible != 0 && players[i].eligible != 1)
        {
            cout << "\nInvalid eligibility status!";
            cout << "\nPlease enter 1 for Eligible or 0 for Not Eligible: ";
            cin >> players[i].eligible;
        }

        cout << "\nEnter the player's performance score: ";
        cin >> players[i].score;

        while(players[i].score < 0)
        {
            cout << "\nPerformance score cannot be negative.";
            cout << "\nPlease enter a valid score: ";
            cin >> players[i].score;
        }

        cout << "\nPlayer information successfully recorded.";
    }

    cout << "\n\n==============================================";
    cout << "\n       PLAYER REGISTRATION COMPLETED";
    cout << "\n==============================================";
    cout << "\nTotal registered players: " << n;
    cout << "\nAll player records have been stored successfully.";
    cout << "\nThe system is now ready for team selection.\n";
}


// Function to select the best possible football lineup
void selectFootballTeam(Player players[], int n)
{
    cout << "\n\n==============================================";
    cout << "\n       OPTIMAL FOOTBALL TEAM SELECTION";
    cout << "\n==============================================";

    cout << "\nThe system will now analyze all registered players.";
    cout << "\nOnly available and eligible players will be considered.";
    cout << "\nThe highest-performing players will be selected";
    cout << "\naccording to the required football formation.";

    cout << "\n\nRequired Team Formation:";
    cout << "\n1 Goalkeeper";
    cout << "\n4 Defenders";
    cout << "\n3 Midfielders";
    cout << "\n3 Forwards";
    cout << "\nTotal Required Players: 11";

    bool selected[100] = {false};

    int required[4] = {1, 4, 3, 3};

    char positionNames[4][15] =
    {
        "Goalkeeper",
        "Defender",
        "Midfielder",
        "Forward"
    };

    int lineup[11];
    int count = 0;
    int totalScore = 0;
    bool complete = true;
    int failedPosition = 0;

    cout << "\n\nStarting player evaluation process...\n";

    for(int pos = 1; pos <= 4; pos++)
    {
        cout << "\n----------------------------------------------";
        cout << "\nEvaluating Position: " << positionNames[pos - 1];
        cout << "\nRequired Players: " << required[pos - 1];
        cout << "\n----------------------------------------------";

        for(int k = 0; k < required[pos - 1]; k++)
        {
            int best = -1;

            for(int i = 0; i < n; i++)
            {
                if(players[i].position == pos &&
                   players[i].available == 1 &&
                   players[i].eligible == 1 &&
                   selected[i] == false)
                {
                    if(best == -1 ||
                       players[i].score > players[best].score)
                    {
                        best = i;
                    }
                }
            }

            if(best == -1)
            {
                complete = false;
                failedPosition = pos;
                break;
            }

            lineup[count] = best;

            selected[best] = true;

            totalScore = totalScore + players[best].score;

            count++;

            cout << "\nSelected Player: " << players[best].name;
            cout << " | Performance Score: " << players[best].score;
        }

        if(complete == false)
        {
            break;
        }

        cout << "\nPosition evaluation completed successfully.";
    }

    if(complete == false)
    {
        cout << "\n\n==============================================";
        cout << "\n       TEAM SELECTION UNSUCCESSFUL";
        cout << "\n==============================================";

        cout << "\nThe system could not generate a complete football lineup.";

        cout << "\nInsufficient available and eligible players for: ";
        cout << positionNames[failedPosition - 1];

        cout << "\nRequired players for this position: ";
        cout << required[failedPosition - 1];

        cout << "\nPlease update player availability or eligibility";
        cout << "\nand try the selection process again.";
    }
    else
    {
        cout << "\n\n==============================================";
        cout << "\n       FINAL FOOTBALL TEAM LINEUP";
        cout << "\n==============================================";

        cout << "\nThe optimal starting lineup has been generated successfully.";
        cout << "\nThe following players achieved the highest available";
        cout << "\nperformance scores within their respective positions.\n";

        for(int i = 0; i < count; i++)
        {
            int index = lineup[i];

            cout << "\n----------------------------------------------";
            cout << "\nPlayer Number: " << i + 1;
            cout << "\nPlayer ID: " << players[index].id;
            cout << "\nPlayer Name: " << players[index].name;

            cout << "\nPlaying Position: ";
            cout << positionNames[players[index].position - 1];

            cout << "\nPerformance Score: " << players[index].score;

            cout << "\nAvailability Status: Available";
            cout << "\nEligibility Status: Eligible";
        }

        cout << "\n\n==============================================";
        cout << "\n       TEAM SELECTION SUMMARY";
        cout << "\n==============================================";

        cout << "\nTotal Players Selected: " << count;
        cout << "\nGoalkeepers Selected: 1";
        cout << "\nDefenders Selected: 4";
        cout << "\nMidfielders Selected: 3";
        cout << "\nForwards Selected: 3";

        cout << "\nTotal Team Performance Score: " << totalScore;

        cout << "\n\nTeam formation requirements successfully satisfied.";
        cout << "\nAll selected players are available and eligible.";
        cout << "\nThe football starting lineup is ready for the match.";

        cout << "\n==============================================\n";
    }
}


