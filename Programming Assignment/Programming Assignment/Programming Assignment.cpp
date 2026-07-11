// Programming Assignment.cpp
// Week 08 update: Gary's strength training and fitness program organized with a C++ class.

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <limits>
using namespace std;

// Enum used to recommend a fitness level.
enum SkillLevel
{
    BEGINNER,
    INTERMEDIATE,
    ADVANCED
};

// This class organizes the workout data and the operations performed on that data.
class WorkoutTracker
{
private:
    // The struct is defined inside the class because it belongs to the workout tracker.
    struct WorkoutSession
    {
        int workoutLength;
        string bodyPart;
        string beverage;
        double weight;
    };

    // Private array of structs and a count of the sessions currently stored.
    static const int MAX_SESSIONS = 7;
    WorkoutSession sessions[MAX_SESSIONS];
    int sessionCount;

    // Helper member functions.
    void colorRed() const;
    void colorGreen() const;
    void colorYellow() const;
    void colorBlue() const;
    void colorMagenta() const;
    void colorCyan() const;
    void colorWhite() const;

    void nextPart(string& um) const;
    void introduction() const;

    int questionOne() const;
    string questionTwo() const;
    string questionThree() const;
    double questionFour() const;

    void fillWorkoutSession(WorkoutSession& session) const;
    void printWorkoutSession(const WorkoutSession& session) const;
    void weightCalculation(double weight) const;
    int getValidatedMenuChoice(int minimum, int maximum) const;

public:
    // Constructor initializes the object to a safe starting state.
    WorkoutTracker();

    // Public member functions.
    void displayBanner() const;
    void addSession();
    void showReport() const;
    void saveReportToFile(const string& filename) const;
    void displayMenu();
    double computeAverageWorkoutLength() const;
    void run();
};

// Constructor
WorkoutTracker::WorkoutTracker()
{
    sessionCount = 0;
}

// Main is kept small because the class controls the program.
int main()
{
    WorkoutTracker tracker;
    tracker.run();

    return 0;
}

// Runs Gary's original program flow.
void WorkoutTracker::run()
{
    string um;

    cout << setfill(' ');
    displayBanner();

    cout << "\n\n**********************************************************\n\n";

    colorMagenta();
    cout << "Hello!\n\n"
        << "In order to continue, type any character except a space, "
        << "and then press Enter.\n\n";

    colorCyan();
    cin >> um;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    introduction();
    nextPart(um);

    // Collect and store one workout session in the private array.
    addSession();

    nextPart(um);

    // Display calculations based on the most recent session.
    weightCalculation(sessions[sessionCount - 1].weight);

    nextPart(um);

    // Display and save the report.
    showReport();
    saveReportToFile("report.txt");

    colorMagenta();
    cout << "\nThese are all great traits to have for working out!\n";

    colorRed();
    cout << "\nPlease keep in mind not to get discouraged by other people's progress."
        << "\nEverybody's body is different, and some people may have more time or experience."
        << "\nNever sell yourself short because someone else is where you want to be right now."
        << "\nWith enough time, patience, hard work, and dedication, that could be you too.\n";

    displayMenu();

    colorGreen();
    cout << "\nGoodbye, I wish you luck on your journey!\n\n";

    colorWhite();
}

// Friendly introduction banner.
void WorkoutTracker::displayBanner() const
{
    colorGreen();

    // Gary's original hashtag-style banner.
    cout << setw(2) << "#" << setw(3) << "#"
        << setw(6) << "####"
        << setw(3) << "#"
        << setw(6) << "#"
        << setw(8) << "##"
        << setw(4) << "#" << setw(3) << "#" << endl;

    cout << setw(2) << "#" << setw(3) << "#"
        << setw(3) << "#"
        << setw(6) << "#"
        << setw(6) << "#"
        << setw(6) << "#" << setw(3) << "#"
        << setw(3) << "#" << setw(3) << "#" << endl;

    cout << setw(5) << "####"
        << setw(6) << "####"
        << setw(3) << "#"
        << setw(6) << "#"
        << setw(6) << "#" << setw(3) << "#"
        << setw(3) << "#" << setw(3) << "#" << endl;

    cout << setw(2) << "#" << setw(3) << "#"
        << setw(3) << "#"
        << setw(6) << "#"
        << setw(6) << "#"
        << setw(6) << "#" << setw(3) << "#" << endl;

    cout << setw(2) << "#" << setw(3) << "#"
        << setw(6) << "####"
        << setw(6) << "####"
        << setw(6) << "####"
        << setw(5) << "##"
        << setw(4) << "#" << setw(3) << "#" << endl;

    cout << "\n        Strength Training & Fitness Tracker\n";
}

