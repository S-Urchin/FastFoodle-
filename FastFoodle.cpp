#include <iostream>
#include <string>
#include <vector>
#include <regex>
#include <random>
#include <algorithm>
#include <map>
#include <iomanip>
#include <ctime>

using namespace std;


//Company details used as a category for the game
struct restaurant {
    string name;
    int founded;
    string origin;
    string bestseller;
    string pricerange;
};

//Main class for logic and data of FastFoodle
class FastFoodle {
private:
    vector<restaurant> companies;
    restaurant target;
    vector<string> guesses;
    int maxguess;
    bool gamewon;
    
public:
	//constructor
    FastFoodle() : maxguess(6), gamewon(false) {
        CompanyList();
        SelectRandom();
    }

	//List of 24 Fast Food Brands
    void CompanyList() {
        companies = {
            {"McDonalds",       1940, "International",  "Burger",   "$"},
            {"Burger King",     1953, "International",  "Burger",   "$$"},
            {"Shake Shack",     2010, "International",  "Burger",   "$$$"},
            {"Zarks",           2010, "Local",          "Burger",   "$$"},
            {"Wendys",          1969, "International",  "Burger",    "$"},
            {"Greenwich",       1971, "Local",          "Pizza",    "$$"},
            {"Angel Pizza",     2000, "Local",          "Pizza",    "$"},
            {"Yellow Cab",      2001, "Local",          "Pizza",    "$$$"},
            {"Pizza Hut",       1958, "International",  "Pizza",    "$$"},
            {"Shakeys",         1954, "International",  "Pizza",    "$$"},
            {"Starbucks",       1971, "International",  "Coffee",   "$$$"},
            {"Zus Coffee",      2015, "International",  "Coffee",   "$"},
            {"Dunkin Donuts",   1950, "International",  "Donut",    "$"},
            {"Krispy Kreme",    1937, "International",  "Donut",    "$"},
            {"24 Chicken",      2010, "Local",          "Chicken",  "$"},
            {"Jollibee",        1978, "Local",          "Chicken",  "$"},
            {"KFC",             1952, "International",  "Chicken",  "$"},
            {"Popeyes",         1972, "International",  "Chicken",  "$$"},
            {"Max Restaurant",  1981, "Local",          "Chicken",  "$$$"},
            {"Classic Savory",  1950, "Local",          "Chicken",  "$$$"},
            {"Potato Corner",   1992, "Local",          "Fries",    "$$"},
            {"Potato Giant",    2000, "Local",          "Fries",    "$"},
            {"PotPots",         2015, "Local",          "Fries",    "$"},
            {"NYFD",            2010, "International",  "Fries",    "$$"}
};
    }
    
    //Select a random index of which target brand will the user need to guess. All fast food companies have a chance to be selected as the guessed word
    void SelectRandom() {
        static mt19937 gen(static_cast<unsigned>(time(0))); 
        uniform_int_distribution<> dis(0, companies.size() - 1);

        int index = dis(gen);
        target = companies[index];
    }
    
    //input checker if the user's guess matches with any company name, input should strictly be identical to the company name for it to be read as an attempt. No partial names are allowed (e.g., Mcdo, Savory) Either all upper or lowercase is accepted
    bool CompanyChecker(const string& guess) {
        regex pattern(guess, regex_constants::icase);
        
        for (const auto& company : companies) {
            if (regex_match(company.name, pattern)) {
                return true;
            }
        }
        return false;
    }
    
    //Returns company details if the user's guess matches a company name for the output with every attempt
    restaurant locatecompany(const string& guess) {
        regex pattern(guess, regex_constants::icase);
        
        for (const auto& company : companies) {
            if (regex_match(company.name, pattern)) {
                return company;
            }
        }
        return {"", 0, "", "", ""};
    }
    
    //Method for displaying the results of the 5 categories, along with the ANSI color-coded feedback
/*Green (code 32) == Correct 
Blue (code 34)  == Correct origin  
Yellow (code 33)  == close founding year 
Red (code 31)  == Incorrect
*/
    void PromptGuess(const restaurant& companyguess) {
        cout << "\nEnter a fast food company: " << companyguess.name << "\n\n";
        
        cout << "Brand: ";
        if (companyguess.name == target.name) {
            cout << "\033[32m" << companyguess.name << "\033[0m";
        } else {
            cout << "\033[31m" << companyguess.name << "\033[0m";
        }
        cout << "\n";
        
        cout << "Year Release: ";
        if (companyguess.founded == target.founded) {
            cout << "\033[32m" << companyguess.founded << "\033[0m";
        } else if (abs(companyguess.founded - target.founded) <= 10) {
            cout << "\033[33m" << companyguess.founded << "\033[0m";
        } else {
            cout << "\033[31m" << companyguess.founded << "\033[0m";
        }
        cout << "\n";
        
        cout << "Region: ";
        if (companyguess.origin == target.origin) {
            cout << "\033[34m" << companyguess.origin << "\033[0m";
        } else {
            cout << "\033[31m" << companyguess.origin << "\033[0m";
        }
        cout << "\n";
        
        cout << "Best Seller: ";
        if (companyguess.bestseller == target.bestseller) {
            cout << "\033[32m" << companyguess.bestseller << "\033[0m";
        } else {
            cout << "\033[31m" << companyguess.bestseller << "\033[0m";
        }
        cout << "\n";
        
        cout << "Price Range: ";
        if (companyguess.pricerange == target.pricerange) {
            cout << "\033[32m" << companyguess.pricerange << "\033[0m";
        } else {
            cout << "\033[31m" << companyguess.pricerange << "\033[0m";
        }
        cout << "\n\n";
        
        //If wrong company is guessed, hints will be displayed
        if (companyguess.name != target.name) {
            cout << "Hints:\n";
            
            if (companyguess.founded != target.founded) {
                if (companyguess.founded < target.founded) {
                    cout << "- The company was founded AFTER " << companyguess.founded << "\n";
                } else {
                    cout << "- The company was founded BEFORE " << companyguess.founded << "\n";
                }
            }
            
            if (companyguess.origin != target.origin) {
                cout << "- The company is from " << target.origin << " region\n";
            }
            
            if (companyguess.bestseller != target.bestseller) {
                cout << "- The company's best seller is " << target.bestseller << "\n";
            }
            
            if (companyguess.pricerange != target.pricerange) {
                cout << "- The company's price range is " << target.pricerange << "\n";
            }
            
            cout << "\n";
        }
    }
    
