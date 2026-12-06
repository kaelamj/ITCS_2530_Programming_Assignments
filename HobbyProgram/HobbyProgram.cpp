// HobbyProgram.cpp 
//Week 5 Assignment 

#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
#include <cstdlib>
#include <climits>
#include <cmath> // provides isfinite for checking reading-time values. -DD

using namespace std;

// set the largest number of reading sessions the array can hold. -DD
const int MAX_SESSIONS = 1000;
const int MAX_BOOKS = 20;

struct ReadingSession
{
	int startPage;
	int endPage;
	double minutesRead;
};

struct BookRecord
{
	string title;
	int totalPages;
	ReadingSession sessions[MAX_SESSIONS];
	int sessionsLogged;
};

// enum to classify the book length based on total pages. -DD
enum BookLength
{
	Short,
	Medium,
	Long
};

//------Function Prototypes------

void bannerMessage();
void changeConsoleColor();
void displayMenu();

void saveReport(const BookRecord& book);
void displaySummary(const BookRecord& book);

int getValidInt(string prompt, int minValue, int maxValue);
string getValidString(string prompt);
double getValidDouble(string prompt);

double calculatePercentage(int currentPage, int totalPages);
double calculateAvgTimePerPage(double totalMinutes, int pagesRead);
double calculateTimeRemaining(int remainingPages, double minutesPerPage);

//added functions to classify the book length and return a string label for display. -DD
BookLength classifyBookLength(int totalPages);
string getBookLengthLabel(BookLength bookLength);

void logReadingSessions(BookRecord& book);

class ReadingTracker
{
public:
	ReadingTracker();
	void run();
	void addBook();
	void logActiveBook();
	void showActiveSummary() const;
	void saveActiveReport() const;

private:
	BookRecord books[MAX_BOOKS];
	int bookCount;
	int activeBookIndex;

	void selectBook();
};

int main()
{
	ReadingTracker tracker;
	tracker.run();
	return 0;
}

ReadingTracker::ReadingTracker() : bookCount(0), activeBookIndex(-1)
{
	for (int i = 0; i < MAX_BOOKS; i++)
	{
		books[i] = {};
	}
}

void ReadingTracker::run()
{

	changeConsoleColor();
	bannerMessage();

	int choice = 0;
	do
	{
		// -----------------------------------------------
		//  Display Menu: Switch to handle user choices
		// Do while loop to allow for multiple selections
		// -----------------------------------------------
		displayMenu();
		cin >> choice;

		switch (choice)
		{
		case 1:
		{
			addBook();
			break;
		}
		case 2:
		{
			// ---------------------------------------------
			// Selection statement in cases 2-4 ensure a
			// book has been added before anything else
			//         can be viewed or amended.
			// ---------------------------------------------

			logActiveBook();
			break;
		}
		case 3:
		{
			showActiveSummary();
			break;
		}
		case 4:
		{
			saveActiveReport();
			break;
		}
		case 6:
		{
			selectBook();
			break;
		}
		case 5:
		{
			cout << "Exiting program." << endl;
			return;
		}
		default:
		{
			cout << "Invalid selection. Enter a number 1-6." << endl;
			break;
		}
		}
	} while (choice != 5);
}

void ReadingTracker::addBook()
{
	if (bookCount >= MAX_BOOKS)
	{
		cout << "The maximum number of books has been reached." << endl;
		return;
	}

	cout << "Let's start by gathering some information about your current book." << endl;
	books[bookCount].title = getValidString("Enter the title of the book: ");
	books[bookCount].totalPages = getValidInt("Enter the total page length of the book: ", 1, INT_MAX);
	books[bookCount].sessionsLogged = 0;
	activeBookIndex = bookCount;
	bookCount++;
}

void ReadingTracker::logActiveBook()
{
	if (activeBookIndex < 0)
	{
		cout << "Please add a book before logging a reading session." << endl;
		return;
	}

	cout << "Let's begin logging your reading session!" << endl;
	logReadingSessions(books[activeBookIndex]);
}

void ReadingTracker::showActiveSummary() const
{
	if (activeBookIndex < 0)
	{
		cout << "You must add a book before viewing the summary." << endl;
		return;
	}

	displaySummary(books[activeBookIndex]);
}

void ReadingTracker::saveActiveReport() const
{
	if (activeBookIndex < 0)
	{
		cout << "You must add a book before saving a report." << endl;
		return;
	}

	saveReport(books[activeBookIndex]);
}