// Adds a session to the private array.
void WorkoutTracker::addSession()
{
    if (sessionCount >= MAX_SESSIONS)
    {
        colorRed();
        cout << "\nThe tracker is full. No more workout sessions can be added.\n";
        return;
    }

    fillWorkoutSession(sessions[sessionCount]);
    printWorkoutSession(sessions[sessionCount]);
    sessionCount++;
}

// Fills one struct with validated user input.
void WorkoutTracker::fillWorkoutSession(WorkoutSession& session) const
{
    string um;

    session.workoutLength = questionOne();
    nextPart(um);

    session.bodyPart = questionTwo();
    nextPart(um);

    session.beverage = questionThree();
    nextPart(um);

    session.weight = questionFour();
}

// Prints one struct.
void WorkoutTracker::printWorkoutSession(const WorkoutSession& session) const
{
    colorYellow();
    cout << "\n\nWorkout Session Summary\n\n";

    colorGreen();
    cout << left << setw(22) << "Workout Hours:" << session.workoutLength << endl;
    cout << left << setw(22) << "Body Part:" << session.bodyPart << endl;
    cout << left << setw(22) << "Beverage:" << session.beverage << endl;
    cout << left << setw(22) << "Current Weight:" << fixed
        << setprecision(1) << session.weight << " pounds" << endl;
}

// Displays all stored sessions and computed values.
void WorkoutTracker::showReport() const
{
    string workoutDays[5] =
    {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
    };

    colorYellow();
    cout << "\nAnyways, here is what I gathered from our discussion:\n";

    colorGreen();
    cout << "\nSuggested Workout Schedule:\n";

    for (int i = 0; i < 5; i++)
    {
        cout << "- " << workoutDays[i] << endl;
    }

    if (sessionCount == 0)
    {
        colorRed();
        cout << "\nThere are no workout sessions to display.\n";
        return;
    }

    colorGreen();
    cout << "\n"
        << left << setw(10) << "Session"
        << setw(16) << "Hours"
        << setw(20) << "Focal Point"
        << setw(20) << "Beverage"
        << setw(12) << "Weight" << endl;

    cout << string(78, '-') << endl;

    for (int i = 0; i < sessionCount; i++)
    {
        cout << left << setw(10) << (i + 1)
            << setw(16) << sessions[i].workoutLength
            << setw(20) << sessions[i].bodyPart
            << setw(20) << sessions[i].beverage
            << fixed << setprecision(1)
            << setw(12) << sessions[i].weight << endl;
    }

    cout << "\nAverage weekly workout length: "
        << fixed << setprecision(1)
        << computeAverageWorkoutLength() << " hours\n";
}

// Saves all stored workout data to a file.
void WorkoutTracker::saveReportToFile(const string& filename) const
{
    ofstream outData;
    outData.open(filename);

    if (!outData)
    {
        colorRed();
        cout << "\nError: The report file could not be opened.\n";
        return;
    }

    string workoutDays[5] =
    {
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday"
    };

    outData << "STRENGTH TRAINING & FITNESS REPORT\n";
    outData << "==================================\n\n";

    outData << "Suggested Workout Schedule:\n";
    for (int i = 0; i < 5; i++)
    {
        outData << "- " << workoutDays[i] << endl;
    }

    outData << "\n"
        << left << setw(10) << "Session"
        << setw(16) << "Hours"
        << setw(20) << "Focal Point"
        << setw(20) << "Beverage"
        << setw(12) << "Weight" << endl;

    outData << string(78, '-') << endl;

    for (int i = 0; i < sessionCount; i++)
    {
        outData << left << setw(10) << (i + 1)
            << setw(16) << sessions[i].workoutLength
            << setw(20) << sessions[i].bodyPart
            << setw(20) << sessions[i].beverage
            << fixed << setprecision(1)
            << setw(12) << sessions[i].weight << endl;
    }

    outData << "\nAverage weekly workout length: "
        << fixed << setprecision(1)
        << computeAverageWorkoutLength() << " hours\n";

    outData.close();

    colorCyan();
    cout << "\nThe workout report was saved to " << filename << ".\n";

    colorWhite();
    cout << "\n**********************************************************\n";
}