    //Display the rules, list of brands to choose from and color-coded legend
    void FFrules() {
        cout << "=== FAST FOODLE ===\n\n";
        cout << "Guess the fast food company!\n\n";
        cout << "Rules:\n";
        cout << "- You have " << maxguess << " guesses to find the correct company\n";
        cout << "- Enter the full company name (case-insensitive)\n";
        cout << "\n LEGEND:\n";
        cout << "- Green = You are correct\n";
        cout << "- Yellow = You are close (within 10 years for founding year)\n";
        cout << "- Red = You are incorrect\n";
        cout << "- Blue = Country of origin is correct\n\n";
        
    //shuffle the company list for added challenge
        vector<restaurant> company_shuffle = companies;
        random_device rd;
        mt19937 gen(rd());
        shuffle(company_shuffle.begin(), company_shuffle.end(), gen);
        
        cout << "_______________________________________" << endl ;
        cout << "\nAvailable companies to guess from: " << endl;
        cout << endl;
        for (size_t i = 0; i < company_shuffle.size(); ++i) {
            cout << company_shuffle[i].name;
            if (i < company_shuffle.size() - 1) cout << ", ";
            if ((i + 1) % 5 == 0)
        		cout << endl;
        }
        cout << "\n\n";
    }
    
    //Main gameplay loop
    void FFplay() {
        FFrules();
        
        //Guessing iteration
        for (int attempt = 1; attempt <= maxguess; ++attempt) {
            cout << "Attempt " << attempt << "/" << maxguess << "\n";
            cout << "Enter your guess: ";
        
        //Input handling & Validation
            string guess;
            getline(cin, guess);
            
            guess.erase(0, guess.find_first_not_of(" \t"));
            guess.erase(guess.find_last_not_of(" \t") + 1);
            
            if (guess.empty()) {
                cout << "Please enter a valid company name!\n\n";
                --attempt;
                continue;
            }
            
            if (!CompanyChecker(guess)) {
                cout << "Invalid company! Please choose from the available list.\n\n";
                --attempt;
                continue;
            }
            
            //Validates the user guess
            restaurant company_guess = locatecompany(guess);
            guesses.push_back(company_guess.name);
            
            PromptGuess(company_guess);
            
            if (company_guess.name == target.name) {
                cout << "\033[32mCONGRATULATIONS! You guessed it correctly!\033[0m\n";
                cout << "The company was: " << target.name << " (Founded: " 
                     << target.founded << ", Region: " << target.origin 
                     << ", Best Seller: " << target.bestseller 
                     << ", Price Range: " << target.pricerange << ")\n";
                cout << "You won in " << attempt << " attempts!\n";
                gamewon = true;
                break;
            }
        
            if (attempt < maxguess) {
                cout << "Try again! (" << (maxguess - attempt) << " attempts remaining)\n";
                cout << "----------------------------------------\n\n";
            }
        }
        
        if (!gamewon) {
            cout << "\033[31m?? Game Over! \033[0m\n";
            cout << "The correct answer was: " << target.name 
                 << " (Founded: " << target.founded 
                 << ", Region: " << target.origin 
                 << ", Best Seller: " << target.bestseller 
                 << ", Price Range: " << target.pricerange << ")\n";
        }
        
        cout << "\nYour guesses: ";
        for (size_t i = 0; i < guesses.size(); ++i) {
            cout << guesses[i];
            if (i < guesses.size() - 1) cout << " | ";
        }
        cout << "\n";
    }
    
    //Reset guesses and win state, chooses another company again
    void reset(){
		guesses.clear();
        gamewon = false;
        SelectRandom();    	
	}
    
};

int main() {
    FastFoodle game;
    
    while (true){
    	game.FFplay();
    	
    	char choice;
    	
    	cout << "\nDo you want to play again? (y/n): ";
        cin >> choice;
        cin.ignore();

        if (choice == 'y' || choice == 'Y') {
    		system("cls");
			game.reset();
            
        } else if (choice == 'n' || choice == 'N') {
            cout << "Thanks for playing FastFoodle!\n";
            break; 
        } else {
            cout << "Invalid choice. Please enter 'y' or 'n'.\n";
        }
	}
    
    return 0;
}