void ReadingTracker::selectBook()
{
	if (bookCount == 0)
	{
		cout << "Please add a book before selecting one." << endl;
		return;
	}

	cout << "Books:" << endl;
	for (int i = 0; i < bookCount; i++)
	{
		cout << i + 1 << ". " << books[i].title << endl;
	}
	activeBookIndex = getValidInt("Select a book by number: ", 1, bookCount) - 1;
}

//---------------------------------------------
//   Function to change the console color
// The system function is used to execute 
//            windows commands. 
//  Hexadecimal: backgroundColor-textColor
//---------------------------------------------

void changeConsoleColor()
{
	system("color 0B");
}

//--------------------------------------------
//        Display Welcome Banner
//--------------------------------------------

void bannerMessage()
{
	cout << "Welcome! Let's begin tracking your current book." << endl;
	cout << "This program will track your progress, find your reading speed, and estimate the time it'll take to finish your current book." << endl;
}
//---------------------------------------------
//        Function to Display Menu
//---------------------------------------------

void displayMenu()
{
	cout << "Select a menu option below by entering the corresponding number: " << endl;
	cout << "1. Add a book" << endl;
	cout << "2. Log a reading session" << endl;
	cout << "3. View reading summary" << endl;
	cout << "4. Save a copy of your summary to report.txt" << endl;
	cout << "5. Exit" << endl;
	cout << "6. Select a book" << endl;
}

//---------------------------------------------
//      Summary Report Display Function
//---------------------------------------------


void displaySummary(const BookRecord& book)
{
	const int totalWidth = 48;
	const int leftColumn = 32;
	const int rightColumn = 16;
	int endPage = 0;
	int totalPagesRead = 0;
	double totalMinutesRead = 0.0;
	for (int i = 0; i < book.sessionsLogged; i++)
	{
		endPage = book.sessions[i].endPage;
		totalPagesRead += book.sessions[i].endPage - book.sessions[i].startPage;
		totalMinutesRead += book.sessions[i].minutesRead;
	}
	int pagesRemaining = book.totalPages - endPage;
	double percentageComplete = calculatePercentage(endPage, book.totalPages);
	double avgTimePerPage = calculateAvgTimePerPage(totalMinutesRead, totalPagesRead);
	double timeRemaining = calculateTimeRemaining(pagesRemaining, avgTimePerPage);

	cout << setfill('=') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');
	cout << "Reading Progress Tracker" << endl;
	cout << setfill('=') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');

	cout << left << setw(leftColumn) << "Book Information" << endl;
	cout << setfill('-') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');

	cout << left << setw(leftColumn) << "Book Title: "
		<< right << setw(rightColumn) << book.title << endl;
	cout << left << setw(leftColumn) << "Total Page Length: "
		<< right << setw(rightColumn) << book.totalPages << endl;
	cout << left << setw(leftColumn) << "Book Length Category: "
		<< right << setw(rightColumn) << getBookLengthLabel(classifyBookLength(book.totalPages)) << endl;
	cout << left << setw(leftColumn) << "Current Page: "
		<< right << setw(rightColumn) << endPage << endl;
	cout << left << setw(leftColumn) << "Pages Remaining: "
		<< right << setw(rightColumn) << pagesRemaining << endl;
	cout << left << setw(leftColumn) << "Reading Sessions Logged: "
		<< right << setw(rightColumn) << book.sessionsLogged << endl;

	cout << setfill('-') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');
	// changed to show number of reading sessions logged. -DD
	cout << "Reading Sessions" << endl;
	cout << left << setw(10) << "Session"
		<< setw(12) << "Start Page"
		<< setw(10) << "End Page"
		<< right << setw(16) << "Minutes" << endl;
	for (int i = 0; i < book.sessionsLogged; i++)
	{
		cout << left << setw(10) << i + 1
			<< setw(12) << book.sessions[i].startPage
			<< setw(10) << book.sessions[i].endPage
			<< right << setw(16) << book.sessions[i].minutesRead << endl;
	}
	cout << setfill('-') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');

	cout << "Reading Progress" << endl;

	//---------------------------------------------
	//                For Loop:
	// This for loop creates a progress bar, where
	// each bar equals 5%. Truncates the percentage, 
	// loop iterates and prints '#' for each 'block'
	//  complete.
	//---------------------------------------------

	int progressBlocks = static_cast<int>(percentageComplete / 5);
	cout << "[";

	for (int i = 1; i <= 20; i++)
	{
		if (i <= progressBlocks)
		{
			cout << "#";
		}
		else
		{
			cout << "-";
		}
	}

	cout << "]";
	cout << right << setw(totalWidth - 23)
		<< fixed << setprecision(2)
		<< percentageComplete << "%" << endl;
	cout << endl;

	cout << "Reading Time Estimate" << endl;
	cout << left << setw(leftColumn) << "Average Time Per Page: "
		<< right << setw(rightColumn) << avgTimePerPage << " min" << endl;
	cout << left << setw(leftColumn) << "Estimated Time Remaining: "
		<< right << setw(rightColumn) << timeRemaining << " hours" << endl;
	cout << "\n";
	cout << setfill('=') << setw(totalWidth) << "" << endl;
	cout << setfill(' ');
}