// Processes the array of structs and calculates an average.
double WorkoutTracker::computeAverageWorkoutLength() const
{
    if (sessionCount == 0)
    {
        return 0.0;
    }

    int totalWorkoutLength = 0;

    for (int i = 0; i < sessionCount; i++)
    {
        totalWorkoutLength += sessions[i].workoutLength;
    }

    return static_cast<double>(totalWorkoutLength) / sessionCount;
}

// Displays the original tips menu and validates the choice.
void WorkoutTracker::displayMenu()
{
    colorYellow();
    cout << "\nBefore you go, choose one of the three workout tips:\n";

    colorBlue();
    cout << "\n1. Guide on eating healthier.";
    cout << "\n2. Establishing a schedule.";
    cout << "\n3. Just a random tip.\n\n";

    int option = getValidatedMenuChoice(1, 3);

    colorMagenta();

    switch (option)
    {
    case 1:
        cout << "\nOption one selected."
            << "\nDo not feel bad about eating three meals because working out can burn"
            << "\na lot of energy. Try to choose balanced meals and limit unnecessary"
            << "\nlate-night snacking when possible.\n";
        break;

    case 2:
        cout << "\nOption two selected."
            << "\nDo not train like a madman every day. Rest is just as important."
            << "\nWhen you train, train. When you rest, rest.\n";
        break;

    case 3:
        cout << "\nOption three selected."
            << "\nGary recommends using simple forearm tools such as grip strengtheners"
            << "\nor stress balls because they are easy to use on the go.\n";
        break;
    }

    colorWhite();
    cout << "\n**********************************************************\n";
}

// Validates an integer menu choice.
int WorkoutTracker::getValidatedMenuChoice(int minimum, int maximum) const
{
    int option;

    while (true)
    {
        colorWhite();
        cout << "Type in a number from " << minimum << " to " << maximum << ": ";

        colorCyan();
        cin >> option;

        if (cin.fail() || option < minimum || option > maximum)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            colorRed();
            cout << "\nInvalid response. Please enter a number from "
                << minimum << " to " << maximum << ".\n\n";
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return option;
        }
    }
}

// The one and only reference parameter used for the continue feature.
void WorkoutTracker::nextPart(string& um) const
{
    colorWhite();
    cout << "\n\n**********************************************************\n\n";

    colorMagenta();
    cout << "Type any character except a space, and then press Enter to continue.\n\n";

    colorCyan();
    cin >> um;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "\n\n";
}

// Asks for the user's name while keeping Gary's original introduction idea.
void WorkoutTracker::introduction() const
{
    string fullName;

    colorGreen();
    cout << "Welcome! Before we begin, please enter your first and last name:\n\n";

    colorCyan();
    getline(cin, fullName);

    while (fullName.empty())
    {
        colorRed();
        cout << "\nThe name cannot be blank. Please enter your name:\n\n";

        colorCyan();
        getline(cin, fullName);
    }

    colorGreen();
    cout << "\nHello " << fullName
        << ", my name is Gary and my hobby is strength training"
        << " and fitness development!\n"
        << "I would like to ask you four simple questions related to my hobby.\n";
}

