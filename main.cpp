#include <iostream>
#include <fstream>
#include <string>
#include <vector>

using namespace std;

struct FileNotFound {
	string message;
	string filename;
};

vector<string> load_words(string filename);

int main() {
	cout << "Word counter\n\n";

	string filename="";
	cout << "filename: ";
	cin >> filename;

	vector<string> words;

	try {
		words = load_words(filename);
	}
	catch (const FileNotFound e) {
		cout << e.message << '\n';
		cout << "You entered: " << e.filename << ".\n";
		cout << "Exiting program...\n\n";
		return 0;
	}
	catch (...) {
		cout << "An unexpected error occurred!\n\n";
		throw;
	}

	cout << words.size() << " Words: ";
	for (string word : words){
		cout << word << ' ';
	}

	cout << endl << endl;
}

vector<string> load_words(string filename) {
	vector<string> words;
	ifstream inputfile(filename);

	if (inputfile){
		string word;
		while (inputfile >> word){
			string new_word = "";
			for (char c : word){
				if (c == '.' || c == ',') {
					continue;
				}// remove puct
				else if (isupper(c)){
					new_word += tolower(c);
				}// convert to lower
				else {
					new_word += c;
				} //character is fine
			}
			words.push_back(new_word);
		}
		inputfile.close();
		return words;
	}
	else {
		FileNotFound error;
		error.message = "File not found";
		error.filename = filename;
		throw error;
	}
}