//---------------------------------------------
//        Function to Save Report
//---------------------------------------------

void saveReport(const BookRecord& book)
{
	const int totalWidth = 48;
	const int leftColumn = 32;
	const int rightColumn = 16;
	int endPage = 0;
	int totalPagesRead = 0;
	double totalMinutesRead = 0.0;
	for (int i = 0; i < book.sessionsLogged; i++)
	{
		endPage = book.sessions[i].endPage;
		totalPagesRead += book.sessions[i].endPage - book.sessions[i].startPage;
		totalMinutesRead += book.sessions[i].minutesRead;
	}
	int pagesRemaining = book.totalPages - endPage;
	double percentageComplete = calculatePercentage(endPage, book.totalPages);
	double avgTimePerPage = calculateAvgTimePerPage(totalMinutesRead, totalPagesRead);
	double timeRemaining = calculateTimeRemaining(pagesRemaining, avgTimePerPage);

	ofstream reportFile("report.txt");
	if (!reportFile)
	{
		cout << "Error: Unable to create report.txt!" << endl;
		return;
	}
	reportFile << setfill('=') << setw(48) << "" << endl;
	reportFile << setfill(' ');
	reportFile << "Reading Progress Tracker" << endl;
	reportFile << setfill('=') << setw(48) << "" << endl;
	reportFile << setfill(' ');
	reportFile << left << setw(32) << "Book Information" << endl;
	reportFile << setfill('-') << setw(48) << "" << endl;
	reportFile << setfill(' ');
	reportFile << left << setw(32) << "Book Title: "
		<< right << setw(16) << book.title << endl;
	reportFile << left << setw(32) << "Total Page Length: "
		<< right << setw(16) << book.totalPages << endl;
	reportFile << left << setw(32) << "Book Length Category: "
		<< right << setw(16) << getBookLengthLabel(classifyBookLength(book.totalPages)) << endl;
	reportFile << left << setw(32) << "Current Page: "
		<< right << setw(16) << endPage << endl;
	reportFile << left << setw(32) << "Pages Remaining: "
		<< right << setw(16) << pagesRemaining << endl;
	reportFile << left << setw(32) << "Reading Sessions Logged: "
		<< right << setw(16) << book.sessionsLogged << endl;

	reportFile << setfill('-') << setw(totalWidth) << "" << endl;
	reportFile << setfill(' ');
	// changed to show number of reading sessions logged. -DD
	reportFile << "Reading Sessions" << endl;
	reportFile << left << setw(10) << "Session"
		<< setw(12) << "Start Page"
		<< setw(10) << "End Page"
		<< right << setw(16) << "Minutes" << endl;
	for (int i = 0; i < book.sessionsLogged; i++)
	{
		reportFile << left << setw(10) << i + 1
			<< setw(12) << book.sessions[i].startPage
			<< setw(10) << book.sessions[i].endPage
			<< right << setw(16) << book.sessions[i].minutesRead << endl;
	}
	reportFile << setfill('-') << setw(totalWidth) << "" << endl;
	reportFile << setfill(' ');

	reportFile << "Reading Progress" << endl;

	int progressBlocks = static_cast<int>(percentageComplete / 5);
	reportFile << "[";

	for (int i = 1; i <= 20; i++)
	{
		if (i <= progressBlocks)
		{
			reportFile << "#";
		}
		else
		{
			reportFile << "-";
		}
	}

	reportFile << "]";
	reportFile << right << setw(totalWidth - 23) << fixed << setprecision(2) << percentageComplete << "%" << endl;
	reportFile << endl;

	reportFile << "Reading Time Estimate" << endl;
	reportFile << left << setw(leftColumn) << "Average Time Per Page: "
		<< right << setw(rightColumn) << avgTimePerPage << " min" << endl;
	reportFile << left << setw(leftColumn) << "Estimated Time Remaining: "
		<< right << setw(rightColumn) << timeRemaining << " hours" << endl;
	reportFile << "\n";
	reportFile << setfill('=') << setw(totalWidth) << "" << endl;
	reportFile << setfill(' ');
	reportFile.close();
	cout << "Your reading summary report has been saved to report.txt!" << endl;
}