// Collects and validates an integer.
int WorkoutTracker::questionOne() const
{
    int answer;

    colorYellow();
    cout << "\nQuestion 1/4:\n\n";

    colorBlue();
    cout << "Around how many hours do you typically work out per week?\n\n";

    while (true)
    {
        colorWhite();
        cout << "Type a positive whole number and press Enter: ";

        colorCyan();
        cin >> answer;

        if (cin.fail() || answer <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            colorRed();
            cout << "\nThat is not a valid workout length. Please try again.\n\n";
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    colorGreen();

    if (answer < 3)
    {
        cout << "\nA workout period of " << answer
            << " hour(s) is a nice place to start!\n";
    }
    else
    {
        cout << "\nWorking out for " << answer
            << " hours per week shows good dedication!\n";
    }

    return answer;
}

// Collects and validates a string that can contain spaces.
string WorkoutTracker::questionTwo() const
{
    string answer;

    colorYellow();
    cout << "\nQuestion 2/4:\n\n";

    colorBlue();
    cout << "What part of your body would you most like to improve?\n\n";

    colorWhite();
    cout << "Type your response and press Enter: ";

    colorCyan();
    getline(cin, answer);

    while (answer.empty())
    {
        colorRed();
        cout << "\nThe response cannot be blank. Please enter a body part: ";

        colorCyan();
        getline(cin, answer);
    }

    colorGreen();
    cout << "\nThe " << answer
        << " is a great place to focus your training!\n";

    return answer;
}

// Collects and validates another string that can contain spaces.
string WorkoutTracker::questionThree() const
{
    string answer;

    colorYellow();
    cout << "\nQuestion 3/4:\n\n";

    colorBlue();
    cout << "What drink do you like to consume while working out?\n\n";

    colorWhite();
    cout << "Type your response and press Enter: ";

    colorCyan();
    getline(cin, answer);

    while (answer.empty())
    {
        colorRed();
        cout << "\nThe response cannot be blank. Please enter a beverage: ";

        colorCyan();
        getline(cin, answer);
    }

    colorGreen();
    cout << "\n" << answer
        << " is your selected workout beverage. Gary usually sticks to water!\n";

    return answer;
}

// Collects and validates a double.
double WorkoutTracker::questionFour() const
{
    double answer;

    colorYellow();
    cout << "\nQuestion 4/4:\n\n";

    colorBlue();
    cout << "How much do you currently weigh in pounds?\n\n";

    while (true)
    {
        colorWhite();
        cout << "Enter a positive number and press Enter: ";

        colorCyan();
        cin >> answer;

        if (cin.fail() || answer <= 0)
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            colorRed();
            cout << "\nThat is not a valid weight. Please try again.\n\n";
        }
        else
        {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    colorGreen();

    if (answer <= 130)
    {
        cout << "\nYou may want to focus on strength, nutrition, and healthy progress.\n";
    }
    else if (answer <= 210)
    {
        cout << "\nThat can be a good starting point for your fitness goals.\n";
    }
    else if (answer <= 290)
    {
        cout << "\nStay consistent and focus on gradual, healthy progress.\n";
    }
    else
    {
        cout << "\nThere may be some work to do, but every goal begins with a starting point.\n";
    }

    return answer;
}

// Performs calculations and uses the enum with a switch statement.
void WorkoutTracker::weightCalculation(double weight) const
{
    const double MINIMUM_EXPECTED_LOSS = 8.0;
    const double MAXIMUM_EXPECTED_LOSS = 4.0;

    double minimumWeight = weight - MINIMUM_EXPECTED_LOSS;
    double maximumWeight = weight - MAXIMUM_EXPECTED_LOSS;

    colorRed();
    cout << fixed << setprecision(1);
    cout << "\nAnalysis: If your current weight is " << weight
        << " pounds, a sample monthly goal range would be "
        << minimumWeight << " to " << maximumWeight << " pounds.\n";

    SkillLevel level;

    if (weight < 150)
    {
        level = BEGINNER;
    }
    else if (weight < 220)
    {
        level = INTERMEDIATE;
    }
    else
    {
        level = ADVANCED;
    }

    switch (level)
    {
    case BEGINNER:
        cout << "Recommended starting level: Beginner\n";
        break;

    case INTERMEDIATE:
        cout << "Recommended starting level: Intermediate\n";
        break;

    case ADVANCED:
        cout << "Recommended starting level: Advanced\n";
        break;
    }
}

// Console color member functions.
void WorkoutTracker::colorRed() const
{
    cout << "\033[91m";
}

void WorkoutTracker::colorGreen() const
{
    cout << "\033[92m";
}

void WorkoutTracker::colorYellow() const
{
    cout << "\033[93m";
}

void WorkoutTracker::colorBlue() const
{
    cout << "\033[94m";
}

void WorkoutTracker::colorMagenta() const
{
    cout << "\033[95m";
}

void WorkoutTracker::colorCyan() const
{
    cout << "\033[96m";
}

void WorkoutTracker::colorWhite() const
{
    cout << "\033[37m";
}