//---------------------------------------------
//        Input Validation Functions
//---------------------------------------------

int getValidInt(string prompt, int minValue, int maxValue)
{
	int value;
	cout << prompt;
	cin >> value;

	while (cin.fail() || value <  minValue || value > maxValue)
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input. " << prompt;
		cin >> value;
	}
	return value;
}

string getValidString(string prompt)
{
	string value;
	cout << prompt;
	getline(cin >> ws, value);
	while (value.empty())
	{
		cout << "Invalid input. " << prompt;
		getline(cin >> ws, value);
	}
	return value;
}

double getValidDouble(string prompt)
{
	double value;
	cout << prompt;
	cin >> value;
	while (cin.fail() || value <= 0)
	{
		cin.clear();
		cin.ignore(1000, '\n');
		cout << "Invalid input. " << prompt;
		cin >> value;
	}
	return value;
}
void logReadingSessions(BookRecord& book)
{
	char logSession = 'y';
	while (logSession == 'y' || logSession == 'Y')
	{
		if (book.sessionsLogged >= MAX_SESSIONS)
		{
			cout << "The maximum number of reading sessions has been reached." << endl;
			break;
		}

		if (book.sessionsLogged > 0 && book.sessions[book.sessionsLogged - 1].endPage >= book.totalPages)
		{
			cout << "Congratulations! You've finished your book!" << endl;
			break;
		}

		int startPage;
		if (book.sessionsLogged == 0)
		{
			startPage = getValidInt("Enter the starting page: ", 0, book.totalPages - 1);
		}
		else
		{
			startPage = book.sessions[book.sessionsLogged - 1].endPage;
			cout << "Starting page: " << startPage << endl;
		}

		ReadingSession& session = book.sessions[book.sessionsLogged];
		session.startPage = startPage;
		session.endPage = getValidInt("Enter the ending page: ", startPage + 1, book.totalPages);
		session.minutesRead = getValidDouble("Enter the total reading time in minutes: ");
		while (session.endPage <= session.startPage ||
			session.endPage > book.totalPages ||
			!isfinite(session.minutesRead) || session.minutesRead <= 0)
		{
			cout << "Invalid reading session. Please enter the session again." << endl;
			session.endPage = getValidInt("Enter the ending page: ", startPage + 1, book.totalPages);
			session.minutesRead = getValidDouble("Enter the total reading time in minutes: ");
		}

		book.sessionsLogged++;

		if (book.sessions[book.sessionsLogged - 1].endPage >= book.totalPages)
		{
			cout << "Congratulations! You've finished your book!" << endl;
			break;
		}

		cout << "Would you like to log another session? Enter 'Y' to continue." << endl;
		cin >> logSession;
	}
}

//---------------------------------------------
//       Calculation Functions
//---------------------------------------------

double calculatePercentage(int currentPage, int totalPages)
{
	return (static_cast<double>(currentPage) / totalPages) * 100;
}

double calculateAvgTimePerPage(double totalMinutes, int pagesRead)
{
	if (pagesRead > 0 && totalMinutes > 0)
	{
		return totalMinutes / pagesRead;
	}
	else
	{
		return 0.0;
	}

}

double calculateTimeRemaining(int remainingPages, double minutesPerPage)
{
	return (remainingPages * minutesPerPage) / 60.0;
}

BookLength classifyBookLength(int totalPages)
{
	if (totalPages <= 200)
	{
		return Short;
	}
	if (totalPages <= 500)
	{
		return Medium;
	}
	return Long;
}

string getBookLengthLabel(BookLength bookLength)
{
	switch (bookLength)
	{
	case Short:
		return "Short";
	case Medium:
		return "Medium";
	case Long:
		return "Long";
	default:
		return "Unknown";
	}
}
